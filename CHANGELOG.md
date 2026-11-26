# Changelog – open-simple-HA Display

*(Beta)* = eingebaut, aber noch nicht oder nur kurz an echter Hardware getestet.

## 0.1.0 (in Arbeit)

### Neu
- Eigenes Projekt, abgeleitet von Simple Open Camper 0.2.9: gleiche Display-Oberfläche und gleicher Web-Editor,
  aber nur für Home Assistant. Läuft auf dem ELECROW CrowPanel Advanced 7" (ESP32-P4) mit Zigbee-Modul ESP32-H2.
- Home Assistant ohne Integration: Verbindung zur WebSocket-API mit langlebigem Zugangs-Token. Abonniert wird nur,
  was als Kachel auf dem Display liegt. *(Beta)*
- Kacheln für alle Gerätearten aus Home Assistant: Licht und Schalter wie Zigbee-Kacheln (Dimmen, Farbe), alles
  andere als Wert-Kachel mit Bedienfenster (Klima, Rollladen, Schloss, Media Player, Szene, Skript, Lüfter,
  Staubsauger, Alarmanlage, Zahl, Auswahl …). *(Beta)*
- Zigbee-Geräte des Displays erscheinen per MQTT-Discovery in Home Assistant (schaltbar, alle Werte als Sensoren),
  dazu Display-Helligkeit, Ton abspielen und Lautstärke. Kein Kreislauf: eigene Geräte werden nie über Home
  Assistant zurückgeholt; entfernte Geräte räumt das Display beim Broker selbst auf.
- Kameras aus Home Assistant als Bildfolge: Vorschau in der Kachel, Vollbild beim Antippen. *(Beta)*
- Web-Editor: Reiter „Home Assistant“, HA-Entitäten in der Geräteliste, Symbolkatalog von Home Assistant
  (Material Design Icons) zum Nachladen einzelner Symbole. *(Beta)*
- Kachel-Art „Nur Symbol“: ohne Rahmen und Text, wächst mit der Kachel, verhält sich wie die normale Kachel.
- Kopfleiste umschaltbar auf „nur Einstellungs-Symbol“: Kacheln und Hintergrund reichen dann bis ganz nach oben,
  Seiten wechseln durch Wischen, Punkte unten zeigen die Seite. *(Beta)*
- Startbildschirm mit echtem Fortschritt (WLAN, Home Assistant, Geräte, Oberfläche).
- Einrichtungs-WLAN `open-simple-HA-XXXX` mit Captive Portal unter 4.3.2.1 – nur zum Einrichten, sonst Heimnetz.
- Tailscale *(Beta)*, Ton über den Lautsprecher-Anschluss *(Beta)*.
- Diagnose auf Anfrage: Bildschirmfoto über die serielle Schnittstelle (`tools/shot.py`, halbe oder volle Auflösung).
- Web-Flasher (`flasher/`, lokal über `flasher.bat`): Firmware per USB aus dem Browser aufspielen – als Update
  (Einstellungen bleiben) oder komplett. Fertige Dateien in `release/`. *(Beta – Seite geprüft, Flashen darüber
  noch nicht getestet)*

### Behoben
- Blättern durch Wischen nach links/rechts funktionierte auf dem großen Panel nicht (die Geste kam nicht beim
  Kachelbereich an). *(Beta – Korrektur aufgespielt, am Gerät noch zu bestätigen)*

### Verbessert
- Zustandsmeldungen an Home Assistant gehen über den schnellen Sendeweg.
- Nach einem Schaltbefehl gilt 60 s lang der gesendete Zustand; verspätete, widersprechende Rückmeldungen eines
  Zigbee-Geräts werden verworfen und der echte Zustand nachgefragt.

### Bekannt / offen
- Funkstrecke Zigbee-Modul ↔ Steckdose: Rückmeldungen kamen im Test teils stark verspätet oder gar nicht
  (Ursache ungeklärt, Verdacht: WLAN stört den Zigbee-Empfang oder Firmware des Moduls).
- Englische Texte für alles Neue fehlen noch.
- Quellen der abgeschalteten Camper-Module liegen noch im Projekt (per Schalter aus).
