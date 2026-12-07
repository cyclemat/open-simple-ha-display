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
- Zigbee-Modul (ESP32-H2) im Web-Flasher: eigene Karte mit „Nur Firmware“ (Zigbee-Netz bleibt) und „Komplett“,
  fertige Dateien `release/zigbee-modul-h2.bin`, `release/ota/zigbee-modul-h2.bin` und die Geräteliste
  `release/zb_drivers.bin`. *(Beta – gebaut, noch nicht auf ein Modul aufgespielt)*
- Zigbee-Modul, alles *(Beta – gebaut, noch nicht am Modul getestet)*:
  - Funk-Diagnose `zb nb`: Nachbartabelle mit Verbindungsgüte (LQI) und Empfangsstärke (RSSI), je Gerät „zuletzt
    gehört“, dazu Zähler für Sendefehler, Netzfehler und „nicht erreichbar“.
  - Kanal wechseln ohne neu anzulernen (`zb channel 20`), Sendeleistung einstellen (`zb txpower 20`), Modul neu
    starten (`zb reboot`), Einrichten eines Geräts wiederholen (`zb setup`).
  - Messwerte (Leistung, Spannung, Zähler) werden abgefragt, wenn ein Gerät sie nicht von selbst meldet
    (`zb poll 60`, 0 = aus); Geräte am Netz, von denen 5 min nichts kam, werden angesprochen und als
    „antwortet nicht“ gemeldet.
  - Ältere Geräte (Aqara/Xiaomi, manche Tuya) werden nach dem Anlernen nicht mehr aus dem Netz geworfen.

- Einstellungen am Display an den Editor angeglichen *(Beta – gebaut wird noch, am Gerät nicht getestet)*:
  neue Seiten **Home Assistant** (Verbinden, Adresse, Zugangs-Token, Stand; Sprachassistent mit Weg, Aufweckwort,
  Wort, Mikrofon-Verstärkung, Strenge, Vorlesen, „Jetzt zuhören“; ESPHome-Schnittstelle) und **Ton** (Ein/Aus,
  Lautstärken, Hinweistöne); unter Anzeige der Schalter für die schmale Kopfleiste.
- Zigbee-Modul: Befehl `zb scan` (Funkpegel aller Kanäle), Anlern-Schritte stehen im Protokoll.
- Zigbee-Funk einstellbar – am Display (Einstellungen → Zigbee → Funk) und im Editor (Reiter Zigbee):
  **Kanal** 11–26 (Geräte ziehen mit, mit Rückfrage), **Sendeleistung**, **Messwerte abfragen** (Aus bis alle 10 min),
  dazu „Kanäle messen“, „Empfang prüfen“, „Geräte neu einrichten“, „Modul neu starten“, Fehlerzähler und im Editor
  die Meldungen des Moduls. Der gewählte Kanal gilt auch, wenn das Netz neu gebildet wird.
  *(Beta – Display aufgespielt, Seiten noch nicht angesehen; Kanalwechsel nicht getestet)*

- Englische Firmware als fertige Datei (`release/open-simple-ha-display-en.bin`, `ota/…-en.bin`); im Web-Flasher ist
  die Sprache der Firmware wählbar. *(Beta – gebaut, am Gerät noch nicht durchgesehen)*
- Wiki in Deutsch und Englisch im GitHub-Wiki des Projekts (Installation, Home Assistant, Zigbee, Sprachassistent und
  ESPHome, Diagnose); README auf dem aktuellen Stand.

- Web-Flasher online: https://cyclemat.github.io/open-simple-ha-display/flasher/ (GitHub Pages).

- Zigbee-Geräteliste im Wiki: alle Geräte aus der Gerätedatenbank des Moduls mit Einstufung (berechnet, nicht
  einzeln getestet). GitHub-Lauf „Zigbee-Geraeteliste“ (von Hand zu starten) holt die neueste Datenbank von
  Zigbee2MQTT, erneuert `release/zb_drivers.bin`, setzt sie in `release/zigbee-modul-h2.bin` ein und schreibt die
  Liste im Wiki neu. *(Beta – der Lauf ist eingerichtet, aber noch nie gestartet)*
- GitHub-Lauf „Firmware bauen“ (von Hand zu starten): baut Display deutsch und englisch sowie das Zigbee-Modul, legt
  die Dateien in `release/` ab und aktualisiert den Online-Flasher. *(Beta – eingerichtet, noch nie gelaufen)*
- ESPHome-Media-Player: Wiedergabe aus Music Assistant bestätigt.

- **Regeln** (aus Simple Open Camper zurückgeholt): „Wenn … und falls … dann …“ direkt am Display, auch ohne
  Verbindung zu Home Assistant. Auslöser: Zigbee-Meldung (Taster, Bewegungsmelder), Kachel ändert sich, Uhrzeit,
  Zeitabstand, Start. Aktionen: Kachel schalten (auch Geräte aus Home Assistant), Helligkeit, Zigbee-Wert setzen,
  warten, Hinweis, Ton abspielen (Gong, Piepton, Alarm oder MP3 aus `/sounds`). Bearbeitet werden sie im Editor mit
  Bausteinen (Blockly, Knopf „Regeln“); am Display unter Einstellungen → Regeln ein-/ausschalten und testen.
  Ohne Musik-Baustein. *(Beta – gebaut, am Gerät noch nicht getestet)*
- **Energiefluss-Kachel**: zeigt wie „Energie → Jetzt“ in Home Assistant, woher der Strom kommt und wohin er geht
  (Solar, Netz, Haus, Batterie mit Ladestand, laufende Punkte). Die Leistungssensoren nimmt das Display aus den
  Energie-Einstellungen von Home Assistant; im Editor „Energiefluss“ aus der Geräteliste aufs Panel ziehen.
  Gerechnet wird Schritt für Schritt wie in der Live-Ansicht von Home Assistant; geänderte Energie-Einstellungen
  übernimmt das Display nach spätestens 5 Minuten. *(Beta – am Gerät gesehen, Werte noch nicht bestätigt)*
- **Kamera als ganze Seite**: Schalter „Live-Bild (ganze Seite)“ bei einer Kamera-Kachel – die Kamera füllt die Seite
  und zeigt laufend neue Bilder (je nach Kamera etwa alle 2 Sekunden); erreichbar durch Wischen oder über die
  Seitenreiter. Kleine Kamerabilder werden auf die Fläche vergrößert. *(Beta)*
- **Hinweis am Display aus Home Assistant** (z. B. Türklingel): neue Entität `notify.<name>_hinweis`. Die Nachricht
  erscheint über den ganzen Bildschirm und weckt das Display; ein Wort `camera.xyz` in der Nachricht zeigt dazu das
  Bild dieser Kamera. Mit Titel, Ton und Dauer als JSON:
  `{"title":"Haustür","message":"Es klingelt","camera":"camera.hof","sound":"gong","seconds":30}`.
  *(Beta – gebaut, noch nicht getestet)*
- Zigbee-Modul: Taub-Wächter. Hört das Modul 5 min gar nichts, obwohl Geräte mit Netzstecker (Dosen,
  Unterputz-Schalter) angelernt sind, startet es sich selbst neu (beobachtet nach Unterspannung: Empfänger „taub“,
  erst ein Neustart half). Batteriegeräte zählen nie, ohne Netzgerät ist der Wächter aus. Danach höchstens ein
  Neustart je 30 min, nach 3 erfolglosen Neustarts gibt er auf und meldet „Stromversorgung und Antenne prüfen“.
  Stand in `zb nb`. *(Beta – gebaut, Auslösen nicht getestet)*

### Behoben
- Zigbee-Kanalwechsel: Das Modul forderte die Geräte zum Wechsel auf, blieb aber selbst auf dem alten Kanal. Jetzt
  wechselt es mit und behält den Kanal auch nach einem Neustart. (Am Modul getestet: 17 → 22, Neustart, weiter 22.)
- Einstellungen am Display: letzte Camper-Texte entfernt (Zigbee2MQTT-Hinweise, Verweis auf das falsche Projekt).
- Blättern durch Wischen nach links/rechts funktionierte auf dem großen Panel nicht (die Geste kam nicht beim
  Kachelbereich an). *(Beta – Korrektur aufgespielt, am Gerät noch zu bestätigen)*

### Verbessert
- Zigbee-Modul: eigene Firmware 1.0.0 im eigenen Repo
  [zigbee-h2-coordinator](https://github.com/cyclemat/zigbee-h2-coordinator), dieselbe wie in Simple Open Camper.
  Hier als Untermodul `zigbee-h2/` (nach dem Klonen `git submodule update --init`); das Protokoll zum Display steht
  dort in der README. Das Modul meldet seine eigene Version (`fw 1.0.0`), der Web-Flasher zeigt sie an.
- Zigbee-Modul: nicht bestätigte Ein/Aus-Befehle werden wie bei Zigbee2MQTT wiederholt, dabei wird die Netzadresse
  des Geräts neu erfragt. *(Beta)*
- Zigbee-Modul: Abfragezeitraum der Messwerte je Steckdose in den Einstellungen des Geräts
  („measurement poll interval“, 0–3600 s, 0 = nie).
- Zigbee-Modul: Warnung „Antenne am Funkmodul prüfen“, wenn das stärkste Netzgerät 10 min lang schwächer als
  −88 dBm ankommt (im Zigbee-Protokoll). *(Beta)*
- Zustandsmeldungen an Home Assistant gehen über den schnellen Sendeweg.
- Nach einem Schaltbefehl gilt 10 s lang der gesendete Zustand; verspätete, widersprechende Rückmeldungen eines
  Zigbee-Geräts werden verworfen und der echte Zustand nachgefragt.
- Zigbee-Modul: Schaltbefehle gehen je Gerät geordnet hinaus – einer zur Zeit, bei schnellem Tippen zählt nur der
  letzte Wunsch, bei Fehler bis zu zwei Wiederholungen. *(Beta – gebaut, noch nicht auf dem Modul)*
- Serielle Diagnose nimmt lange Befehle an (160 statt 32 Zeichen).
- Zigbee-Modul: Nach dem Anlernen gehen Binden, Melden und Abfragen nacheinander statt alle auf einmal hinaus;
  abgelehntes Binden/Melden steht im Protokoll. Die Geräteliste wird nur noch bei Änderungen und zeitversetzt
  gespeichert (das Speichern unterbricht den Funk kurz). *(Beta)*

### Bekannt / offen
- Funkstrecke Zigbee-Modul ↔ Steckdose: Rückmeldungen kamen im Test teils stark verspätet oder gar nicht
  (Ursache ungeklärt, Verdacht: WLAN stört den Zigbee-Empfang oder Firmware des Moduls).
- Englische Texte für alles Neue fehlen noch.
- Quellen der abgeschalteten Camper-Module liegen noch im Projekt (per Schalter aus).
