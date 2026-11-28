<p align="center">
  <img src="assets/GitHub-Banner.png" alt="open-simple-HA Display – Touch-Wanddisplay für Home Assistant" width="100%">
</p>

<h1 align="center">open-simple-HA Display</h1>
<h3 align="center">Touch-Wanddisplay für Home Assistant: Kacheln für alle Geräte, Zigbee direkt am Display, Kameras – ohne eigene Integration</h3>

<p align="center">
  <img src="https://img.shields.io/badge/Hardware-ESP32--P4%20%2B%20ESP32--H2-0089D0" alt="Hardware">
  <img src="https://img.shields.io/badge/Display-1024%C3%97600%20Touch-blue" alt="Display">
  <img src="https://img.shields.io/badge/Framework-Arduino%20%2F%20ESP--IDF%205-orange" alt="Framework">
  <img src="https://img.shields.io/badge/Verbindung-Home%20Assistant%20%7C%20MQTT%20%7C%20Zigbee-blueviolet" alt="Verbindung">
  <img src="https://img.shields.io/badge/Integration-nicht%20n%C3%B6tig-brightgreen" alt="Ohne Integration">
  <img src="https://img.shields.io/badge/Lizenz-PolyForm%20Noncommercial-blue" alt="Lizenz PolyForm Noncommercial">
  <img src="https://img.shields.io/badge/Status-fr%C3%BChe%20Beta-yellow" alt="Status">
</p>

<p align="center">
  <strong>🇩🇪 Deutsch</strong> · <a href="README_EN.md">🇬🇧 English</a>
</p>

> **Dein Home Assistant an der Wand – Licht, Klima, Rollläden, Kameras und Zigbee auf einem 7-Zoll-Touch.**

<p align="center">
  <img src="assets/screenshot.png" alt="Bildschirmfoto des Displays: Kacheln aus Home Assistant, Symbol-Kachel und Hintergrundbild" width="85%">
  <br><em>Bildschirmfoto direkt vom Display (1024 × 600): Kacheln aus Home Assistant, eine Symbol-Kachel und ein eigenes Hintergrundbild – Kopfleiste auf „nur Einstellungs-Symbol“.</em>
</p>

---

## 🚧 Frühe Beta – Tester und Ideen willkommen!

Das Projekt ist ganz frisch. Am echten Gerät laufen: Start, WLAN, Kacheln aus Home Assistant, Kamera-Kacheln,
Zigbee-Steckdose und Taster am Funkmodul (auch schnelles Schalten), Zigbee-Geräte in Home Assistant, Kanalwechsel,
Spracherkennung über das Mikrofon. Vieles andere ist gebaut, aber **noch nicht oder nur kurz an echter Hardware
getestet** – im Text mit *(Beta)* markiert. Den genauen Stand zeigt das **[CHANGELOG](CHANGELOG.md)**.

📖 Ausführliche Anleitungen stehen im **[Wiki](https://github.com/cyclemat/open-simple-ha-display/wiki/Überblick)**.

---

## 🚀 Über das Projekt

Ein Wand-Display mit 7-Zoll-Touch (1024 × 600), das sich direkt mit **Home Assistant** verbindet und dessen Geräte
als Kacheln zeigt und bedient. Die Seiten baust du im Browser-Editor, den das Display selbst ausliefert.

> 💡 **Woher es kommt:** Das Display ist aus meinem Camper-Projekt
> [Simple Open Camper](https://github.com/cyclemat/simple-open-camper) entstanden. Dort steuert dasselbe Panel den
> Wohnwagen ganz ohne Home Assistant. Für zu Hause wollte ich genau diese Oberfläche und diesen Editor – aber eben
> **nur** für Home Assistant, ohne die ganze Bordtechnik.

- 🏠 Verbindet sich **direkt** mit Home Assistant – keine Integration, kein HACS, nur ein Zugangs-Token
- 🐝 **Zigbee am Display**: Geräte am eingebauten Funkmodul erscheinen von selbst in Home Assistant
- 📶 Hängt im **Heimnetz**; ein eigenes WLAN öffnet es nur zum Einrichten
- 🖥️ Alle Einstellungen im Browser, dauerhaft gespeichert

---

## ✨ Funktionen

**Bedienung**
- 💡 **Kacheln** zeigen die echte Lichtfarbe (Farbe, Weißton, Helligkeitsbalken). Tippen schaltet, langes Drücken
  öffnet das Bedienfenster
- 🧩 **Alle Gerätearten aus Home Assistant** *(Beta)*: Licht und Schalter mit Dimmen und Farbe; Sensoren, Melder,
  Klima, Rollläden, Schlösser, Media Player, Szenen, Skripte, Lüfter, Staubsauger, Alarmanlage, Zahlen, Auswahlfelder
  und mehr als Wert-Kachel mit eigenem Bedienfenster
- 🔘 **Kachel-Art „Nur Symbol“**: ohne Rahmen und Text, frei in der Größe – ideal auf einem Grundriss als Hintergrund
- 📷 **Kameras** *(Beta)*: Vorschaubild in der Kachel, Vollbild beim Antippen (Bildfolge, kein Video mit Ton)
- 🖼️ **Hintergrundbild je Seite**, bis zu acht Seiten, Wischen zum Blättern
- 🔝 **Kopfleiste umschaltbar** *(Beta)*: voll (Seitenreiter, Uhr, Status) oder nur das Einstellungs-Symbol
- 🌙 **Ruhezustand** mit Dimmen, Uhr oder Bildschirmschoner
- ⚙️ **Einstellungen auch am Display**: Netzwerk, Home Assistant, MQTT, Anzeige, Ton, Zigbee, Sicherung, Info

**Home Assistant**
- 🔑 Anmeldung mit **langlebigem Zugangs-Token** an der WebSocket-API – das Display abonniert nur, was als Kachel
  aufliegt
- 🐝 **Zigbee → Home Assistant** über MQTT: Lampen und Steckdosen schaltbar, alle Messwerte als Sensoren
- 🔆 **Display-Helligkeit**, 🔔 **Ton abspielen** *(Beta)* und Lautstärke als Geräte in Home Assistant
- 🎙️ **Sprachassistent** *(Beta)*: Mikrofon im Display, Aufweckwort am Gerät („Hi ESP“, „Alexa“, „Jarvis“,
  „Computer“) oder aus Home Assistant, Antwort als Text und gesprochen
- 🔌 **ESPHome-Schnittstelle** *(Beta)*: Das Display meldet sich zusätzlich als ESPHome-Gerät – Media Player für
  Musik und Ansagen, Sprach-Satellit
- 📡 **Zigbee-Funk einstellbar**: Kanal, Sendeleistung und Abfrage der Messwerte, dazu Kanalmessung und
  Empfangsanzeige
- 🔁 **Kein Daten-Kreislauf**: Das Display meldet nur, was an ihm selbst hängt

**Editor im Browser**
- ✏️ Kacheln ziehen, Größe ändern, Seiten und Hintergründe verwalten – auch am Handy
- 🎨 **Symbolkatalog von Home Assistant** *(Beta)*: jedes Material-Design-Symbol suchen und aufs Display laden
- 📱 **Live-Ansicht** (`/live`): das Display im Browser bedienen
- 🔐 **Tailscale** *(Beta)*: Editor von unterwegs, ohne offenen Port
- 💾 Sicherung auf SD-Karte, Update über die Weboberfläche

---

## 📋 Voraussetzungen

- **Display:** Elecrow CrowPanel Advanced 7" (ESP32-P4), Platine V1.2 – **[bei Amazon](https://link.amazon/B04j2pDnV)**
- **Zigbee** (optional): das ESP32-H2-Funkmodul von Elecrow für den Steckplatz des Displays
- **Home Assistant** im selben Netzwerk
- Für Zigbee-Geräte und Ton zusätzlich das Add-on **Mosquitto broker** in Home Assistant
- Zum Selberbauen: [PlatformIO](https://platformio.org/) mit [pioarduino](https://github.com/pioarduino/platform-espressif32)

> ℹ️ Getestet ist bisher nur das 7"-Panel in Revision V1.2 (Chip-Revision 1.3). Die 9"- und 10,1"-Varianten von
> Elecrow sind ungetestet.

---

## 📦 Installation

### ⚡ Web-Flasher (ohne Programmierumgebung)

Fertige Firmware per USB direkt aus dem Browser aufspielen – am PC mit Chrome oder Edge:

- **Online:** **[cyclemat.github.io/open-simple-ha-display/flasher](https://cyclemat.github.io/open-simple-ha-display/flasher/)**
  – nichts herunterladen, einfach öffnen.
- **Lokal:** Repository herunterladen und `flasher.bat` doppelklicken. Der Flasher öffnet sich unter
  `http://localhost:8766/flasher/`.

„Nur Firmware (Update)“ behält alle Einstellungen, „Komplett“ richtet das Gerät neu ein und **löscht alle
Einstellungen**. Die Firmware gibt es **deutsch und englisch** – die Sprache wählst du im Flasher. Die Dateien dazu
liegen im Ordner [`release/`](release/) (englisch mit dem Zusatz `-en`).

Das **Zigbee-Modul** (ESP32-H2) hat im Flasher eine eigene Karte *(Beta)*: über die USB-C-Buchse des Moduls
aufspielen, zuerst das Modul, dann das Display. Beim Update bleiben das Zigbee-Netz und die angelernten Geräte.

### 🛠 Selbst bauen

1. Firmware aufspielen (per USB-C am Display):
   ```
   pio run -t upload
   ```
   Umgebung `ha-display-p4` (deutsch) bzw. `ha-display-p4-en` (englisch).
2. Zigbee-Modul (nur einmal, über dessen eigene USB-C-Buchse): `pio run -d h2 -t upload`
3. Das Display zeigt den Startbildschirm und danach die Karte „Willkommen“ mit Name und Passwort seines
   Einrichtungs-WLANs.

### 🧭 Erste Einrichtung

1. Am Handy das WLAN **`open-simple-HA-XXXX`** wählen – die Einrichtung öffnet sich von selbst, sonst
   **`http://4.3.2.1/`** aufrufen. (Alternativ das Heimnetz direkt am Display eintragen.)
2. Zugangspasswort ab Werk: **`panelsat`**. Beim ersten Öffnen musst du ein eigenes vergeben.
3. Unter **Einstellungen → Netzwerk** dein Heimnetz eintragen. Danach ist das Display unter
   `http://open-simple-ha.local/` erreichbar und schließt sein eigenes WLAN wieder.

---

## 🏠 Home Assistant verbinden

1. In Home Assistant unten links auf deinen Namen → **Sicherheit** → **Langlebige Zugangs-Token** → Token erstellen.
2. Im Editor des Displays: **Einstellungen → Home Assistant** → Adresse (z. B. `http://192.168.1.10:8123`) und
   Token eintragen → „Speichern und verbinden“.
3. Die Geräte stehen jetzt links in der Geräteliste. Aufs Display ziehen, speichern – fertig.

Das Token bleibt im Display gespeichert und wird nirgends angezeigt. Verschlüsselte Verbindungen (`https://`)
funktionieren mit öffentlich gültigem Zertifikat, nicht mit selbst signiertem.

### 🐝 Zigbee-Geräte in Home Assistant

1. In Home Assistant das Add-on **Mosquitto broker** installieren und die MQTT-Integration einrichten.
2. Im Editor: **Einstellungen → MQTT** → Adresse des Brokers, Benutzer und Passwort.
3. Unter **Einstellungen → Zigbee** Geräte anlernen. Sie erscheinen in Home Assistant unter
   *Geräte & Dienste → MQTT* – schaltbar und mit allen Messwerten.

Dazu legt das Display sich selbst als Gerät an: **Display** (Helligkeit, an/aus), **Ton** und **Lautstärke**.

### 🔁 Kein Daten-Kreislauf

- Das Display meldet nur, was an seinem eigenen Zigbee-Modul hängt – nie etwas, das aus Home Assistant kommt.
- Seine eigenen Geräte erkennt es in Home Assistant wieder und bietet sie in der Geräteliste nicht noch einmal an.
- Entfernst du ein Zigbee-Gerät am Display, meldet es das Gerät in Home Assistant ab – auch nachträglich, wenn das
  Display zwischendurch aus war.

---

## ⚙ Weitere Funktionen

### 🔘 Kachel „Nur Symbol“
Im Editor bei der Kachel unter **Darstellung** einschalten. Das Symbol füllt die Kachel und wächst mit, wenn du sie
größer oder kleiner ziehst (ab 40 × 40). Farbe = Zustand, Antippen und langes Drücken wie bei der normalen Kachel.

### 🎨 Symbole
Neben den eingebauten Symbolen kannst du eigene PNGs hochladen oder mit dem Knopf **HA** den Symbolkatalog von Home
Assistant durchsuchen (englische Namen wie hinter `mdi:`). Das gewählte Symbol wird aufs Display geladen; dafür
braucht der Browser Internet. Bis zu 96 eigene Symbole.

### 📷 Kameras *(Beta)*
Eine Kamera-Entität aufs Display ziehen. Die Kachel holt alle 10 Sekunden ein neues Bild, Antippen zeigt die Kamera
im Vollbild mit laufend neuen Bildern. Es ist eine Bildfolge – kein flüssiges Video und kein Ton.

### 🔔 Ton aus Home Assistant *(Beta)*
Lautsprecher (4–8 Ω) an die Lautsprecher-Buchse des Displays. In Home Assistant die Benachrichtigung
„Ton“ des Displays aufrufen, Nachricht `gong`, `beep`, `alarm`, `stop` oder der Name einer MP3-Datei aus dem Ordner
`/sounds` der SD-Karte.

### 🎙️ Sprachassistent *(Beta)*
**Einstellungen → Home Assistant → Sprachassistent**. Das Display hört über sein eingebautes Mikrofon zu und schickt
die Frage an den Assistenten von Home Assistant (dort müssen Spracherkennung und – für die gesprochene Antwort –
Sprachausgabe eingerichtet sein). Aufweckwort am Display: „Hi ESP“, „Alexa“, „Jarvis“ oder „Computer“; alternativ
erkennt Home Assistant das Wort (openWakeWord). Springt der Assistent von selbst an, die **Strenge** erhöhen.
Die Antwort erscheint als Text; für die gesprochene Antwort braucht das Display einen Lautsprecher.

### 🔌 ESPHome-Schnittstelle *(Beta)*
**Einstellungen → Home Assistant → ESPHome-Schnittstelle** einschalten. Home Assistant findet das Display dann unter
*Geräte & Dienste* als ESPHome-Gerät (Port 6053, ohne Schlüssel) mit einem **Media Player** für Musik und Ansagen und
– wenn der Sprachassistent auf „ESPHome“ steht – als **Sprach-Satellit**. Die Verbindung über das Zugangs-Token
(Kacheln) und MQTT (Zigbee) bleibt daneben bestehen. Es ist eine eigene Umsetzung des Protokolls, kein ESPHome-Code.

### 📡 Zigbee-Funk
**Einstellungen → Zigbee → Funk** (am Display und im Editor):
- **Kanal** 11–26 – die Geräte ziehen mit um. Zigbee teilt sich das 2,4-GHz-Band mit dem WLAN; neben WLAN-Kanal 1, 6
  und 11 sind die Zigbee-Kanäle 15, 20 und 25 meist am ruhigsten. „Kanäle messen“ zeigt, wo es still ist.
- **Sendeleistung** und **Messwerte abfragen** (Leistung, Spannung, Zähler von Geräten, die nicht selbst melden)
- **Empfang prüfen** zeigt Empfangsstärke und Verbindungsgüte je Gerät, dazu Zähler für Sendefehler
- Schaltbefehle gehen je Gerät geordnet hinaus; bei schnellem Tippen zählt der letzte Wunsch

> 💡 Reagieren Zigbee-Geräte verzögert oder gar nicht: zuerst „Kanäle messen“ und auf einen ruhigen Kanal wechseln.
> Im Test war genau das die Ursache (WLAN auf dem Zigbee-Kanal).

### 🔝 Kopfleiste *(Beta)*
**Einstellungen → Anzeige → Kopfleiste**: „Nur das Einstellungs-Symbol zeigen“ blendet Seitenreiter, Uhr und
Statussymbole aus. Zwischen den Seiten wechselst du dann durch Wischen; unten zeigen Punkte die aktuelle Seite.

### 🔐 Tailscale *(Beta)*
**Einstellungen → Netzwerk → Tailscale**: Das Display tritt deinem Tailnet bei, der Editor ist dann von überall
unter seiner 100.x-Adresse erreichbar.

### 🛠 Wartung und Diagnose
- **Update:** Einstellungen → Info → Firmware-Datei wählen (Einstellungen bleiben erhalten)
- **Zurücksetzen des Web-Passworts:** am Display unter Einstellungen → Netzwerk
- **Serielle Konsole** (115200 Baud): `help` zeigt die Befehle, z. B. `debug`, `zb`, `zb nb`, `zb scan`, `voice`, `esph`
- **Bildschirmfoto** über USB: `python tools/shot.py COM5 bild.png`

---

## ⚠ Bekannte Einschränkungen

- Zigbee auf einem vom WLAN belegten Kanal: Rückmeldungen kommen verspätet oder gar nicht. Abhilfe: Kanal wechseln
  (Einstellungen → Zigbee → Funk).
- Batteriegeräte folgen einem Kanalwechsel erst beim nächsten Aufwachen; manche müssen neu angelernt werden.
- Einstellungen von Zigbee-Geräten lassen sich nur am Display ändern, nicht aus Home Assistant. Taster-Aktionen
  kommen dort als einfacher Sensor an.
- Alarmanlagen mit Code lassen sich nicht schalten.
- Die englische Firmware ist gebaut, aber noch nicht am Gerät durchgesehen; einzelne Texte können noch deutsch sein.
- Sprachassistent: Spracherkennung und Antworttext sind am Gerät getestet; Aufweckwort, gesprochene Antwort,
  Media Player und Sprach-Satellit über ESPHome noch nicht. Keine Echo-Unterdrückung.
- Die ESPHome-Schnittstelle ist unverschlüsselt (kein Noise-Schlüssel).

---

## 🧩 Verwendete Bibliotheken, Schriften und Symbole

| Bestandteil | Quelle | Lizenz |
|---|---|---|
| LVGL 8.4 | [lvgl/lvgl](https://github.com/lvgl/lvgl) | MIT |
| ArduinoJson | [bblanchon/ArduinoJson](https://github.com/bblanchon/ArduinoJson) | MIT |
| Arduino-ESP32 / ESP-IDF | [espressif](https://github.com/espressif/arduino-esp32) | Apache-2.0 |
| microlink, WireGuard für lwIP (Tailscale) | `src/third_party/microlink` | MIT / BSD |
| minimp3 | [lieff/minimp3](https://github.com/lieff/minimp3) | CC0 |
| WakeNet (Aufweckwörter), Modelle in `assets/wakenet` | [espressif/esp-sr](https://github.com/espressif/esp-sr) | Espressif MIT (nur für Espressif-Chips) |
| Inter (Schrift) | [rsms/inter](https://github.com/rsms/inter) | SIL OFL 1.1 |
| Phosphor Icons (eingebaute Symbole) | [phosphor-icons](https://github.com/phosphor-icons/core) | MIT |
| Material Design Icons (nur auf Wunsch nachgeladen) | [Pictogrammers](https://pictogrammers.com/library/mdi/) | Apache-2.0 |

Die Namen der Zigbee-Werte folgen [Zigbee2MQTT](https://www.zigbee2mqtt.io/) (nur das Protokollwissen, eigener Code).
Die Geräteliste des Zigbee-Moduls (`release/zb_drivers.bin`) ist aus
[zigbee-herdsman-converters](https://github.com/Koenkk/zigbee-herdsman-converters) (MIT) erzeugt.
Die ESPHome-Schnittstelle ist eine eigene Umsetzung nach der Protokollbeschreibung aus
[aioesphomeapi](https://github.com/esphome/aioesphomeapi) (MIT) – ohne Code aus ESPHome.

---

## 📝 Änderungen

Was sich von Version zu Version geändert hat: **[CHANGELOG.md](CHANGELOG.md)**

## 🛠 Feedback & Beiträge

- Fehler und Ideen bitte als Issue melden – gern mit Log von der seriellen Konsole
- Etwas getestet, das hier als *(Beta)* steht? Bitte Bescheid geben – auch wenn es nicht klappt!

---

## ❤ Support & Spenden

Das Projekt entsteht in der Freizeit. Wenn es dir hilft, freue ich mich über einen Kaffee:

**[☕ PayPal – CycleMat unterstützen](https://paypal.me/cyclemat)**

Kein Druck, keine Werbung, keine Bezahlschranke – einfach Open Source mit Leidenschaft ❤

---

## 📜 Lizenz

**[PolyForm Noncommercial 1.0.0](LICENSE)** – Copyright © 2026 cyclemat.

- ✅ **Erlaubt:** privat nutzen, ändern, weitergeben – ohne kommerziellen Zweck.
- ❌ **Nicht erlaubt ohne gesonderte Lizenz:** die Firmware oder Geräte mit dieser Firmware verkaufen, gewerblich
  einbauen oder als Dienstleistung anbieten.
- Teile in `src/third_party/` stehen unter eigenen, freizügigen Lizenzen.

---

## 📄 Markenhinweis

**Privates Hobbyprojekt.** Nicht verbunden mit Home Assistant (Open Home Foundation), Elecrow, Espressif, Tailscale
oder Zigbee2MQTT. Die genannten Namen sind Marken ihrer Inhaber und dienen nur der Beschreibung.
