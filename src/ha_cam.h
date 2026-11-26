// Kamerabilder aus Home Assistant (Beta): Einzelbilder ueber /api/camera_proxy/<entity_id> mit dem Zugangs-Token,
// als JPEG geholt und passend verkleinert zu RGB565 dekodiert. Kein Video (H.264/WebRTC) – eine Bildfolge.
// Ein Arbeitstask holt die Bilder; er laeuft nur, solange Bilder angefragt werden (endet nach 20 s Ruhe),
// alle Puffer liegen im PSRAM.
#pragma once
#include <stdint.h>
#include <string>

struct HaCamFrame {
  uint8_t *px = nullptr;   // RGB565, mit ha_cam_free() freigeben
  int w = 0, h = 0;
  std::string error;       // statt eines Bilds: Grund
};

// Bild anfragen. slot = eigene Nummer des Anfragers (0 = Vollbild, 1.. = Kacheln); je Slot laeuft hoechstens eine
// Anfrage. Das Bild wird so verkleinert, dass es in box_w x box_h passt. false = fuer den Slot laeuft schon eine.
bool ha_cam_request(int slot, const std::string &entity_id, int box_w, int box_h);
// Fertiges Bild abholen (true = out gefuellt, Besitz geht an den Aufrufer)
bool ha_cam_take(int slot, HaCamFrame &out);
void ha_cam_cancel(int slot);        // Anfrage/Ergebnis eines Slots verwerfen
void ha_cam_free(HaCamFrame &f);
