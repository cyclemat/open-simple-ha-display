// Kamerabilder aus Home Assistant. Siehe ha_cam.h.
#include "ha_cam.h"

#include <Arduino.h>
#include <algorithm>
#include <vector>

#include "esp_crt_bundle.h"
#include "esp_heap_caps.h"
#include "esp_http_client.h"
#include "esp_jpeg_dec.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "freertos/task.h"

#include "ha.h"
#include "i18n/i18n.h"

namespace {

struct Job {
  int slot = 0;
  std::string ent;
  int w = 0, h = 0;
  bool running = false, done = false, cancelled = false;
  HaCamFrame res;
};

SemaphoreHandle_t s_mx = nullptr;
std::vector<Job> s_jobs;
bool s_task = false;

struct Lock {
  Lock() {
    if (!s_mx) s_mx = xSemaphoreCreateMutex();
    xSemaphoreTake(s_mx, portMAX_DELAY);
  }
  ~Lock() { xSemaphoreGive(s_mx); }
};

const size_t JPG_MAX = 3 * 1024 * 1024;

uint8_t *fetch(const std::string &ent, int w, int h, size_t &len, std::string &err) {
  len = 0;
  std::string base = ha_http_base(), tok = ha_token();
  if (base.empty() || tok.empty()) {
    err = tr("Home Assistant nicht eingerichtet");
    return nullptr;
  }
  std::string url = base + "/api/camera_proxy/" + ent + "?width=" + std::to_string(w) + "&height=" + std::to_string(h);
  esp_http_client_config_t cfg = {};
  cfg.url = url.c_str();
  cfg.timeout_ms = 8000;
  cfg.buffer_size = 4096;
  if (base.compare(0, 5, "https") == 0) cfg.crt_bundle_attach = esp_crt_bundle_attach;
  esp_http_client_handle_t c = esp_http_client_init(&cfg);
  if (!c) {
    err = tr("Kein Speicher");
    return nullptr;
  }
  std::string auth = "Bearer " + tok;
  esp_http_client_set_header(c, "Authorization", auth.c_str());
  uint8_t *buf = nullptr;
  if (esp_http_client_open(c, 0) != ESP_OK) {
    err = tr("Home Assistant nicht erreichbar");
  } else {
    int64_t cl = esp_http_client_fetch_headers(c);
    int status = esp_http_client_get_status_code(c);
    if (status != 200) {
      err = status == 401 ? std::string(tr("Token abgelehnt")) : status == 404 ? std::string(tr("Kamera nicht gefunden"))
            : std::string(tr("Kein Bild")) + " (HTTP " + std::to_string(status) + ")";
    } else if (cl > (int64_t)JPG_MAX) {
      err = tr("Bild zu groß");
    } else {
      size_t cap = cl > 0 ? (size_t)cl : 256 * 1024;
      buf = (uint8_t *)heap_caps_malloc(cap, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
      while (buf) {
        if (len == cap) {
          if (cl > 0 || cap * 2 > JPG_MAX) break;
          uint8_t *nb = (uint8_t *)heap_caps_realloc(buf, cap * 2, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
          if (!nb) break;
          buf = nb;
          cap *= 2;
        }
        int r = esp_http_client_read(c, (char *)buf + len, (int)(cap - len));
        if (r <= 0) break;
        len += r;
      }
      if (!buf) err = tr("Kein Speicher");
      else if (len < 4 || buf[0] != 0xFF || buf[1] != 0xD8) {
        err = tr("Kein JPEG-Bild");
        heap_caps_free(buf);
        buf = nullptr;
      }
    }
  }
  esp_http_client_close(c);
  esp_http_client_cleanup(c);
  return buf;
}

// Ein Durchgang des Decoders: sw/sh = Zielgroesse (0 = Originalgroesse)
bool decode_pass(uint8_t *jpg, size_t len, int sw, int sh, HaCamFrame &f, int *iw, int *ih) {
  jpeg_dec_config_t cfg = DEFAULT_JPEG_DEC_CONFIG();
  cfg.output_type = JPEG_PIXEL_FORMAT_RGB565_LE;
  cfg.scale.width = sw;
  cfg.scale.height = sh;
  jpeg_dec_handle_t dec = nullptr;
  if (jpeg_dec_open(&cfg, &dec) != JPEG_ERR_OK) return false;
  bool ok = false;
  jpeg_dec_io_t io = {};
  io.inbuf = jpg;
  io.inbuf_len = (int)len;
  jpeg_dec_header_info_t info = {};
  int need = 0;
  if (jpeg_dec_parse_header(dec, &io, &info) == JPEG_ERR_OK) {
    if (iw) *iw = info.width;
    if (ih) *ih = info.height;
    int ow = sw ? sw : info.width, oh = sh ? sh : info.height;
    if (!iw && jpeg_dec_get_outbuf_len(dec, &need) == JPEG_ERR_OK && need >= ow * oh * 2 && need <= 8 * 1024 * 1024) {
      uint8_t *out = (uint8_t *)heap_caps_aligned_alloc(16, need, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
      if (out) {
        io.outbuf = out;
        if (jpeg_dec_process(dec, &io) == JPEG_ERR_OK) {
          f.px = out;
          f.w = ow;
          f.h = oh;
          ok = true;
        } else {
          heap_caps_free(out);
        }
      }
    } else if (iw) {
      ok = true;   // nur die Groesse gefragt
    }
  }
  jpeg_dec_close(dec);
  return ok;
}

bool decode(uint8_t *jpg, size_t len, int bw, int bh, HaCamFrame &f) {
  int iw = 0, ih = 0;
  HaCamFrame dummy;
  if (!decode_pass(jpg, len, 0, 0, dummy, &iw, &ih) || iw <= 0 || ih <= 0) {
    f.error = tr("Bild nicht lesbar (progressives JPEG?)");
    return false;
  }
  // Verkleinern, bis es in den Rahmen passt: Zielmasse muessen Vielfache von 8 sein, hoechstens Faktor 1/8
  int sw = 0, sh = 0;
  if (iw > bw || ih > bh) {
    float s = std::min((float)bw / iw, (float)bh / ih);
    if (s < 0.125f) s = 0.125f;
    sw = std::max(8, (int)(iw * s) / 8 * 8);
    sh = std::max(8, (int)(ih * s) / 8 * 8);
  }
  if (decode_pass(jpg, len, sw, sh, f, nullptr, nullptr)) return true;
  // Ersatz: ohne Verkleinern, wenn das Bild nicht riesig ist
  if (sw && (long)iw * ih <= 1920L * 1088 && decode_pass(jpg, len, 0, 0, f, nullptr, nullptr)) return true;
  f.error = tr("Bild nicht lesbar");
  return false;
}

void task(void *) {
  uint32_t idle_since = millis();
  for (;;) {
    Job job;
    bool have = false;
    {
      Lock l;
      for (auto &j : s_jobs)
        if (!j.running && !j.done && !j.cancelled) {
          j.running = true;
          job.slot = j.slot;
          job.ent = j.ent;
          job.w = j.w;
          job.h = j.h;
          have = true;
          break;
        }
    }
    if (!have) {
      bool stop = false;
      if (millis() - idle_since > 20000) {
        Lock l;
        bool pending = false;
        for (auto &j : s_jobs) pending |= !j.done && !j.cancelled;
        if (!pending) {
          s_task = false;
          stop = true;
        }
      }
      if (stop) vTaskDelete(nullptr);
      vTaskDelay(pdMS_TO_TICKS(40));
      continue;
    }
    idle_since = millis();
    HaCamFrame f;
    size_t len = 0;
    uint8_t *jpg = fetch(job.ent, job.w, job.h, len, f.error);
    if (jpg) {
      decode(jpg, len, job.w, job.h, f);
      heap_caps_free(jpg);
    }
    Lock l;
    bool stored = false;
    for (size_t i = 0; i < s_jobs.size(); i++) {
      Job &j = s_jobs[i];
      if (j.slot != job.slot || !j.running) continue;
      if (j.cancelled) {
        s_jobs.erase(s_jobs.begin() + i);
      } else {
        j.running = false;
        j.done = true;
        j.res = f;
        stored = true;
      }
      break;
    }
    if (!stored && f.px) heap_caps_free(f.px);
  }
}

}  // namespace

bool ha_cam_request(int slot, const std::string &entity_id, int box_w, int box_h) {
  Lock l;
  for (auto &j : s_jobs)
    if (j.slot == slot) return false;
  Job j;
  j.slot = slot;
  j.ent = entity_id;
  j.w = std::max(16, box_w);
  j.h = std::max(16, box_h);
  s_jobs.push_back(j);
  if (!s_task) {
    s_task = true;
    if (xTaskCreatePinnedToCore(task, "hacam", 12288, nullptr, 3, nullptr, 0) != pdPASS) {
      s_task = false;
      s_jobs.pop_back();
      return false;
    }
  }
  return true;
}

bool ha_cam_take(int slot, HaCamFrame &out) {
  Lock l;
  for (size_t i = 0; i < s_jobs.size(); i++)
    if (s_jobs[i].slot == slot && s_jobs[i].done) {
      out = s_jobs[i].res;
      s_jobs.erase(s_jobs.begin() + i);
      return true;
    }
  return false;
}

void ha_cam_cancel(int slot) {
  Lock l;
  for (size_t i = 0; i < s_jobs.size(); i++) {
    Job &j = s_jobs[i];
    if (j.slot != slot) continue;
    if (j.running) {
      j.cancelled = true;   // der Task raeumt auf, wenn er fertig ist
    } else {
      if (j.res.px) heap_caps_free(j.res.px);
      s_jobs.erase(s_jobs.begin() + i);
    }
    return;
  }
}

void ha_cam_free(HaCamFrame &f) {
  if (f.px) heap_caps_free(f.px);
  f.px = nullptr;
  f.w = f.h = 0;
}
