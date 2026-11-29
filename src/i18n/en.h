// Uebersetzung der Panel-Oberflaeche: en
// Links der deutsche Originaltext (nicht aendern), rechts die Uebersetzung. "" = noch nicht uebersetzt,
// dann bleibt der Text deutsch. Pflege mit: python tools/i18n_update.py en
// Platzhalter wie %d, %s, %u und Sonderzeichen (\xE2\x80\xAF) in der Uebersetzung beibehalten.
// clang-format off
{"Ton lässt sich nicht starten (Speicher/I2S).", "Sound cannot start (memory/I2S)."},  // src/audio.cpp:524
{"Keine SD-Karte", "No SD card"},  // src/audio.cpp:532
{"Keine MP3-Dateien im Ordner /music der SD-Karte", "No MP3 files in the /music folder of the SD card"},  // src/audio.cpp:536
{"Datei lässt sich nicht öffnen", "Cannot open the file"},  // src/audio.cpp:544
{"Home Assistant", ""},  // src/audio.cpp:664
{"Stream lässt sich nicht öffnen", "Cannot open the stream"},  // src/audio.cpp:671
{"ELECROW CrowPanel Advanced 7\" (V1.0)", ""},  // src/board_p4_boards.cpp:24
{"ELECROW CrowPanel Advanced 7\" (V1.1)", ""},  // src/board_p4_boards.cpp:25
{"ELECROW CrowPanel Advanced 7\" (V1.2)", ""},  // src/board_p4_boards.cpp:26
{"kein Touch erkannt", "no touch detected"},  // src/board_p4_hw.cpp:31
{" 0x%02X", " 0x%02X"},  // src/board_p4_hw.cpp:154
{"GT%c%c%c%c @0x%02X, %ux%u", "GT%c%c%c%c @0x%02X, %ux%u"},  // src/board_p4_hw.cpp:230
{"Datei ", "File "},  // src/c6_update.cpp:62
{" nicht gefunden (SD-Karte eingesteckt?)", " not found (SD card inserted?)"},  // src/c6_update.cpp:62
{" ist keine Firmware für den ESP32-C6", " is not firmware for the ESP32-C6"},  // src/c6_update.cpp:73
{"Funkchip nicht bereit", "Radio chip not ready"},  // src/c6_update.cpp:78
{"Schreiben in den Funkchip fehlgeschlagen", "Writing to the radio chip failed"},  // src/c6_update.cpp:94
{"Download oder Schreiben fehlgeschlagen – WLAN mit Internet? Einzelheiten im seriellen Log", "Download or writing failed – Wi-Fi with internet? Details in the serial log"},  // src/c6_update.cpp:104
{"Funkmodul aktualisiert – Panel startet neu.", "Radio module updated – the panel restarts."},  // src/c6_update.cpp:109
{"Funkmodul-Update fehlgeschlagen: %s", "Radio module update failed: %s"},  // src/c6_update.cpp:113
{"Das Update läuft schon", "The update is already running"},  // src/c6_update.cpp:120
{"Keine Datei c6.bin auf der SD-Karte", "No file c6.bin on the SD card"},  // src/c6_update.cpp:128
{"Kein WLAN – das Update kommt aus dem Internet", "No Wi-Fi – the update comes from the internet"},  // src/c6_update.cpp:132
{"Kein Speicher für den Update-Task", "No memory for the update task"},  // src/c6_update.cpp:141
{"Ausgeschaltet", "Switched off"},  // src/esph.cpp:153
{"CrowPanel Advanced 7\" (ESP32-P4)", ""},  // src/esph.cpp:228
{"Elecrow", ""},  // src/esph.cpp:232
{"Lautsprecher", "Speaker"},  // src/esph.cpp:243
{"Verbunden", "Connected"},  // src/esph.cpp:474
{"Home Assistant konnte den Sprachassistenten nicht starten", "Home Assistant could not start the voice assistant"},  // src/esph.cpp:525
{"Wartet auf Home Assistant", "Waiting for Home Assistant"},  // src/esph.cpp:572
{"Verbindung zu Home Assistant getrennt", "Connection to Home Assistant lost"},  // src/esph.cpp:578
{"Wartet auf WLAN", "Waiting for Wi-Fi"},  // src/esph.cpp:671
{"Port 6053 lässt sich nicht öffnen", "Cannot open port 6053"},  // src/esph.cpp:699
{"Home Assistant will verschlüsseln – bitte ohne Schlüssel einrichten", "Home Assistant wants encryption – please set up without a key"},  // src/esph.cpp:742
{"Nicht eingerichtet", "Not set up"},  // src/ha.cpp:69
{"Token abgelehnt – in Home Assistant ein neues Token erzeugen", "Token rejected – create a new token in Home Assistant"},  // src/ha.cpp:304
{"Adresse ungültig", "Invalid address"},  // src/ha.cpp:479
{"Verbinde mit %s …", "Connecting to %s …"},  // src/ha.cpp:492
{"Getrennt, verbinde neu …", "Disconnected, reconnecting …"},  // src/ha.cpp:577
{"%s:%d nicht erreichbar", "%s:%d not reachable"},  // src/ha.cpp:579
{"Warte auf WLAN …", "Waiting for Wi-Fi …"},  // src/ha.cpp:626
{"nicht erreichbar", "not reachable"},  // src/ha.cpp:689
{"Alarm", "Alarm"},  // src/ha.cpp:696
{"OK", "OK"},  // src/ha.cpp:696
{"Update da", "Update available"},  // src/ha.cpp:700
{"An", "On"},  // src/ha.cpp:701
{"Aus", "Off"},  // src/ha.cpp:701
{"offen", "open"},  // src/ha.cpp:704
{"zu", "closed"},  // src/ha.cpp:705
{"öffnet …", "opening …"},  // src/ha.cpp:706
{"schließt …", "closing …"},  // src/ha.cpp:707
{"verriegelt", "locked"},  // src/ha.cpp:710
{"entriegelt", "unlocked"},  // src/ha.cpp:711
{"verriegelt …", "locking …"},  // src/ha.cpp:712
{"entriegelt …", "unlocking …"},  // src/ha.cpp:713
{"klemmt", "jammed"},  // src/ha.cpp:714
{"Heizen", "Heat"},  // src/ha.cpp:719
{"Kühlen", "Cool"},  // src/ha.cpp:720
{"Heizen/Kühlen", "Heat/cool"},  // src/ha.cpp:721
{"Automatik", "Auto"},  // src/ha.cpp:722
{"Entfeuchten", "Dry"},  // src/ha.cpp:723
{"Lüften", "Fan"},  // src/ha.cpp:724
{"Eco", "Eco"},  // src/ha.cpp:725
{"spielt", "playing"},  // src/ha.cpp:728
{"Pause", "Pause"},  // src/ha.cpp:729
{"bereit", "idle"},  // src/ha.cpp:730
{"Standby", "Standby"},  // src/ha.cpp:731
{"lädt …", "loading …"},  // src/ha.cpp:732
{"zu Hause", "home"},  // src/ha.cpp:735
{"unterwegs", "away"},  // src/ha.cpp:736
{"unscharf", "disarmed"},  // src/ha.cpp:739
{"scharf (zu Hause)", "armed (home)"},  // src/ha.cpp:740
{"scharf (abwesend)", "armed (away)"},  // src/ha.cpp:741
{"scharf (Nacht)", "armed (night)"},  // src/ha.cpp:742
{"wird scharf …", "arming …"},  // src/ha.cpp:743
{"Verzögerung …", "pending …"},  // src/ha.cpp:744
{"ALARM", "ALARM"},  // src/ha.cpp:745
{"arbeitet", "working"},  // src/ha.cpp:748
{"in der Station", "docked"},  // src/ha.cpp:749
{"fährt zurück", "returning"},  // src/ha.cpp:750
{"Fehler", "Fault"},  // src/ha.cpp:753
{"läuft", ""},  // src/ha.cpp:766
{"Licht", "Light"},  // src/ha.cpp:978
{"Schalter", "Switch"},  // src/ha.cpp:978
{"kW", ""},  // src/ha.cpp:1039
{"Energie: %s%s", ""},  // src/ha.cpp:1046
{"Einstellungen geladen", ""},  // src/ha.cpp:1046
{"noch keine Antwort", ""},  // src/ha.cpp:1046
{" (Fehler)", ""},  // src/ha.cpp:1047
{"Netz", "Grid"},  // src/ha.cpp:1049
{"Solar", "Solar"},  // src/ha.cpp:1049
{"Batterie", "Battery"},  // src/ha.cpp:1049
{"Haus", ""},  // src/ha.cpp:1049
{"  %s %c %s = %s %s", ""},  // src/ha.cpp:1055
{"(kein Wert)", ""},  // src/ha.cpp:1056
{"  Ladestand %s = %s", ""},  // src/ha.cpp:1061
{"  roh: %s", ""},  // src/ha.cpp:1065
{"Home Assistant ist nicht verbunden.", "Home Assistant is not connected."},  // src/ha.cpp:1075
{"In Home Assistant sind unter Einstellungen > Dashboards > Energie keine Leistungssensoren eingetragen.", "No power sensors are configured in Home Assistant under Settings > Dashboards > Energy."},  // src/ha.cpp:1080
{"Energiefluss", "Energy flow"},  // src/ha.cpp:1137
{"Ziel ", "Target"},  // src/ha.cpp:1183
{"Tippen zum Starten", "Tap to start"},  // src/ha.cpp:1211
{"ausgeschaltet", "switched off"},  // src/ha.cpp:1213
{"Akku ", "Battery "},  // src/ha.cpp:1228
{"Kamera", "Camera"},  // src/ha.cpp:1257
{"eigenes Zigbee-Gerät", "own Zigbee device"},  // src/ha.cpp:1265
{"nicht in Home Assistant", "not in Home Assistant"},  // src/ha.cpp:1265
{"Home Assistant nicht verbunden", "Home Assistant not connected"},  // src/ha.cpp:1265
{"Betriebsart", "Mode"},  // src/ha.cpp:1347
{"Stopp", "Stop"},  // src/ha.cpp:1361
{"Öffnen", "Open"},  // src/ha.cpp:1370
{"Zurück", "Back"},  // src/ha.cpp:1372
{"Weiter", "Next"},  // src/ha.cpp:1374
{"Quelle", "Source"},  // src/ha.cpp:1378
{"Voreinstellung", "Preset"},  // src/ha.cpp:1394
{"Auswahl", "Selection"},  // src/ha.cpp:1408
{"Anlagen mit Code lassen sich hier nicht schalten.", "Alarm panels with a code cannot be operated here."},  // src/ha.cpp:1430
{"Auslösen", "Trigger"},  // src/ha.cpp:1435
{"Abbrechen", "Cancel"},  // src/ha.cpp:1440
{"Zurücksetzen", "Reset"},  // src/ha.cpp:1444
{"Art", "Type"},  // src/ha.cpp:1456
{"Entität", "Entity"},  // src/ha.cpp:1459
{"Home Assistant nicht eingerichtet", "Home Assistant not set up"},  // src/ha_cam.cpp:85
{"Kein Speicher", "Out of memory"},  // src/ha_cam.cpp:104
{"Bearer ", ""},  // src/ha_cam.cpp:111
{"Authorization", ""},  // src/ha_cam.cpp:112
{"Home Assistant nicht erreichbar", "Home Assistant not reachable"},  // src/ha_cam.cpp:121
{"Token abgelehnt", "Token rejected"},  // src/ha_cam.cpp:123
{"Kamera nicht gefunden", "Camera not found"},  // src/ha_cam.cpp:123
{"Kein Bild", "No image"},  // src/ha_cam.cpp:124
{" (HTTP ", ""},  // src/ha_cam.cpp:124
{"Bild zu groß", "Image too large"},  // src/ha_cam.cpp:126
{"Kein JPEG-Bild", "Not a JPEG image"},  // src/ha_cam.cpp:128
{"Bild nicht lesbar (progressives JPEG?)", "Cannot read the image (progressive JPEG?)"},  // src/ha_cam.cpp:180
{"Bild nicht lesbar", "Cannot read the image"},  // src/ha_cam.cpp:194
{"hPa", ""},  // src/ha_mqtt.cpp:190
{"kWh", "kWh"},  // src/ha_mqtt.cpp:195
{"'] in [true, 'ON', 'on', 1]", ""},  // src/ha_mqtt.cpp:308
{"MQTT ", ""},  // src/main.cpp:88
{" · HA ", ""},  // src/main.cpp:91
{" · Zigbee-Modul ", " · Zigbee module "},  // src/main.cpp:94
{" · Panel-WLAN ", " · Panel Wi-Fi "},  // src/main.cpp:98
{" Teilnehmer", " clients"},  // src/main.cpp:98
{" · Sockets ", ""},  // src/main.cpp:101
{" (TCP ", ""},  // src/main.cpp:101
{", UDP ", ""},  // src/main.cpp:102
{"Sockets fast voll (", "Sockets almost full ("},  // src/main.cpp:116
{"nach 10 s", "after 10 s"},  // src/main.cpp:212
{"nach 60 s", "after 60 s"},  // src/main.cpp:213
{"Internet", "Internet"},  // src/net.cpp:109
{"Uhrenchip", "RTC chip"},  // src/net.cpp:129
{"WLAN ausgeschaltet", "Wi-Fi switched off"},  // src/net.cpp:131
{"Panel-WLAN %s aktiv", "Panel Wi-Fi %s active"},  // src/net.cpp:153
{"Heimnetz nicht eingerichtet", "Home network not set up"},  // src/net.cpp:165
{"Panel-WLAN %s aktiv, %d %s verbunden", "Panel Wi-Fi %s active, %d %s connected"},  // src/net.cpp:255
{"Gerät", "device"},  // src/net.cpp:256
{"Geräte", "devices"},  // src/net.cpp:256
{"Verbunden mit %s", "Connected to %s"},  // src/net.cpp:263
{"Verbindung verloren, verbinde neu …", "Connection lost, reconnecting …"},  // src/net.cpp:268
{"Passwort falsch?", "Wrong password?"},  // src/net.cpp:274
{"Netz %s nicht gefunden", "Network %s not found"},  // src/net.cpp:276
{"Browser", "Browser"},  // src/net.cpp:443
{"von Hand", "manually"},  // src/net.cpp:452
{"kein Akku", "no battery"},  // src/power.cpp:59
{"USB, lädt", "USB, charging"},  // src/power.cpp:60
{"USB, Akku voll", "USB, battery full"},  // src/power.cpp:61
{"Akkubetrieb", "on battery"},  // src/power.cpp:62
{"wird ermittelt …", "detecting …"},  // src/power.cpp:63
{"Gerät fehlt: ", ""},  // src/rules.cpp:296
{"Gerät lässt sich nicht schalten", ""},  // src/rules.cpp:303
{"Gerät ist nicht dimmbar", ""},  // src/rules.cpp:320
{"Regel fehlt: ", "Rule missing: "},  // src/rules.cpp:331
{"Regel „%s“ an", "Rule “%s” on"},  // src/rules.cpp:336
{"Regel „%s“ aus", "Rule “%s” off"},  // src/rules.cpp:336
{"  Fehler: ", ""},  // src/rules.cpp:348
{"  Regel \"", ""},  // src/rules.cpp:354
{"\": ausgeschaltet", ""},  // src/rules.cpp:354
{"\": Bedingung nicht erfuellt", ""},  // src/rules.cpp:358
{"\" ausgeloest", ""},  // src/rules.cpp:361
{"Zigbee ", ""},  // src/rules.cpp:373
{"Regeln zu gross (max. 64 KB)", "Rules too large (max. 64 KB)"},  // src/rules.cpp:521
{"Speichern fehlgeschlagen (Dateisystem)", ""},  // src/rules.cpp:529
{"Fehler: ", ""},  // src/rules.cpp:564
{"wartet noch %d:%02d", ""},  // src/rules.cpp:568
{"noch nicht ausgelöst", ""},  // src/rules.cpp:571
{"zuletzt vor %d s", ""},  // src/rules.cpp:574
{"zuletzt vor %d min", ""},  // src/rules.cpp:575
{"zuletzt vor %d h", ""},  // src/rules.cpp:576
{"Regeln: %u", ""},  // src/rules.cpp:581
{"  [%u] %s", ""},  // src/rules.cpp:585
{"Letzte Ereignisse:", ""},  // src/rules.cpp:587
{"Regeln sind in dieser Firmware nicht eingebaut", "Rules are not included in this firmware"},  // src/rules.cpp:609
{"nicht geprüft", "not checked"},  // src/sdcard.cpp:20
{"kein Kartenleser", "no card reader"},  // src/sdcard.cpp:29
{"Karte nicht lesbar (FAT32 oder exFAT nötig)", "Card not readable (FAT32 or exFAT required)"},  // src/sdcard.cpp:47
{"keine Karte eingesteckt", "no card inserted"},  // src/sdcard.cpp:47
{"open-simple-HA-%04X", ""},  // src/settings.cpp:81
{"wartet auf WLAN", "waiting for Wi-Fi"},  // src/tailscale.cpp:63
{"verbindet …", "connecting …"},  // src/tailscale.cpp:64
{"meldet sich an …", "logging in …"},  // src/tailscale.cpp:65
{"verbindet neu …", "reconnecting …"},  // src/tailscale.cpp:67
{"Anmeldung abgelehnt – Auth-Key abgelaufen oder Gerät nicht freigegeben", "Login rejected – auth key expired or device not approved"},  // src/tailscale.cpp:69
{"wartet auf Anmeldung (Link öffnen)", "waiting for login (open the link)"},  // src/tailscale.cpp:70
{"startet …", "starting …"},  // src/tailscale.cpp:192
{"Tailscale ", ""},  // src/tailscale.cpp:232
{" Geräte)", " devices)"},  // src/tailscale.cpp:232
{"Datei nicht lesbar oder größer als 300 KB", "File not readable or larger than 300 KB"},  // src/user_icons.cpp:79
{"Kein gültiges PNG", "Not a valid PNG"},  // src/user_icons.cpp:87
{"Bild höchstens 512 × 512 Pixel", "Image at most 512 × 512 pixels"},  // src/user_icons.cpp:93
{"Name: 1–20 Zeichen aus a–z, 0–9, - und _", "Name: 1–20 characters from a–z, 0–9, - and _"},  // src/user_icons.cpp:223
{"Datei ist kein PNG", "File is not a PNG"},  // src/user_icons.cpp:227
{"Zu wenig Speicher im Panel", "Not enough memory in the panel"},  // src/user_icons.cpp:232
{"Speichern im Flash fehlgeschlagen", "Saving to flash failed"},  // src/user_icons.cpp:237
{"Ich habe nichts verstanden.", "I did not understand anything."},  // src/voice.cpp:144
{"In Home Assistant ist keine Spracherkennung eingerichtet.", "No speech recognition is set up in Home Assistant."},  // src/voice.cpp:146
{"In Home Assistant ist kein Sprachassistent eingerichtet.", "No voice assistant is set up in Home Assistant."},  // src/voice.cpp:147
{"In Home Assistant ist keine Aufweckwort-Erkennung eingerichtet (openWakeWord).", "No wake word detection is set up in Home Assistant (openWakeWord)."},  // src/voice.cpp:149
{"In Home Assistant ist keine Sprachausgabe eingerichtet.", "No text-to-speech is set up in Home Assistant."},  // src/voice.cpp:150
{"Zeit abgelaufen.", "Timed out."},  // src/voice.cpp:151
{"Fehler im Sprachassistenten", "Voice assistant error"},  // src/voice.cpp:152
{"Mikrofon lässt sich nicht starten", "Cannot start the microphone"},  // src/voice.cpp:175
{"Bereit – wartet auf das Aufweckwort", "Ready – waiting for the wake word"},  // src/voice.cpp:219
{"Aufweckwort-Modell fehlt", "Wake word model missing"},  // src/voice.cpp:219
{"Bereit", "Ready"},  // src/voice.cpp:220
{"Home Assistant hat das Display (ESPHome) nicht als Sprach-Satellit verbunden.", "Home Assistant has not connected the display (ESPHome) as a voice satellite."},  // src/voice.cpp:241
{"Mikrofon liefert keine Daten", "Microphone delivers no data"},  // src/voice.cpp:261
{"Keine Antwort von Home Assistant.", "No answer from Home Assistant."},  // src/voice.cpp:380
{"Noch keine Geräteliste empfangen", "No device list received yet"},  // src/z2m.cpp:75
{"Geräteliste empfangen (%u KB), wird ausgewertet …", "Device list received (%u KB), processing …"},  // src/z2m.cpp:210
{"Zugang abgelehnt – Benutzer/Passwort prüfen", "Access denied – check user/password"},  // src/z2m.cpp:332
{"Verbindung vom Broker abgelehnt", "Connection refused by the broker"},  // src/z2m.cpp:333
{"Broker %s:%u nicht erreichbar", "Broker %s:%u not reachable"},  // src/z2m.cpp:335
{"zu groß", "too large"},  // src/z2m.cpp:346
{"zu wenig Speicher", "not enough memory"},  // src/z2m.cpp:352
{"Geräteliste %s (%u KB, frei %u KB)", "Device list %s (%u KB, free %u KB)"},  // src/z2m.cpp:361
{"MQTT ausgeschaltet", "MQTT switched off"},  // src/z2m.cpp:403
{"MQTT-Client konnte nicht starten", "MQTT client could not start"},  // src/z2m.cpp:447
{"%u Geräte mit Lampe/Schalter aus dem Zwischenspeicher – im Editor neu laden", "%u devices with light/switch from the cache – reload in the editor"},  // src/z2m.cpp:580
{"Geräteliste nicht lesbar (%s, %u KB)", "Device list not readable (%s, %u KB)"},  // src/z2m.cpp:619
{", einige ohne Gerätedefinition", ", some without device definition"},  // src/z2m.cpp:714
{"Geräteliste wird geholt …", "Fetching the device list …"},  // src/z2m.cpp:771
{"Warte, bis sich der Hub mit dem Panel-WLAN verbindet …", "Waiting for the hub to connect to the panel Wi-Fi …"},  // src/z2m.cpp:799
{"Suche MQTT-Broker im Panel-WLAN …", "Looking for MQTT broker in the panel Wi-Fi …"},  // src/z2m.cpp:802
{"Kein Broker im Panel-WLAN gefunden – läuft Mosquitto auf dem Hub?", "No broker found in the panel Wi-Fi – is Mosquitto running on the hub?"},  // src/z2m.cpp:809
{"Keine Geräteliste unter „%s/bridge/devices“ – Basis-Topic prüfen", "No device list at “%s/bridge/devices” – check the base topic"},  // src/z2m.cpp:821
{"Keine Verbindung zu MQTT", "No connection to MQTT"},  // src/z2m.cpp:1099
{"Name darf nicht leer sein", "Name must not be empty"},  // src/z2m.cpp:1103
{"Die Zeichen # und + sind nicht erlaubt", "The characters # and + are not allowed"},  // src/z2m.cpp:1104
{"Name darf nicht auf /Zahl enden", "Name must not end with /number"},  // src/z2m.cpp:1108
{"Gerät nicht gefunden", "Device not found"},  // src/z2m.cpp:1115
{"Modul gestartet", "Module started"},  // src/zb_direct.cpp:138
{"Geraet angemeldet: ", "Device joined: "},  // src/zb_direct.cpp:177
{" (bekannt)", " (known)"},  // src/zb_direct.cpp:177
{" – wird abgefragt", " – being interviewed"},  // src/zb_direct.cpp:177
{"Geraet abgemeldet: ", "Device left: "},  // src/zb_direct.cpp:187
{"Nicht gesetzt: ", "Not set: "},  // src/zb_direct.cpp:248
{"Treiber: ", "Driver: "},  // src/zb_direct.cpp:269
{"Kein Treiber gefunden", "No driver found"},  // src/zb_direct.cpp:273
{"Anlernen offen (", "Pairing open ("},  // src/zb_direct.cpp:278
{"Anlernen geschlossen", "Pairing closed"},  // src/zb_direct.cpp:278
{" % rF", " % RH"},  // src/zb_direct.cpp:555
{" kWh", ""},  // src/zb_direct.cpp:556
{" lx", ""},  // src/zb_direct.cpp:557
{"kurz", "short"},  // src/zb_direct.cpp:567
{"doppelt", "double"},  // src/zb_direct.cpp:567
{"lang", "long"},  // src/zb_direct.cpp:567
{"Taste ", "Button "},  // src/zb_direct.cpp:568
{"Bewegung", ""},  // src/zb_direct.cpp:583
{"ruhig", "clear"},  // src/zb_direct.cpp:583
{"Wasser!", "Water!"},  // src/zb_direct.cpp:584
{"trocken", "dry"},  // src/zb_direct.cpp:584
{"Werte", "Values"},  // src/zb_direct.cpp:630
{"Netz wird neu gebildet", "Network is being re-formed"},  // src/zb_direct.cpp:706
{"Zigbee: Anlernen %d s angefordert", ""},  // src/zb_direct.cpp:1011
{"Zigbee: Anlernen schliessen", ""},  // src/zb_direct.cpp:1011
{"Zigbee: Zustaende angefordert", ""},  // src/zb_direct.cpp:1016
{"Zigbee: \"%s\" ans Modul gesendet (Ergebnis mit \"zb\" unter log)", ""},  // src/zb_direct.cpp:1022
{"Zigbee: Mitschrift Schalten %s", ""},  // src/zb_direct.cpp:1041
{"Zigbee: Diagnose im Modul %s (Ausgabe mit \"zb\" unter log)", ""},  // src/zb_direct.cpp:1049
{"raw ", ""},  // src/zb_direct.cpp:1052
{"Zigbee: gesendet %s", ""},  // src/zb_direct.cpp:1054
{"WLAN verbinden …", "Connecting to Wi-Fi …"},  // src/ui/ui_boot.cpp:36
{"Mit Home Assistant verbinden …", "Connecting to Home Assistant …"},  // src/ui/ui_boot.cpp:36
{"Geräte und Entitäten laden …", "Loading devices and entities …"},  // src/ui/ui_boot.cpp:36
{"Oberfläche starten …", "Starting the interface …"},  // src/ui/ui_boot.cpp:37
{"Oberfläche", "Interface"},  // src/ui/ui_boot.cpp:38
{"HA", ""},  // src/ui/ui_boot.cpp:170
{"Firmware %s", ""},  // src/ui/ui_boot.cpp:221
{"Nicht erreichbar", "Not reachable"},  // src/ui/ui_detail.cpp:174
{"  ·  Kanal ", "  ·  Channel"},  // src/ui/ui_detail.cpp:261
{"Helligkeit", "Brightness"},  // src/ui/ui_detail.cpp:300
{"Farbtemperatur", "Colour temperature"},  // src/ui/ui_detail.cpp:305
{"Sättigung", "Saturation"},  // src/ui/ui_detail.cpp:315
{"Schaltbares Gerät ohne weitere Einstellungen.", "Switchable device without further settings."},  // src/ui/ui_detail.cpp:349
{"Diese Lampe lässt sich nur ein- und ausschalten.", "This light can only be switched on and off."},  // src/ui/ui_detail.cpp:350
{"Energiefluss wird geladen …", "Loading energy flow …"},  // src/ui/ui_energy.cpp:187
{"Ausführen", "Run"},  // src/ui/ui_ha.cpp:77
{"Bild wird geholt …", "Fetching image …"},  // src/ui/ui_ha.cpp:308
{"Tippen zum Schließen", "Tap to close"},  // src/ui/ui_ha.cpp:318
{"Kamera: Vollbild %s, Bilder gezeigt %u, letztes Bild nach %u ms", ""},  // src/ui/ui_ha.cpp:500
{"ABC", "ABC"},  // src/ui/ui_input.cpp:11
{"Übernehmen", "Apply"},  // src/ui/ui_input.cpp:145
{"Zigbee-Modul nicht verbunden", "Zigbee module not connected"},  // src/ui/ui_main.cpp:21
{"nicht verfügbar", "not available"},  // src/ui/ui_main.cpp:23
{"Unbekanntes Gerät", "Unknown device"},  // src/ui/ui_main.cpp:88
{"Keine Verbindung zum MQTT-Broker.", "No connection to the MQTT broker."},  // src/ui/ui_main.cpp:295
{"Noch keine Verbindung zum MQTT-Broker.", "No connection to the MQTT broker yet."},  // src/ui/ui_main.cpp:530
{"Geräte wurden verteilt. Feinschliff im Browser-Editor.", "Devices have been arranged. Fine-tune in the browser editor."},  // src/ui/ui_main.cpp:534
{"Willkommen", "Welcome"},  // src/ui/ui_main.cpp:557
{"Verbinde das Display hier mit deinem WLAN – oder wähle am Handy das WLAN „%s“ (Passwort %s): dort öffnet sich die Einrichtung von selbst, sonst http://4.3.2.1/ aufrufen.", "Connect the display to your Wi-Fi here – or choose the Wi-Fi “%s” on your phone (password %s): the setup opens by itself there, otherwise open http://4.3.2.1/."},  // src/ui/ui_main.cpp:559
{"Home Assistant einrichten", "Set up Home Assistant"},  // src/ui/ui_main.cpp:566
{"Öffne im Browser http://%s/ und trage unter Einstellungen → Home Assistant die Adresse und ein langlebiges Zugangs-Token ein (in Home Assistant: Profil → Sicherheit).", "Open http://%s/ in the browser and enter the address and a long-lived access token under Settings → Home Assistant (in Home Assistant: profile → Security)."},  // src/ui/ui_main.cpp:568
{"Kein MQTT-Broker eingerichtet", "No MQTT broker set up"},  // src/ui/ui_main.cpp:575
{"MQTT ist eingeschaltet, aber es ist noch kein Broker eingerichtet. Unter Einstellungen → MQTT die Adresse eintragen oder MQTT ausschalten, wenn du es nicht brauchst.", "MQTT is switched on, but no broker is set up yet. Under Settings → MQTT enter the address or switch MQTT off if you don’t need it."},  // src/ui/ui_main.cpp:576
{"Panel-WLAN ist bereit", "Panel Wi-Fi is ready"},  // src/ui/ui_main.cpp:581
{"Verbinde den SMHUB Nano im WLAN-Menü mit „%s“, Passwort %s. Das Panel findet den MQTT-Broker darauf von selbst. Stand: %s", "Connect the SMHUB Nano in its Wi-Fi menu to “%s”, password %s. The panel finds the MQTT broker on it automatically. Status: %s"},  // src/ui/ui_main.cpp:583
{"Noch keine Geräte auf dem Panel", "No devices on the panel yet"},  // src/ui/ui_main.cpp:590
{"Ordne sie im Browser an: http://%s/ – oder lass alle Lampen und Schalter automatisch verteilen.", "Arrange them in the browser: http://%s/ – or let all lights and switches be placed automatically."},  // src/ui/ui_main.cpp:591
{"Diese Seite ist leer", "This page is empty"},  // src/ui/ui_main.cpp:597
{"Zieh im Editor unter http://%s/ Geräte auf diese Seite.", "Drag devices onto this page in the editor at http://%s/."},  // src/ui/ui_main.cpp:598
{"Netzwerk einrichten", "Set up network"},  // src/ui/ui_main.cpp:614
{"Status", "Status"},  // src/ui/ui_main.cpp:615
{"MQTT einrichten", "Set up MQTT"},  // src/ui/ui_main.cpp:616
{"Adresse anzeigen", "Show address"},  // src/ui/ui_main.cpp:617
{"Automatisch anordnen", "Arrange automatically"},  // src/ui/ui_main.cpp:619
{"Zustand", "State"},  // src/ui/ui_main.cpp:663
{"Modell", "Model"},  // src/ui/ui_main.cpp:666
{"Kein WLAN: %s  –  antippen, um ein Netz zu wählen", "No Wi-Fi: %s  –  tap to choose a network"},  // src/ui/ui_main.cpp:739
{"Nur am Display bedienbar.", "Can only be operated on the display."},  // src/ui/ui_main.cpp:873
{"Gerät nicht gefunden.", "Device not found."},  // src/ui/ui_main.cpp:878
{"Kein Schalter.", "Not a switch."},  // src/ui/ui_main.cpp:891
{"Neues Zigbee-Gerät – Kachel angelegt.", "New Zigbee device – tile created."},  // src/ui/ui_main.cpp:1096
{"Neue Zigbee-Geräte – Kacheln angelegt.", "New Zigbee devices – tiles created."},  // src/ui/ui_main.cpp:1096
{"Das ist ein Zigbee-Gerät dieses Displays – bitte seine Zigbee-Kachel verwenden.", "This is a Zigbee device of this display – please use its Zigbee tile."},  // src/ui/ui_main.cpp:1156
{"Diese Entität gibt es in Home Assistant nicht (mehr).", "This entity does not exist in Home Assistant (any more)."},  // src/ui/ui_main.cpp:1157
{"Dieses Gerät ist gerade nicht verfügbar.", "This device is currently not available."},  // src/ui/ui_main.cpp:1160
{"Sonntag", "Sunday"},  // src/ui/ui_saver.cpp:33
{"Montag", "Monday"},  // src/ui/ui_saver.cpp:33
{"Dienstag", "Tuesday"},  // src/ui/ui_saver.cpp:33
{"Mittwoch", "Wednesday"},  // src/ui/ui_saver.cpp:33
{"Donnerstag", "Thursday"},  // src/ui/ui_saver.cpp:33
{"Freitag", "Friday"},  // src/ui/ui_saver.cpp:33
{"Samstag", "Saturday"},  // src/ui/ui_saver.cpp:33
{"Januar", "January"},  // src/ui/ui_saver.cpp:34
{"Februar", "February"},  // src/ui/ui_saver.cpp:34
{"März", "March"},  // src/ui/ui_saver.cpp:34
{"April", "April"},  // src/ui/ui_saver.cpp:34
{"Mai", "May"},  // src/ui/ui_saver.cpp:34
{"Juni", "June"},  // src/ui/ui_saver.cpp:34
{"Juli", "July"},  // src/ui/ui_saver.cpp:34
{"August", "August"},  // src/ui/ui_saver.cpp:35
{"September", "September"},  // src/ui/ui_saver.cpp:35
{"Oktober", "October"},  // src/ui/ui_saver.cpp:35
{"November", "November"},  // src/ui/ui_saver.cpp:35
{"Dezember", "December"},  // src/ui/ui_saver.cpp:35
{"Ecke getroffen! (%lu)", "Corner hit! (%lu)"},  // src/ui/ui_saver.cpp:154
{"Los!", "Go!"},  // src/ui/ui_saver.cpp:340
{"Links gewinnt!", "Left wins!"},  // src/ui/ui_saver.cpp:402
{"Rechts gewinnt!", "Right wins!"},  // src/ui/ui_saver.cpp:402
{"Verbinde mit ", "Connect to"},  // src/ui/ui_settings.cpp:112
{"Passwort für ", "Password for"},  // src/ui/ui_settings.cpp:117
{"WLAN-Passwort eingeben. Mit dem Auge-Symbol wird es sichtbar.", "Enter the Wi-Fi password. The eye icon makes it visible."},  // src/ui/ui_settings.cpp:118
{"Die Suche hat nicht geklappt. Bitte noch einmal auf „Netzwerke suchen“ tippen.", "The scan did not work. Please tap “Search networks” again."},  // src/ui/ui_settings.cpp:138
{"Keine Netze gefunden. Das Panel unterstützt nur 2,4 GHz.", "No networks found. The panel only supports 2.4 GHz."},  // src/ui/ui_settings.cpp:139
{"Suche nach Netzen …", "Searching for networks …"},  // src/ui/ui_settings.cpp:167
{"Netzname (SSID)", "Network name (SSID)"},  // src/ui/ui_settings.cpp:173
{"Name des verborgenen Netzes, genau wie im Router eingetragen.", "Name of the hidden network, exactly as set in the router."},  // src/ui/ui_settings.cpp:174
{"Panel startet neu …", "Panel is restarting …"},  // src/ui/ui_settings.cpp:189
{"Netzwerk", "Network"},  // src/ui/ui_settings.cpp:193
{"Router", "Router"},  // src/ui/ui_settings.cpp:193
{"Kombi", "Combined"},  // src/ui/ui_settings.cpp:193
{"WLAN aus", "Wi-Fi off"},  // src/ui/ui_settings.cpp:193
{"Panel und Hub hängen beide im Heimnetz.", "Panel and hub are both on the home network."},  // src/ui/ui_settings.cpp:194
{"Panel öffnet ein eigenes WLAN für den Hub. Kein Heimnetz nötig.", "The panel opens its own Wi-Fi for the hub. No home network needed."},  // src/ui/ui_settings.cpp:195
{"Eigenes WLAN für den Hub plus Heimnetz mit Internet-Weiterleitung.", "Own Wi-Fi for the hub plus home network with internet forwarding."},  // src/ui/ui_settings.cpp:196
{"Kein WLAN: mehr Speicher, Bluetooth läuft ungestört. Kein MQTT, kein Editor.", ""},  // src/ui/ui_settings.cpp:197
{"Das Panel wechselt in den %s-Modus und startet dafür neu.", "The panel switches to %s mode and restarts."},  // src/ui/ui_settings.cpp:205
{"Betriebsart wechseln?", "Change operating mode?"},  // src/ui/ui_settings.cpp:206
{"Wechseln und neu starten", "Change and restart"},  // src/ui/ui_settings.cpp:206
{"Name des Panel-WLANs", "Panel Wi-Fi name"},  // src/ui/ui_settings.cpp:218
{"Unter diesem Namen findet der Hub das Panel. Änderung gilt nach einem Neustart.", "The hub finds the panel under this name. Takes effect after a restart."},  // src/ui/ui_settings.cpp:219
{"Passwort des Panel-WLANs", "Panel Wi-Fi password"},  // src/ui/ui_settings.cpp:223
{"8 bis 63 Zeichen. Änderung gilt nach einem Neustart – der Hub muss dann neu verbunden werden.", "8 to 63 characters. Takes effect after a restart – the hub then has to reconnect."},  // src/ui/ui_settings.cpp:224
{"Funkkanal (1–13)", "Radio channel (1–13)"},  // src/ui/ui_settings.cpp:228
{"Möglichst weit weg vom Zigbee-Kanal: bei Zigbee 11 eignet sich WLAN 13, bei Zigbee 25 WLAN 1.", "As far as possible from the Zigbee channel: with Zigbee 11 use Wi-Fi 13, with Zigbee 25 use Wi-Fi 1."},  // src/ui/ui_settings.cpp:229
{"Das Passwort braucht mindestens 8 Zeichen.", "The password needs at least 8 characters."},  // src/ui/ui_settings.cpp:243
{"Bitte einen Kanal zwischen 1 und 13 wählen.", "Please choose a channel between 1 and 13."},  // src/ui/ui_settings.cpp:250
{"Zugangspasswort zurücksetzen?", "Reset the access password?"},  // src/ui/ui_settings.cpp:271
{"Das Passwort für Editor und Weboberfläche ist danach wieder „panelsat“. Beim nächsten Öffnen im Browser muss ein neues festgelegt werden. Angemeldete Browser werden abgemeldet.", "The password for editor and web interface is then “panelsat” again. A new one must be set the next time it is opened in the browser. Logged-in browsers are logged out."},  // src/ui/ui_settings.cpp:272
{"Zurückgesetzt – im Browser ein neues Passwort festlegen.", "Reset – set a new password in the browser."},  // src/ui/ui_settings.cpp:276
{"Aus (WLAN ausgeschaltet)", "Off (Wi-Fi switched off)"},  // src/ui/ui_settings.cpp:286
{"Aus – zum Bearbeiten freigeben", "Off – enable to edit"},  // src/ui/ui_settings.cpp:287
{"Läuft", "Running"},  // src/ui/ui_settings.cpp:289
{"Läuft, aus in %lu min ohne Zugriff", "Running, off in %lu min without access"},  // src/ui/ui_settings.cpp:291
{"Webinterface (Editor)", "Web interface (editor)"},  // src/ui/ui_settings.cpp:298
{"Webinterface", "Web interface"},  // src/ui/ui_settings.cpp:299
{"Immer an", "Always on"},  // src/ui/ui_settings.cpp:299
{"Nur bei Bedarf", "On demand only"},  // src/ui/ui_settings.cpp:299
{"Zugangspasswort", "Access password"},  // src/ui/ui_settings.cpp:303
{"festgelegt – antippen zum Zurücksetzen", "set – tap to reset"},  // src/ui/ui_settings.cpp:303
{"noch nicht festgelegt (beim ersten Öffnen im Browser)", "not set yet (when first opened in the browser)"},  // src/ui/ui_settings.cpp:303
{"Webinterface beenden", "Stop web interface"},  // src/ui/ui_settings.cpp:307
{"Webinterface freigeben", "Enable web interface"},  // src/ui/ui_settings.cpp:307
{"„Nur bei Bedarf“ spart internen Speicher: Der Editor ist erst nach „freigeben“ erreichbar und schaltet sich nach 15 Minuten ohne Zugriff wieder ab.", "“On demand only” saves internal memory: the editor is only reachable after “enable” and switches off again after 15 minutes without access."},  // src/ui/ui_settings.cpp:311
{"Tailscale (Beta)", "Tailscale (beta)"},  // src/ui/ui_settings.cpp:318
{"Adresse im Tailnet", "Address in the tailnet"},  // src/ui/ui_settings.cpp:320
{"Neue Betriebsart ist gespeichert und gilt nach dem Neustart.", "New operating mode is saved and takes effect after the restart."},  // src/ui/ui_settings.cpp:357
{"Panel-WLAN", "Panel Wi-Fi"},  // src/ui/ui_settings.cpp:361
{" (folgt dem Heimnetz)", " (follows the home network)"},  // src/ui/ui_settings.cpp:365
{"Name", "Name"},  // src/ui/ui_settings.cpp:366
{"Passwort", "Password"},  // src/ui/ui_settings.cpp:367
{"Kanal", "Channel"},  // src/ui/ui_settings.cpp:368
{"Am SMHUB Nano unter Einstellungen > WLAN dieses Netz wählen (2,4 GHz). Der Editor ist dann unter http://192.168.4.1/ erreichbar, wenn dein Handy ebenfalls verbunden ist.", "On the SMHUB Nano, choose this network under Settings > Wi-Fi (2.4 GHz). The editor is then reachable at http://192.168.4.1/ if your phone is connected too."},  // src/ui/ui_settings.cpp:370
{"Heimnetz", "Home network"},  // src/ui/ui_settings.cpp:377
{"Netzwerke suchen", "Search networks"},  // src/ui/ui_settings.cpp:387
{"Verborgenes Netz", "Hidden network"},  // src/ui/ui_settings.cpp:388
{"nicht gesetzt", "not set"},  // src/ui/ui_settings.cpp:403
{"IP-Adresse oder Hostname des Brokers, z. B. 192.168.1.10 oder homeassistant.local", "IP address or host name of the broker, e.g. 192.168.1.10 or homeassistant.local"},  // src/ui/ui_settings.cpp:417
{"Standard ist 1883.", "Default is 1883."},  // src/ui/ui_settings.cpp:421
{"Leer lassen, wenn der Broker ohne Anmeldung arbeitet.", "Leave empty if the broker works without login."},  // src/ui/ui_settings.cpp:427
{"Unter diesem Topic meldet das Display seine Geräte an Home Assistant. Vorgabe: open-simple-ha.", "The display announces its devices to Home Assistant under this topic. Default: open-simple-ha."},  // src/ui/ui_settings.cpp:436
{"Gespeichert – verbinde mit dem Broker …", "Saved – connecting to the broker …"},  // src/ui/ui_settings.cpp:465
{"MQTT-Broker", "MQTT broker"},  // src/ui/ui_settings.cpp:486
{"Der Broker von Home Assistant (Add-on „Mosquitto broker“). Darüber meldet das Display seine Zigbee-Geräte, die Display-Helligkeit und den Ton an Home Assistant. Kacheln aus Home Assistant brauchen kein MQTT.", "The broker of Home Assistant (add-on “Mosquitto broker”). Through it the display reports its Zigbee devices, the display brightness and the sound to Home Assistant. Tiles from Home Assistant do not need MQTT."},  // src/ui/ui_settings.cpp:486
{"MQTT verwenden", "Use MQTT"},  // src/ui/ui_settings.cpp:494
{"MQTT ist aus: Home Assistant sieht die Zigbee-Geräte des Displays nicht. Kacheln aus Home Assistant laufen weiter.", "MQTT is off: Home Assistant does not see the Zigbee devices of the display. Tiles from Home Assistant keep working."},  // src/ui/ui_settings.cpp:505
{"Broker im Panel-WLAN automatisch finden", "Find broker in the panel Wi-Fi automatically"},  // src/ui/ui_settings.cpp:516
{"Speichern und verbinden", "Save and connect"},  // src/ui/ui_settings.cpp:532
{"Display aus", "Display off"},  // src/ui/ui_settings.cpp:558
{"Gerätename im Netzwerk", "Device name on the network"},  // src/ui/ui_settings.cpp:585
{"Erreichbar als <name>.local. Erlaubt sind a–z, 0–9 und Bindestrich. Gilt nach einem Neustart.", "Reachable as <name>.local. Allowed are a–z, 0–9 and hyphen. Takes effect after a restart."},  // src/ui/ui_settings.cpp:586
{"Wird nach dem nächsten Neustart übernommen.", "Applied after the next restart."},  // src/ui/ui_settings.cpp:600
{"Das Dashboard bleibt gedimmt sichtbar. Ein LCD kann bei dauerhaft gleichem Bild einen Abdruck behalten.", "The dashboard stays visible, dimmed. An LCD can keep an imprint if the image never changes."},  // src/ui/ui_settings.cpp:629
{"Bild schwarz, Beleuchtung aus. Schont das Display am meisten.", "Black picture, backlight off. Easiest on the display."},  // src/ui/ui_settings.cpp:630
{"Uhrzeit und Datum, gedimmt. Die Uhr springt jede Minute an eine neue Stelle.", "Time and date, dimmed. The clock jumps to a new place every minute."},  // src/ui/ui_settings.cpp:631
{"Ein Abzeichen mit Uhrzeit hüpft über den Bildschirm und wechselt an jedem Rand die Farbe. Ein eigenes Logo lädst du im Browser-Editor hoch.", "A badge with the time bounces across the screen and changes colour at every edge. Upload your own logo in the browser editor."},  // src/ui/ui_settings.cpp:632
{"Zwei Schläger spielen von selbst Ball gegeneinander, oben steht der Punktestand.", "Two paddles play ball against each other by themselves, the score is shown at the top."},  // src/ui/ui_settings.cpp:634
{"nicht gestellt", "not set"},  // src/ui/ui_settings.cpp:675
{"Diesen Tag gibt es in dem Monat nicht.", "This day does not exist in that month."},  // src/ui/ui_settings.cpp:722
{"Uhrzeit gestellt.", "Time set."},  // src/ui/ui_settings.cpp:727
{"Datum und Uhrzeit", "Date and time"},  // src/ui/ui_settings.cpp:755
{"Jan.", "Jan"},  // src/ui/ui_settings.cpp:773
{"Feb.", "Feb"},  // src/ui/ui_settings.cpp:773
{"Aug.", "Aug"},  // src/ui/ui_settings.cpp:773
{"Sep.", "Sep"},  // src/ui/ui_settings.cpp:773
{"Okt.", "Oct"},  // src/ui/ui_settings.cpp:773
{"Nov.", "Nov"},  // src/ui/ui_settings.cpp:773
{"Dez.", "Dec"},  // src/ui/ui_settings.cpp:773
{"Anzeige", "Display"},  // src/ui/ui_settings.cpp:801
{"Ruhezustand", "Screen saver"},  // src/ui/ui_settings.cpp:807
{"Starten nach", "Start after"},  // src/ui/ui_settings.cpp:811
{"Nie", "Never"},  // src/ui/ui_settings.cpp:811
{"30 Sekunden", "30 seconds"},  // src/ui/ui_settings.cpp:811
{"1 Minute", "1 minute"},  // src/ui/ui_settings.cpp:811
{"2 Minuten", "2 minutes"},  // src/ui/ui_settings.cpp:811
{"5 Minuten", "5 minutes"},  // src/ui/ui_settings.cpp:811
{"10 Minuten", "10 minutes"},  // src/ui/ui_settings.cpp:811
{"30 Minuten", "30 minutes"},  // src/ui/ui_settings.cpp:811
{"Abdunkeln", "Dim"},  // src/ui/ui_settings.cpp:815
{"Schwarz", "Black"},  // src/ui/ui_settings.cpp:815
{"Dunkle Uhr", "Dark clock"},  // src/ui/ui_settings.cpp:815
{"Hüpfendes Logo", "Bouncing logo"},  // src/ui/ui_settings.cpp:815
{"Ball-Duell", "Ball duel"},  // src/ui/ui_settings.cpp:815
{"Helligkeit im Ruhezustand", "Brightness in screen saver"},  // src/ui/ui_settings.cpp:821
{"Helligkeit von Uhr und Logo", "Brightness of clock and logo"},  // src/ui/ui_settings.cpp:821
{"Eigenes Logo beim Abprallen umfärben", "Recolour own logo when bouncing"},  // src/ui/ui_settings.cpp:829
{"Vorschau", "Preview"},  // src/ui/ui_settings.cpp:839
{"Uhrzeit", "Time"},  // src/ui/ui_settings.cpp:841
{"Mit Internet stellt sich die Uhr selbst. Ohne Internet hier von Hand stellen – der Uhrenchip der Platine behält die Zeit auch ohne Strom.", "With internet the clock sets itself. Without internet set it here by hand – the board's RTC chip keeps the time even without power."},  // src/ui/ui_settings.cpp:846
{"Mit Internet stellt sich die Uhr selbst, ebenso beim Öffnen des Editors im Browser. Ohne beides hier von Hand stellen. Ohne Uhrenchip geht die Zeit nach einem Stromausfall verloren.", "With internet the clock sets itself, also when the editor is opened in the browser. Without either, set it here by hand. Without an RTC chip the time is lost after a power failure."},  // src/ui/ui_settings.cpp:848
{"Kopfleiste", "Top bar"},  // src/ui/ui_settings.cpp:854
{"Nur das Einstellungs-Symbol zeigen", "Show only the settings icon"},  // src/ui/ui_settings.cpp:855
{"Ohne Seitenreiter, Uhr und Statussymbole – Kacheln und Hintergrundbild reichen dann bis ganz nach oben. Zwischen den Seiten wechselst du durch Wischen; unten zeigen Punkte, auf welcher Seite du bist.", "Without page tabs, clock and status icons – tiles and background image then reach the very top. Swipe to change pages; dots at the bottom show which page you are on."},  // src/ui/ui_settings.cpp:856
{"Netzwerkname", "Network name"},  // src/ui/ui_settings.cpp:859
{"Gerät umbenennen", "Rename device"},  // src/ui/ui_settings.cpp:870
{"Name in Home Assistant: ", "Name in Home Assistant: "},  // src/ui/ui_settings.cpp:871
{". Der Name gilt nur für dieses Panel.", ". The name applies only to this panel."},  // src/ui/ui_settings.cpp:871
{"Zigbee-Gerät ", "Zigbee device "},  // src/ui/ui_settings.cpp:876
{"Name gespeichert.", "Name saved."},  // src/ui/ui_settings.cpp:888
{"nicht gestartet", "not started"},  // src/ui/ui_settings.cpp:902
{"nicht gefunden – Modul gesteckt und aufgespielt?", "not found – module plugged in and flashed?"},  // src/ui/ui_settings.cpp:903
{"verbunden", "connected"},  // src/ui/ui_settings.cpp:904
{" · Firmware ", " · firmware "},  // src/ui/ui_settings.cpp:904
{"wird gebildet …", "forming …"},  // src/ui/ui_settings.cpp:908
{"PAN 0x%04X · %s %d", ""},  // src/ui/ui_settings.cpp:910
{"geschlossen", "closed"},  // src/ui/ui_settings.cpp:914
{"offen, noch %d s", "open, %d s left"},  // src/ui/ui_settings.cpp:916
{"Noch keine Meldungen.", "No messages yet."},  // src/ui/ui_settings.cpp:924
{"wird abgefragt …", "being interviewed …"},  // src/ui/ui_settings.cpp:927
{"noch keine Werte", "no values yet"},  // src/ui/ui_settings.cpp:928
{"Ausgeschaltet – wirkt nach dem nächsten Neustart des Panels.", "Switched off – takes effect after the next restart of the panel."},  // src/ui/ui_settings.cpp:937
{"Anlernen beendet.", "Pairing finished."},  // src/ui/ui_settings.cpp:943
{"Anlernen 3 Minuten offen – jetzt das Gerät in den Kopplungsmodus bringen.", "Pairing open for 3 minutes – now put the device into pairing mode."},  // src/ui/ui_settings.cpp:946
{"' && json.back() == '", ""},  // src/ui/ui_settings.cpp:968
{"Änderungen verwerfen?", "Discard changes?"},  // src/ui/ui_settings.cpp:999
{"Die geänderten Einstellungen wurden noch nicht gespeichert.", "The changed settings have not been saved yet."},  // src/ui/ui_settings.cpp:999
{"Verwerfen", "Discard"},  // src/ui/ui_settings.cpp:999
{"Zigbee-Modul nicht verbunden.", "Zigbee module not connected."},  // src/ui/ui_settings.cpp:1015
{"Gesendet – das Gerät übernimmt die Einstellungen.", "Sent – the device applies the settings."},  // src/ui/ui_settings.cpp:1019
{"Name des Geräts", "Name of the device"},  // src/ui/ui_settings.cpp:1033
{"z. B. „Bewegung Flur“ oder „Taster Bett“. Leer lassen = Modellname.", "e.g. “Motion hallway” or “Button bed”. Leave empty = model name."},  // src/ui/ui_settings.cpp:1034
{"Das Gerät ", "The device "},  // src/ui/ui_settings.cpp:1045
{" wird abgemeldet und vergessen. Zum erneuten Verwenden neu anlernen.", " is removed and forgotten. Pair it again to use it again."},  // src/ui/ui_settings.cpp:1045
{"Gerät entfernen?", "Remove device?"},  // src/ui/ui_settings.cpp:1046
{"Entfernen", "Remove"},  // src/ui/ui_settings.cpp:1046
{"Gerät entfernt.", "Device removed."},  // src/ui/ui_settings.cpp:1049
{"Wert von %g bis %g%s%s", "Value from %g to %g%s%s"},  // src/ui/ui_settings.cpp:1067
{"Wert außerhalb des erlaubten Bereichs.", "Value outside the allowed range."},  // src/ui/ui_settings.cpp:1078
{"Zurück zur Liste", "Back to the list"},  // src/ui/ui_settings.cpp:1116
{"Umbenennen", "Rename"},  // src/ui/ui_settings.cpp:1121
{"Aktuelle Werte", "Current values"},  // src/ui/ui_settings.cpp:1123
{"Noch keine Werte – das Gerät meldet sich bei der nächsten Änderung.", "No values yet – the device reports on the next change."},  // src/ui/ui_settings.cpp:1126
{"Einstellungen", "Settings"},  // src/ui/ui_settings.cpp:1132
{"Werden vom Funkmodul geladen …", "Loading from the radio module …"},  // src/ui/ui_settings.cpp:1135
{"Dieses Gerät hat keine Einstellungen.", "This device has no settings."},  // src/ui/ui_settings.cpp:1137
{"Mit * markiert: geändert, noch nicht gespeichert.", "Marked with *: changed, not saved yet."},  // src/ui/ui_settings.cpp:1159
{"Speichern", "Save"},  // src/ui/ui_settings.cpp:1164
{"Gerät entfernen", "Remove device"},  // src/ui/ui_settings.cpp:1166
{"Zigbee-Netz neu bilden?", "Re-form the Zigbee network?"},  // src/ui/ui_settings.cpp:1169
{"Alle Geräte verlieren die Verbindung und müssen neu angelernt werden. Nur bei Störungen nötig.", "All devices lose the connection and must be paired again. Only needed in case of trouble."},  // src/ui/ui_settings.cpp:1170
{"Neu bilden", "Re-form"},  // src/ui/ui_settings.cpp:1170
{"Netz wird neu gebildet …", "Network is being re-formed …"},  // src/ui/ui_settings.cpp:1173
{"Zigbee-Kanal wechseln?", "Change Zigbee channel?"},  // src/ui/ui_settings.cpp:1191
{"Das Modul fordert alle Geräte auf, mit umzuziehen. Geräte am Netz folgen meist sofort, Batteriegeräte erst beim nächsten Aufwachen – manche müssen neu angelernt werden.", "The module asks all devices to move along. Mains-powered devices usually follow at once, battery devices only when they next wake up – some have to be paired again."},  // src/ui/ui_settings.cpp:1192
{"Wechseln", "Change"},  // src/ui/ui_settings.cpp:1194
{"Kanalwechsel angefordert – dauert etwa 15 Sekunden.", "Channel change requested – takes about 15 seconds."},  // src/ui/ui_settings.cpp:1196
{"Kanalmessung läuft – Ergebnis gleich unter „Meldungen des Moduls“.", "Measuring channels – result shortly under “Module messages”."},  // src/ui/ui_settings.cpp:1210
{"Empfang wird abgefragt – Ergebnis unter „Meldungen des Moduls“.", "Checking reception – result under “Module messages”."},  // src/ui/ui_settings.cpp:1214
{"Geräte werden neu eingerichtet.", "Devices are being set up again."},  // src/ui/ui_settings.cpp:1218
{"Zigbee-Modul neu starten?", "Restart the Zigbee module?"},  // src/ui/ui_settings.cpp:1221
{"Netz und Geräte bleiben erhalten. Das Modul ist nach etwa 10 Sekunden wieder da.", "Network and devices are kept. The module is back after about 10 seconds."},  // src/ui/ui_settings.cpp:1221
{"Neu starten", "Restart"},  // src/ui/ui_settings.cpp:1222
{"Modul startet neu …", "Module is restarting …"},  // src/ui/ui_settings.cpp:1224
{"Funk", "Radio"},  // src/ui/ui_settings.cpp:1230
{"Die Firmware des Zigbee-Moduls ist zu alt für diese Einstellungen – bitte das Modul aktualisieren.", "The firmware of the Zigbee module is too old for these settings – please update the module."},  // src/ui/ui_settings.cpp:1232
{"Zigbee und WLAN teilen sich das 2,4-GHz-Band. Neben WLAN-Kanal 1, 6 und 11 sind die Zigbee-Kanäle 15, 20 und 25 am ruhigsten. „Kanäle messen“ zeigt, wo es still ist.", "Zigbee and Wi-Fi share the 2.4 GHz band. Next to Wi-Fi channels 1, 6 and 11 the Zigbee channels 15, 20 and 25 are the quietest. “Measure channels” shows where it is quiet."},  // src/ui/ui_settings.cpp:1237
{"Sendeleistung", "Transmit power"},  // src/ui/ui_settings.cpp:1242
{"20 dBm (voll)", "20 dBm (full)"},  // src/ui/ui_settings.cpp:1242
{"15 dBm", ""},  // src/ui/ui_settings.cpp:1242
{"10 dBm", ""},  // src/ui/ui_settings.cpp:1242
{"5 dBm", ""},  // src/ui/ui_settings.cpp:1242
{"0 dBm", ""},  // src/ui/ui_settings.cpp:1242
{"-10 dBm", ""},  // src/ui/ui_settings.cpp:1242
{"-24 dBm (kleinste)", "-24 dBm (lowest)"},  // src/ui/ui_settings.cpp:1242
{"Messwerte abfragen", "Poll measurements"},  // src/ui/ui_settings.cpp:1246
{"alle 30 s", "every 30 s"},  // src/ui/ui_settings.cpp:1246
{"jede Minute", "every minute"},  // src/ui/ui_settings.cpp:1246
{"alle 2 min", "every 2 min"},  // src/ui/ui_settings.cpp:1246
{"alle 5 min", "every 5 min"},  // src/ui/ui_settings.cpp:1246
{"alle 10 min", "every 10 min"},  // src/ui/ui_settings.cpp:1246
{"Fragt Leistung, Spannung und Zähler ab, wenn ein Gerät sie nicht von selbst meldet. Bei schwachem Empfang seltener oder aus – jede Abfrage belegt den Funk.", "Polls power, voltage and energy when a device does not report them by itself. With weak reception use a longer interval or off – every poll occupies the radio."},  // src/ui/ui_settings.cpp:1247
{"Sendefehler / Netzfehler / nicht erreichbar", "Send errors / network errors / unreachable"},  // src/ui/ui_settings.cpp:1250
{"Kanäle messen", "Measure channels"},  // src/ui/ui_settings.cpp:1252
{"Empfang prüfen", "Check reception"},  // src/ui/ui_settings.cpp:1253
{"Geräte neu einrichten", "Set up devices again"},  // src/ui/ui_settings.cpp:1255
{"Modul neu starten", "Restart module"},  // src/ui/ui_settings.cpp:1256
{"Zigbee", ""},  // src/ui/ui_settings.cpp:1270
{"Zigbee-Geräte (Lampen, Steckdosen, Sensoren) direkt am Display – über das Funkmodul ESP32-H2 im Steckplatz auf der Rückseite. Home Assistant sieht sie über MQTT.", "Zigbee devices (lamps, plugs, sensors) directly on the display – via the ESP32-H2 radio module in the slot on the back. Home Assistant sees them through MQTT."},  // src/ui/ui_settings.cpp:1270
{"Zigbee-Modul", "Zigbee module"},  // src/ui/ui_settings.cpp:1279
{"Funkmodul im Steckplatz verwenden", "Use the radio module in the slot"},  // src/ui/ui_settings.cpp:1280
{"Funkmodul", "Radio module"},  // src/ui/ui_settings.cpp:1290
{"Modul", "Module"},  // src/ui/ui_settings.cpp:1292
{"Zigbee-Netz", "Zigbee network"},  // src/ui/ui_settings.cpp:1293
{"Anlernen", "Pairing"},  // src/ui/ui_settings.cpp:1294
{"Anlernen beenden", "Stop pairing"},  // src/ui/ui_settings.cpp:1297
{"Gerät anlernen", "Pair device"},  // src/ui/ui_settings.cpp:1297
{"„Gerät anlernen“ öffnet das Netz für 3 Minuten. Dann das Gerät in den Kopplungsmodus bringen (meist Taste lange drücken oder Lampe mehrmals aus- und einschalten). Das Modul fragt neue Geräte selbst ab und richtet die Meldungen ein.", "“Pair device” opens the network for 3 minutes. Then put the device into pairing mode (usually hold a button or switch the light off and on several times). The module interviews new devices by itself and sets up the reports."},  // src/ui/ui_settings.cpp:1300
{"Noch keine Geräte angelernt.", "No devices paired yet."},  // src/ui/ui_settings.cpp:1312
{"Ohne Funkmodul keine Geräte.", "No devices without the radio module."},  // src/ui/ui_settings.cpp:1312
{"Gerät antippen: Werte, Einstellungen, Name, Entfernen.", "Tap a device: values, settings, name, remove."},  // src/ui/ui_settings.cpp:1323
{"Meldungen des Moduls", "Messages of the module"},  // src/ui/ui_settings.cpp:1328
{"Netz neu bilden", "Re-form network"},  // src/ui/ui_settings.cpp:1334
{"Firmware", "Firmware"},  // src/ui/ui_settings.cpp:1375
{"IP-Adresse", "IP address"},  // src/ui/ui_settings.cpp:1375
{"WLAN-Signal", "Wi-Fi signal"},  // src/ui/ui_settings.cpp:1375
{"Geräteliste", "Device list"},  // src/ui/ui_settings.cpp:1375
{"Touch", "Touch"},  // src/ui/ui_settings.cpp:1376
{"Akku", "Battery"},  // src/ui/ui_settings.cpp:1376
{"Freier Speicher", "Free memory"},  // src/ui/ui_settings.cpp:1376
{"Laufzeit", "Uptime"},  // src/ui/ui_settings.cpp:1376
{"Aus – zum Einschalten antippen. Ab Werk aus.", "Off – tap to switch on. Off by default."},  // src/ui/ui_settings.cpp:1383
{"Schreibt auf die SD-Karte: ", "Writing to the SD card: "},  // src/ui/ui_settings.cpp:1384
{"An – SD-Karte wird eingebunden …", "On – mounting the SD card …"},  // src/ui/ui_settings.cpp:1385
{"An – keine SD-Karte, nur die letzten 64 KB im Arbeitsspeicher (im Editor unter Info ansehen).", "On – no SD card, only the last 64 KB in memory (view in the editor under Info)."},  // src/ui/ui_settings.cpp:1386
{"Debug-Log läuft – alle Meldungen werden mitgeschrieben.", "Debug log running – all messages are recorded."},  // src/ui/ui_settings.cpp:1392
{"Debug-Log ist aus.", "Debug log is off."},  // src/ui/ui_settings.cpp:1392
{"aus (einschalten im Editor unter Netzwerk)", "off (switch on in the editor under Network)"},  // src/ui/ui_settings.cpp:1401
{"nicht bereit", "not ready"},  // src/ui/ui_settings.cpp:1410
{" – passend wäre ", " – matching would be "},  // src/ui/ui_settings.cpp:1411
{" (passend)", " (matching)"},  // src/ui/ui_settings.cpp:1411
{" – Update läuft …", " – update running …"},  // src/ui/ui_settings.cpp:1412
{"oder http://%s.local/", "or http://%s.local/"},  // src/ui/ui_settings.cpp:1422
{"nicht verbunden", "not connected"},  // src/ui/ui_settings.cpp:1426
{" (Bridge offline)", " (Bridge offline)"},  // src/ui/ui_settings.cpp:1430
{"Zustände werden neu abgefragt.", "States are being requested again."},  // src/ui/ui_settings.cpp:1451
{"Panel neu starten?", "Restart panel?"},  // src/ui/ui_settings.cpp:1455
{"Das dauert etwa zehn Sekunden.", "This takes about ten seconds."},  // src/ui/ui_settings.cpp:1455
{"Funkmodul-Update läuft – bitte warten, das Panel startet danach neu.", "Radio module update running – please wait, the panel restarts afterwards."},  // src/ui/ui_settings.cpp:1466
{"Funkmodul aktualisieren?", "Update the radio module?"},  // src/ui/ui_settings.cpp:1469
{"Lädt die passende Firmware aus dem Internet und schreibt sie in den Funkchip (etwa eine Minute). Danach startet das Panel neu.", "Downloads the matching firmware from the internet and writes it to the radio chip (about one minute). The panel restarts afterwards."},  // src/ui/ui_settings.cpp:1470
{"Aktualisieren", "Update"},  // src/ui/ui_settings.cpp:1471
{"Funkmodul aus SD-Datei aktualisieren?", "Update the radio module from the SD file?"},  // src/ui/ui_settings.cpp:1474
{"Schreibt die Datei c6.bin von der SD-Karte in den Funkchip. Danach startet das Panel neu.", "Writes the file c6.bin from the SD card to the radio chip. The panel restarts afterwards."},  // src/ui/ui_settings.cpp:1474
{"Info", "Info"},  // src/ui/ui_settings.cpp:1480
{"Layout-Editor im Browser", "Layout editor in the browser"},  // src/ui/ui_settings.cpp:1487
{"Zustände neu abfragen", "Request states again"},  // src/ui/ui_settings.cpp:1496
{"Funkmodul (ESP32-C6)", "Radio module (ESP32-C6)"},  // src/ui/ui_settings.cpp:1499
{"Firmware im Funkchip", "Firmware in the radio chip"},  // src/ui/ui_settings.cpp:1502
{"Funkmodul aktualisieren", "Update radio module"},  // src/ui/ui_settings.cpp:1506
{"Aus SD-Datei c6.bin", "From SD file c6.bin"},  // src/ui/ui_settings.cpp:1507
{"Der Funkchip für WLAN und Bluetooth hat eine eigene Firmware. Passt sie nicht zur Panel-Firmware, lädt das Panel die richtige aus dem Internet und schreibt sie selbst – nur auf Knopfdruck, danach Neustart.", "The radio chip for Wi-Fi and Bluetooth has its own firmware. If it does not match the panel firmware, the panel downloads the right one from the internet and writes it itself – only at the push of a button, followed by a restart."},  // src/ui/ui_settings.cpp:1509
{"Fehlersuche (Debug-Log)", "Troubleshooting (debug log)"},  // src/ui/ui_settings.cpp:1517
{"Debug-Log auf die SD-Karte schreiben", "Write debug log to the SD card"},  // src/ui/ui_settings.cpp:1522
{"Alle Meldungen mit Uhrzeit, alle 60 s Speicher, WLAN und Verbindungen. Dateien je bis 1 MB, die letzten 10. Ansehen und herunterladen im Editor unter Einstellungen → Info.", "All messages with time, every 60 s memory, Wi-Fi and connections. Files up to 1 MB each, the last 10. View and download in the editor under Settings → Info."},  // src/ui/ui_settings.cpp:1533
{"Projekt auf GitHub", "Project on GitHub"},  // src/ui/ui_settings.cpp:1542
{"Unterstütze das Projekt", "Support the project"},  // src/ui/ui_settings.cpp:1543
{"Gefällt dir das Panel? Über eine kleine Spende freue ich mich:", "Do you like the panel? I’m happy about a small donation:"},  // src/ui/ui_settings.cpp:1550
{"Sicherung läuft …", "Backup running …"},  // src/ui/ui_settings.cpp:1585
{"Sicherung liegt auf der SD-Karte.", "Backup is on the SD card."},  // src/ui/ui_settings.cpp:1588
{"Diese Sicherung ist unvollständig.", "This backup is incomplete."},  // src/ui/ui_settings.cpp:1598
{"Layout, Einstellungen und Hintergründe werden durch den Stand vom ", "Layout, settings and backgrounds will be replaced by the state of"},  // src/ui/ui_settings.cpp:1602
{" ersetzt. Danach startet das Panel neu.", ". The panel then restarts."},  // src/ui/ui_settings.cpp:1603
{"Sicherung einspielen?", "Restore backup?"},  // src/ui/ui_settings.cpp:1604
{"Einspielen", "Restore"},  // src/ui/ui_settings.cpp:1604
{"Sicherung wird eingespielt …", "Restoring backup …"},  // src/ui/ui_settings.cpp:1605
{"Die Sicherung vom ", "The backup of"},  // src/ui/ui_settings.cpp:1622
{" wird von der SD-Karte entfernt.", " will be removed from the SD card."},  // src/ui/ui_settings.cpp:1622
{"Sicherung löschen?", "Delete backup?"},  // src/ui/ui_settings.cpp:1623
{"Löschen", "Delete"},  // src/ui/ui_settings.cpp:1623
{"Sicherung", "Backup"},  // src/ui/ui_settings.cpp:1631
{"Sichert Layout, Namen, Einstellungen, Logo und Hintergründe auf die microSD-Karte. Achtung: WLAN- und MQTT-Passwörter stehen dort lesbar.", "Saves layout, names, settings, logo and backgrounds to the microSD card. Note: Wi-Fi and MQTT passwords are stored there in readable form."},  // src/ui/ui_settings.cpp:1632
{"SD-Karte", "SD card"},  // src/ui/ui_settings.cpp:1636
{"Karte (FAT32 oder exFAT) einstecken und das Panel neu starten.", "Insert a card (FAT32 or exFAT) and restart the panel."},  // src/ui/ui_settings.cpp:1637
{" frei von ", " free of"},  // src/ui/ui_settings.cpp:1643
{"Jetzt sichern", "Back up now"},  // src/ui/ui_settings.cpp:1646
{"Tippen zum Einspielen", "Tap to restore"},  // src/ui/ui_settings.cpp:1648
{"Noch keine Sicherung auf der Karte.", "No backup on the card yet."},  // src/ui/ui_settings.cpp:1652
{"%d Hintergrund", "%d background"},  // src/ui/ui_settings.cpp:1658
{"%d Hintergründe", "%d backgrounds"},  // src/ui/ui_settings.cpp:1658
{"unvollständig", "incomplete"},  // src/ui/ui_settings.cpp:1659
{" · Home Assistant ", ""},  // src/ui/ui_settings.cpp:1702
{"Adresse von Home Assistant", "Home Assistant address"},  // src/ui/ui_settings.cpp:1715
{"z. B. http://192.168.1.10:8123 oder homeassistant.local", "e.g. http://192.168.1.10:8123 or homeassistant.local"},  // src/ui/ui_settings.cpp:1716
{"Zugangs-Token", "Access token"},  // src/ui/ui_settings.cpp:1732
{"Langlebiges Zugangs-Token aus Home Assistant (dein Name unten links → Sicherheit). Das Token ist sehr lang – bequemer fügst du es im Editor im Browser ein. Leer lassen = unverändert.", "Long-lived access token from Home Assistant (your name at the bottom left → Security). The token is very long – it is easier to paste it in the editor in the browser. Leave empty = unchanged."},  // src/ui/ui_settings.cpp:1733
{"Token löschen?", "Delete token?"},  // src/ui/ui_settings.cpp:1750
{"Das Display trennt die Verbindung zu Home Assistant.", "The display disconnects from Home Assistant."},  // src/ui/ui_settings.cpp:1750
{"hört zu", "listening"},  // src/ui/ui_settings.cpp:1760
{"denkt nach", "thinking"},  // src/ui/ui_settings.cpp:1760
{" · %s %d\xE2\x80\xAF%%", ""},  // src/ui/ui_settings.cpp:1767
{"Pegel", "level"},  // src/ui/ui_settings.cpp:1767
{"Standard", "default"},  // src/ui/ui_settings.cpp:1812
{"Sprachassistent (Beta)", "Voice assistant (beta)"},  // src/ui/ui_settings.cpp:1826
{"Sprachassistent von Home Assistant verwenden", "Use the Home Assistant voice assistant"},  // src/ui/ui_settings.cpp:1827
{"Das Display hört über sein Mikrofon zu und schickt deine Frage an den Assistenten von Home Assistant. Dort müssen Spracherkennung und – für die gesprochene Antwort – Sprachausgabe eingerichtet sein.", "The display listens through its microphone and sends your question to the Home Assistant assistant. Speech-to-text and – for the spoken reply – text-to-speech must be set up there."},  // src/ui/ui_settings.cpp:1828
{"Weg zu Home Assistant", "Route to Home Assistant"},  // src/ui/ui_settings.cpp:1831
{"Über das Zugangs-Token", "Via the access token"},  // src/ui/ui_settings.cpp:1831
{"Als ESPHome-Sprach-Satellit", "As ESPHome voice satellite"},  // src/ui/ui_settings.cpp:1831
{"Aufweckwort", "Wake word"},  // src/ui/ui_settings.cpp:1832
{"Am Display", "On the display"},  // src/ui/ui_settings.cpp:1832
{"Aus Home Assistant", "From Home Assistant"},  // src/ui/ui_settings.cpp:1832
{"Wort am Display", "Word on the display"},  // src/ui/ui_settings.cpp:1836
{"Das Display sendet dafür laufend den Mikrofon-Ton an Home Assistant (braucht dort openWakeWord).", "For this the display continuously sends the microphone audio to Home Assistant (needs openWakeWord there)."},  // src/ui/ui_settings.cpp:1838
{"Mikrofon-Verstärkung", "Microphone gain"},  // src/ui/ui_settings.cpp:1840
{"Beim normalen Sprechen sollte der Pegel etwa 30–70 % zeigen. Bleibt er bei 100 %, ist die Verstärkung zu hoch.", "When speaking normally the level should show about 30–70 %. If it stays at 100 %, the gain is too high."},  // src/ui/ui_settings.cpp:1842
{"Aufweckwort – Strenge", "Wake word – strictness"},  // src/ui/ui_settings.cpp:1844
{"Springt der Assistent von selbst an (Fernseher, Gespräche), höher stellen. Reagiert er auf das Wort nicht mehr, niedriger.", "If the assistant starts by itself (TV, conversations), set it higher. If it no longer reacts to the word, lower."},  // src/ui/ui_settings.cpp:1846
{"Antwort vorlesen", "Read the reply aloud"},  // src/ui/ui_settings.cpp:1849
{"Stand", "Status"},  // src/ui/ui_settings.cpp:1851
{"Jetzt zuhören", "Listen now"},  // src/ui/ui_settings.cpp:1853
{"ESPHome-Schnittstelle (Beta)", "ESPHome interface (beta)"},  // src/ui/ui_settings.cpp:1869
{"Als ESPHome-Gerät in Home Assistant erscheinen", "Appear in Home Assistant as an ESPHome device"},  // src/ui/ui_settings.cpp:1870
{"Das Display taucht dann in Home Assistant unter Geräte & Dienste als ESPHome-Gerät auf (Port 6053, ohne Schlüssel) und bringt einen Media Player für Musik und Ansagen mit – und den Sprach-Satelliten, wenn der Sprachassistent oben auf „ESPHome“ steht.", "The display then shows up in Home Assistant under Devices & services as an ESPHome device (port 6053, no key) and brings a media player for music and announcements – and the voice satellite if the voice assistant above is set to “ESPHome”."},  // src/ui/ui_settings.cpp:1871
{"Das Display holt sich die Geräte direkt aus Home Assistant – ohne Integration. Du brauchst die Adresse von Home Assistant und ein langlebiges Zugangs-Token. Die Kacheln legst du im Editor im Browser an.", "The display gets the devices directly from Home Assistant – without an integration. You need the Home Assistant address and a long-lived access token. Tiles are created in the editor in the browser."},  // src/ui/ui_settings.cpp:1881
{"Mit Home Assistant verbinden", "Connect to Home Assistant"},  // src/ui/ui_settings.cpp:1885
{"Token löschen", "Delete token"},  // src/ui/ui_settings.cpp:1892
{"Ton", "Sound"},  // src/ui/ui_settings.cpp:1929
{"Das Display spielt Töne und Ansagen über den Lautsprecher-Anschluss. Home Assistant spielt sie über die Benachrichtigung „Ton“ dieses Displays ab (dafür muss MQTT eingerichtet sein) oder über den Media Player der ESPHome-Schnittstelle. Beta – noch nicht mit Lautsprecher getestet.", "The display plays tones and announcements through the speaker connector. Home Assistant plays them via the “Ton” notification of this display (MQTT must be set up) or via the media player of the ESPHome interface. Beta – not yet tested with a speaker."},  // src/ui/ui_settings.cpp:1929
{"Ton einschalten", "Enable sound"},  // src/ui/ui_settings.cpp:1933
{"Lautstärke Musik", "Music volume"},  // src/ui/ui_settings.cpp:1935
{"Lautstärke Hinweistöne", "Alert volume"},  // src/ui/ui_settings.cpp:1937
{"Hinweistöne", "Alert tones"},  // src/ui/ui_settings.cpp:1939
{"Gong", "Gong"},  // src/ui/ui_settings.cpp:1941
{"Piepton", "Beep"},  // src/ui/ui_settings.cpp:1942
{"Regel „%s“ ausgeführt", "Rule “%s” executed"},  // src/ui/ui_settings.cpp:1961
{"Regeln", "Rules"},  // src/ui/ui_settings.cpp:1967
{"Automatisch schalten, direkt am Display: wenn etwas passiert (Taster, Bewegungsmelder, Kachel, Uhrzeit), und falls eine Bedingung stimmt, dann Aktionen ausführen. Läuft auch, wenn Home Assistant nicht erreichbar ist. Angelegt und bearbeitet werden Regeln im Editor im Browser (Knopf „Regeln“).", "Switch automatically, right on the display: when something happens (button, motion sensor, tile, time of day), and if a condition holds, carry out actions. Also works when Home Assistant is unreachable. Rules are created and edited in the editor in the browser (“Rules” button)."},  // src/ui/ui_settings.cpp:1967
{"Noch keine Regel angelegt.", "No rule created yet."},  // src/ui/ui_settings.cpp:1971
{"Pfeil: Regel sofort ausführen (ohne Auslöser und Bedingung). Schalter: Regel an/aus.", "Arrow: run the rule now (without trigger and condition). Switch: rule on/off."},  // src/ui/ui_settings.cpp:1998
{"IP-Adresse ", "IP address"},  // src/ui/ui_settings.cpp:2167
{"Panel-WLAN 192.168.4.1", "Panel Wi-Fi 192.168.4.1"},  // src/ui/ui_settings.cpp:2168
{"Antippen zum Abbrechen", "Tap to cancel"},  // src/ui/ui_voice.cpp:61
{"Ich höre …", "Listening …"},  // src/ui/ui_voice.cpp:86
{"Einen Moment …", "One moment …"},  // src/ui/ui_voice.cpp:86
{"Das hat nicht geklappt", "That did not work"},  // src/ui/ui_voice.cpp:87
// --- nicht mehr im Quelltext gefunden ---
{"Alde Compact 3020", "Alde Compact 3020"},
{"Alde Compact 3030", "Alde Compact 3030"},
{"Alde Compact 3030 Plus", "Alde Compact 3030 Plus"},
{"LIN-Pins nicht eingestellt", "LIN pins not configured"},
{"Keine Antwort vom Alde-Kessel (LIN)", "No response from the Alde boiler (LIN)"},
{"Störung am Alde-Kessel", "Fault at the Alde boiler"},
{"Befehl wird übertragen …", "Sending command …"},
{"Musik", "Music"},
{"Renogy Laderegler", "Renogy charge controller"},
{"Renogy DC-DC-Lader", "Renogy DC-DC charger"},
{"Renogy Wechselrichter", "Renogy inverter"},
{"SuperSense Tankmodul", "SuperSense tank module"},
{"Warte …", "Waiting …"},
{"Verbindung getrennt", "Connection closed"},
{"Kopplung abgelehnt – braucht der Akku eine PIN?", "Pairing rejected – does the battery need a PIN?"},
{"Akku verlangt eine Kopplungs-PIN – bitte eintragen", "Battery requires a pairing PIN – please enter it"},
{"Verbinde …", "Connecting …"},
{"Nicht erreichbar – Akku in Reichweite? App geschlossen?", "Not reachable – battery in range? App closed?"},
{"Kopplung abgelehnt – PIN pruefen", "Pairing rejected – check the PIN"},
{"Kopplung fehlgeschlagen", "Pairing failed"},
{"Verbunden, aber keine Werte – siehe Protokoll", "Connected, but no values – see log"},
{"Verbunden, warte auf Werte …", "Connected, waiting for values …"},
{"Super B: Anfrage nicht gesendet", "Super B: request not sent"},
{"EcoFlow-Seriennummer fehlt – bitte ueber die Suche neu hinzufuegen", "EcoFlow serial number missing – please add it again via search"},
{"EcoFlow-Benutzer-ID fehlt – im Editor (Power Stations) anmelden", "EcoFlow user ID missing – sign in (Power Stations)"},
{"Suche gestartet (60 s)", "Search started (60 s)"},
{"Ungültige Adresse", "Invalid address"},
{"Dieses Gerät ist schon eingerichtet", "This device is already set up"},
{"EcoFlow bitte über „Power Stations suchen“ hinzufügen (Seriennummer nötig)", "Please add EcoFlow via “Search power stations” (serial number needed)"},
{"E-Mail und Passwort eingeben", "Enter email and password"},
{"Anmeldung läuft schon", "Sign-in already running"},
{"Melde an …", "Registering …"},
{"Zu wenig Speicher für die Anmeldung", "Not enough memory for sign-in"},
{"EcoFlow ist in dieser Firmware nicht eingebaut", "EcoFlow is not included in this firmware"},
{"Stufe", "Level"},
{"rein ", "in "},
{"raus ", "out "},
{"an", "on"},
{"aus", "off"},
{"kein Tanksensor angeschlossen", "no tank sensor connected"},
{"Solltemperatur", "Set temperature"},
{"Spannung", "Voltage"},
{"Temperatur", "Temperature"},
{"Tank 1", "Tank 1"},
{"Tank 2", "Tank 2"},
{"Tank 3", "Tank 3"},
{"Tank 4", "Tank 4"},
{"Inhalt", "Content"},
{"Tanks", "Tanks"},
{"Ladephase", "Charge state"},
{"Heute", "Today"},
{"Last", "Load"},
{"Ladestrom", "Charge current"},
{"Eingang", "Input"},
{"Leistung", "Power"},
{"Ausgang", "Output"},
{"Ladezustand", "State of charge"},
{"AC-Ausgang", "AC output"},
{"DC-Ausgang", "DC output"},
{"AC-Eingang", "AC input"},
{"DC-Eingang", "DC input"},
{"Restzeit", "Time left"},
{"Strom", "Current"},
{"Starter", "Starter"},
{"lädt", "charging"},
{"Zyklen", "Cycles"},
{"Gesundheit", "Health"},
{"entlädt", "discharging"},
{"Ruhe", "Idle"},
{"in Ordnung", "OK"},
{"Verbunden, warte auf Daten …", "Connected, waiting for data …"},
{"Zugang abgelehnt – Passwort prüfen", "Access denied – check the password"},
{"GX %s nicht erreichbar – MQTT am GX eingeschaltet?", "GX %s not reachable – is MQTT enabled on the GX?"},
{"Verbunden, warte auf die Portal-ID des GX …", "Connected, waiting for the GX portal ID …"},
{"Cerbo GX ", "Cerbo GX "},
{"Ladegerät", "Charger"},
{"Wechselrichter", "Inverting"},
{"DC-System", "DC system"},
{"Solarregler", "Solar charger"},
{"Lichtmaschinenregler", "Alternator regulator"},
{"DC-DC-Lader", "DC-DC charger"},
{"Tank", "Tank"},
{"Generator", "Generator"},
{"GX nicht verbunden", "GX not connected"},
{"Nur Laden", "Charger only"},
{"Nur Wechselrichter", "Inverter only"},
{"Ein", "On"},
{"Unbekannt", "Unknown"},
{"Landstrom", "Shore power"},
{"Prüfe ", "Checking "},
{"Gefunden: ", "Found: "},
{"WLAN des GX", "GX WiFi"},
{"Suche ", "Searching "},
{"Durchsuche das Netz ", "Scanning the network "},
{"Fund", "hit"},
{"Kein GX gefunden. Am GX: Einstellungen > Dienste > MQTT einschalten.", "No GX found. On the GX: Settings > Services > enable MQTT."},
{"Kein WLAN – zuerst mit dem Netz des GX verbinden.", "No WiFi – connect to the GX network first."},
{"Suche …", "Searching …"},
{"Suche konnte nicht starten (Speicher).", "Search could not start (memory)."},
{"Zigbee (eingebaut)", "Zigbee (built-in)"},
{"Shelly (Bluetooth)", "Shelly (Bluetooth)"},
{"Zigbee2MQTT", "Zigbee2MQTT"},
{"offline", "offline"},
{"Deckenlicht", "Ceiling light"},
{"Wandlicht", "Wall light"},
{"Bettlicht links", "Bed light left"},
{"Bettlicht rechts", "Bed light right"},
{"Licht Dusche", "Shower light"},
{"Licht Waschraum", "Washroom light"},
{"Ambientelicht 1", "Ambient light 1"},
{"Ambientelicht 2", "Ambient light 2"},
{"Ambientelicht 3", "Ambient light 3"},
{"Zusatzlicht links", "Extra light left"},
{"Zusatzlicht Mitte", "Extra light centre"},
{"Zusatzlicht rechts", "Extra light right"},
{"Küchenlicht", "Kitchen light"},
{"Außenlicht", "Awning light"},
{"Licht Therme", "Boiler light"},
{"Fußbodenlicht", "Floor light"},
{"Licht Klimaanlage", "Air conditioner light"},
{"Fußbodenheizung", "Floor heating"},
{"Therme", "Boiler"},
{"Klimaanlage", "Air conditioner"},
{"Hauptschalter", "Main switch"},
{"Zündung (D+)", "Ignition (D+)"},
{"Heizung", "Heating"},
{"Heizung elektrisch", "Heating electric"},
{"Heizung Gas", "Heating gas"},
{"Truma Heizung", "Truma heating"},
{"Truma Warmwasser", "Truma hot water"},
{"Klimaanlage (Truma)", "Air conditioner (Truma)"},
{"Innentemperatur", "Inside temperature"},
{"Außentemperatur", "Outside temperature"},
{"Batterietemperatur", "Battery temperature"},
{"Heizung Soll", "Heating set point"},
{"Warmwasser Soll", "Hot water set point"},
{"Truma Raum Soll", "Truma room set point"},
{"Truma Wasser Soll", "Truma water set point"},
{"Klima Soll", "A/C set point"},
{"Batterie Spannung", "Battery voltage"},
{"Batterie Strom", "Battery current"},
{"Batterie Ladezustand", "Battery state of charge"},
{"Batterie Restzeit", "Battery time remaining"},
{"Bordspannung", "System voltage"},
{"Ultraheat Leistung", "Ultraheat power"},
{"Kühlschrank Stufe", "Fridge level"},
{"Verbinde mit dem LSG …", "Connecting to the LSG …"},
{"Keine Antwort vom LSG – Verkabelung (RS232-Wandler, RX/TX) prüfen", "No answer from the LSG – check the wiring (RS232 converter, RX/TX)"},
{"Keine Daten mehr vom LSG", "No more data from the LSG"},
{"RX/TX-Pin und UART einstellen", "Set RX/TX pin and UART"},
{"Keine Box gewählt", "No box selected"},
{"Suche Box …", "Searching for the box …"},
{"Hobby getrennt", "Hobby disconnected"},
{"Bordbatterie", "Leisure battery"},
{"Box antwortet nicht wie erwartet", "Box does not answer as expected"},
{"Box nicht erreichbar – in Reichweite? App getrennt?", "Box not reachable – in range? App disconnected?"},
{"Hobby", "Hobby"},
{"Wasserpumpe", "Water pump"},
{"Nicht gekoppelt", "Not paired"},
{"Abonniere Werte …", "Subscribing …"},
{"Kopple …", "Pairing …"},
{"Verbindung fehlgeschlagen", "Connection failed"},
{"Verschlüsselung fehlgeschlagen – neu koppeln?", "Encryption failed – pair again?"},
{"Satellit ", "Satellite "},
{" (MPU-6050)", " (MPU-6050)"},
{"Ruuvi ", "Ruuvi "},
{"Wasserwaage ist ausgeschaltet.", "Spirit level is switched off."},
{"Der Sensor liefert gerade keinen Wert.", "The sensor is not sending a value right now."},
{"Sensor wurde gerade gewechselt.", "The sensor was just changed."},
{"Abgebrochen.", "Cancelled."},
{"Jetzt mit beiden Vorderrädern auf die Keile fahren (oder die Front anders anheben), dann „Weiter“.", "Now drive both front wheels onto the ramps (or raise the front another way), then “Next”."},
{"Jetzt das Stützrad ein gutes Stück hochkurbeln (Deichsel hoch), dann „Weiter“.", "Now wind the jockey wheel up a good bit (drawbar up), then “Next”."},
{"Kaum Neigung gemessen – die Front bitte etwas mehr anheben und noch einmal „Weiter“.", "Hardly any tilt measured – please raise the front a bit more and press “Next” again."},
{"Längs passt jetzt. Optional: nur mit den rechten Rädern auf Keile fahren, dann „Weiter“ – oder „Fertig“.", "Front/back is set now. Optional: drive only the right wheels onto ramps, then “Next” – or “Done”."},
{"Längs passt jetzt. Optional: die rechte Seite anheben (Hubstütze/Keil), dann „Weiter“ – oder „Fertig“.", "Front/back is set now. Optional: raise the right side (stabiliser/ramp), then “Next” – or “Done”."},
{"Kaum Neigung zur Seite gemessen – die rechte Seite bitte etwas mehr anheben.", "Hardly any sideways tilt measured – please raise the right side a bit more."},
{"Fertig – die Einbaulage ist eingestellt. Jetzt wieder gerade hinstellen und bei Bedarf den Nullpunkt setzen.", "Done – the mounting orientation is set. Level the vehicle again and set the zero point if needed."},
{"Fertig – die Einbaulage ist eingestellt.", "Done – the mounting orientation is set."},
{"Bitte den Assistenten neu starten.", "Please start the wizard again."},
{"Wasserwaage", "Spirit level"},
{"Kein Sensor gewählt – in der Weboberfläche einstellen.", "No sensor selected – set it up in the web interface."},
{"Sensor liefert keine Neigung.", "Sensor does not report tilt."},
{"Ausgerichtet", "Level"},
{"Rechts ", "Right side "},
{"Links ", "Left side "},
{" anheben", " up"},
{"Stützrad ", "Jockey wheel "},
{" hoch", " up"},
{" runter", " down"},
{"Vorne rechts", "Front right"},
{"Vorne links", "Front left"},
{"Hinten rechts", "Rear right"},
{"Hinten links", "Rear left"},
{" – Keile zu klein", " – ramps too small"},
{" auffahren", " onto the ramp"},
{" · Votronic ", " · Votronic "},
{"11 kg (Europa)", "11 kg (Europe)"},
{"6 kg (Europa)", "6 kg (Europe)"},
{"14 kg (Europa)", "14 kg (Europe)"},
{"20 lb (USA)", "20 lb (USA)"},
{"30 lb (USA)", "30 lb (USA)"},
{"40 lb (USA)", "40 lb (USA)"},
{"Pro Check", "Pro Check"},
{"Pro-200", "Pro-200"},
{"Pro Check H2O", "Pro Check H2O"},
{"Lippert BottleCheck", "Lippert BottleCheck"},
{"Pro Plus", "Pro Plus"},
{"Pro Plus (Mobilfunk)", "Pro Plus (cellular)"},
{"TD40/TD200 (Mobilfunk)", "TD40/TD200 (cellular)"},
{"Pro Check Universal", "Pro Check Universal"},
{"Pro-200B", "Pro-200B"},
{"Check Standard", "Check Standard"},
{"Check XL", "Check XL"},
{"Check eTrailer", "Check eTrailer"},
{"Mopeka", "Mopeka"},
{"Kein Empfang – außer Reichweite?", "No reception – out of range?"},
{"Warte auf Sensor …", "Waiting for sensor …"},
{"Kein Echo – Sensor richtig angebracht?", "No echo – sensor mounted correctly?"},
{"Ungültige Bluetooth-Adresse", "Invalid Bluetooth address"},
{"Dieser Sensor ist schon eingerichtet", "This sensor is already set up"},
{"Es sind höchstens vier Mopeka-Sensoren möglich", "At most four Mopeka sensors are possible"},
{"Gasflasche", "Gas bottle"},
{"Höhe muss zwischen 0 und 3000 mm liegen", "Height must be between 0 and 3000 mm"},
{"Leer und voll liegen zu dicht beieinander", "Empty and full are too close together"},
{"Ungültiger Inhalt", "Invalid capacity"},
{"Sensor nicht gefunden", "Sensor not found"},
{"MQTT-Gerät", "MQTT device"},
{"Tank %d", "Tank %d"},
{"Temperatur %d", "Temperature %d"},
{"Analog %d", "Analog %d"},
{"Neigung längs", "Tilt lengthwise"},
{"Neigung quer", "Tilt crosswise"},
{"Eingang %d", "Input %d"},
{"Schalter %d", "Switch %d"},
{"Sensor", "Sensor"},
{"Satellit", "Satellite"},
{"UDP", "UDP"},
{", UDP", ", UDP"},
{"Bluetooth", "Bluetooth"},
{", Bluetooth", ", Bluetooth"},
{"Schalter nicht gefunden.", "Switch not found."},
{"Satellit unbekannt.", "Unknown satellite."},
{"Der Satellit ist gerade nicht erreichbar.", "The satellite is currently not reachable."},
{"Senden fehlgeschlagen.", "Sending failed."},
{"Hobby ist gerade nicht verbunden (Hauptschalter nur über das Kabel).", "Hobby is not connected right now (main switch only via cable)."},
{"Hobby (Bluetooth/CI-BUS)", "Hobby (Bluetooth/CI-BUS)"},
{"keine SD-Karte am Gerät", "no SD card in the device"},
{"SPI-Bus nicht verfügbar", "SPI bus not available"},
{"Gen2+", "Gen2+"},
{"Gen1", "Gen1"},
{"Shelly", "Shelly"},
{"kein Bluetooth-RPC (Gen1 oder in der Shelly-App ausgeschaltet)", "no Bluetooth RPC (Gen1 or disabled in the Shelly app)"},
{"RPC-Kanäle fehlen", "RPC channels missing"},
{"Senden fehlgeschlagen", "sending failed"},
{"Antwort zu groß", "response too large"},
{"keine Antwort", "no response"},
{"Antwort unlesbar", "response unreadable"},
{"Fehler ", "Fault"},
{"Shelly verlangt ein Passwort", "Shelly requires a password"},
{"Passwort falsch", "wrong password"},
{"Anmeldung unlesbar", "login response unreadable"},
{"schon eingerichtet", "already set up"},
{"Kein Platz mehr – es sind schon 8 Shellys eingerichtet.", "No room left – 8 Shellys are already set up."},
{"Warte auf erste Verbindung …", "Waiting for first connection …"},
{"nicht erreichbar – in Reichweite? Bluetooth am Shelly an?", "not reachable – in range? Bluetooth on the Shelly enabled?"},
{"Kein Empfang – Sensor schlaeft (Rad steht) oder ausser Reichweite", "No signal – sensor asleep (wheel at rest) or out of range"},
{"Es sind höchstens sechs Reifensensoren möglich", "At most six tyre sensors are possible"},
{"vorne links", "front left"},
{"vorne rechts", "front right"},
{"hinten links", "rear left"},
{"hinten rechts", "rear right"},
{"Warte auf erste Messung …", "Waiting for first measurement …"},
{"Verbindung fehlgeschlagen – ist die App verbunden?", "Connection failed – is the app connected?"},
{"Unbekanntes Gerät (Dienst fehlt)", "Unknown device (service missing)"},
{"Passwort nicht lesbar", "Password not readable"},
{"Messung läuft …", "Measuring …"},
{"Unplausibler Messwert", "Implausible reading"},
{"Kein Messwert erhalten", "No reading received"},
{"Victron", "Victron"},
{"Nicht gefunden – außer Reichweite?", "Not found – out of range?"},
{"Es sind höchstens vier Gasflaschen möglich", "At most four gas bottles are possible"},
{"Gasflasche ", "Gas bottle"},
{"CP Plus hat den Befehl abgelehnt (Code %u)", "CP Plus rejected the command (code %u)"},
{"Keine Rückmeldung vom CP Plus", "No response from the CP Plus"},
{"Truma CP Plus", "Truma CP Plus"},
{"Hoch", "High"},
{"Boost", "Boost"},
{"Keine Verbindung zum CP Plus (LIN)", "No connection to the CP Plus (LIN)"},
{"Warte auf Anmeldung – am CP Plus „PR SET“ > Init ausführen", "Waiting for registration – run “PR SET” > Init on the CP Plus"},
{"Warte auf Status …", "Waiting for status …"},
{"Störung, Code %d", "Fault, code %d"},
{"Lese Werte …", "Reading values …"},
{"Anmeldung am Bedienteil fehlgeschlagen", "Registration at the control panel failed"},
{"Getrennt", "Disconnected"},
{"Kopplung abgelehnt – am iNet X „Gerät hinzufügen“ öffnen", "Pairing refused – open “Add device” on the iNet X"},
{"Abonnieren abgelehnt – neu koppeln?", "Subscription refused – pair again?"},
{"Suche Bedienteil …", "Looking for control panel …"},
{"Truma iNet X", "Truma iNet X"},
{"Komfort", "Comfort"},
{"Schnell", "Fast"},
{"Kopplung läuft – am iNet X „Gerät hinzufügen“ wählen", "Pairing – choose “Add device” on the iNet X"},
{"Warte auf Daten …", "Waiting for data …"},
{"Schlüssel passt nicht", "Key does not match"},
{"Gerätetyp 0x%02X wird nicht unterstützt", "Device type 0x%02X is not supported"},
{"Der Schlüssel muss 32 Zeichen lang sein (0–9, a–f)", "The key must be 32 characters long (0–9, a–f)"},
{"Es sind höchstens sechs Victron-Geräte möglich", "At most six Victron devices are possible"},
{"Windgenerator", "Wind generator"},
{"Wellengenerator", "Shaft generator"},
{"Lichtmaschine", "Alternator"},
{"Brennstoffzelle", "Fuel cell"},
{"Wassergenerator", "Water generator"},
{"DC/DC-Ladegerät", "DC/DC charger"},
{"AC-Ladegerät", "AC charger"},
{"Verbraucher", "Load"},
{"Elektroantrieb", "Electric drive"},
{"Batteriemonitor", "Battery monitor"},
{"Ladebooster", "DC-DC charger"},
{"Power Station", "Power station"},
{"BatteryProtect", "BatteryProtect"},
{"Lithium-Akku", "Lithium battery"},
{"Victron-Gerät", "Victron device"},
{"Sparbetrieb", "Low power"},
{"Bulk", "Bulk"},
{"Absorption", "Absorption"},
{"Erhaltung", "Float"},
{"Lagerung", "Storage"},
{"Ausgleichsladung", "Equalize"},
{"Durchleitung", "Passthru"},
{"Power Assist", "Power Assist"},
{"Netzteil", "Power supply"},
{"Startet", "Starting"},
{"Wiederholte Absorption", "Repeated absorption"},
{"Auto-Ausgleich", "Auto equalize"},
{"BatterySafe", "BatterySafe"},
{"Externe Steuerung", "External control"},
{"[victron-ctl] %s", "[victron-ctl] %s"},
{"Geraet verlangt PIN – gebe sie ein (%s)", "Device asks for the PIN – entering it (%s)"},
{"getrennt (Grund %d)", "disconnected (reason %d)"},
{"Wird geschaltet …", "Switching …"},
{"Wird eingestellt …", "Setting …"},
{"Victron-Steuerung: %u Auftraege offen", "Victron control: %u jobs pending"},
{"  %s Typ %u Modus %d Strom %.1f A – %s", "  %s type %u mode %d current %.1f A – %s"},
{"Kopplung abgelehnt – PIN aus VictronConnect prüfen", "Pairing rejected – check the VictronConnect PIN"},
{"Gerät antwortet nicht wie erwartet", "Device does not respond as expected"},
{"Nicht erreichbar – VictronConnect getrennt? In Reichweite?", "Not reachable – VictronConnect disconnected? In range?"},
{"Gerät hat den Schalter nicht bestätigt", "Device did not confirm the switch"},
{"Gerät hat den Ladestrom nicht bestätigt", "Device did not confirm the charging current"},
{"Gerät liefert keine Werte – PIN/Firmware prüfen", "Device returns no values – check PIN/firmware"},
{"Votronic Batterie", "Votronic battery"},
{"Votronic Solar", "Votronic solar"},
{"Votronic Ladegerät", "Votronic charger"},
{"Votronic Ladebooster", "Votronic DC-DC charger"},
{"[votronic] %s", "[votronic] %s"},
{"U3 (Erhaltung)", "U3 (float)"},
{"I (Hauptladung)", "I (bulk)"},
{"Blei-Säure", "Lead acid"},
{"Blei-Gel", "Lead gel"},
{"AGM 14,4 V", "AGM 14.4 V"},
{"AGM 14,7–14,8 V", "AGM 14.7–14.8 V"},
{"LiFePO4 13,9 V", "LiFePO4 13.9 V"},
{"LiFePO4 14,2 V", "LiFePO4 14.2 V"},
{"LiFePO4 14,4 V", "LiFePO4 14.4 V"},
{"LiFePO4 14,6 V", "LiFePO4 14.6 V"},
{"LiFePO4 14,8 V", "LiFePO4 14.8 V"},
{"lädt Batterie 1", "charging battery 1"},
{"lädt Batterie 2", "charging battery 2"},
{"Netzleistung begrenzt", "mains power limited"},
{"AES aktiv", "AES active"},
{"Votronic", "Votronic"},
{"keine Daten mehr", "no more data"},
{"Kabel: UART%d RX %d, 1000 Baud", "Cable: UART%d RX %d, 1000 baud"},
{"Keine Daten mehr – Kabel prüfen", "No more data – check the cable"},
{"Empfange Daten, aber keine gültigen Rahmen – RX-Pin/Pegel prüfen", "Receiving data but no valid frames – check RX pin/level"},
{"RX-Pin und UART einstellen", "Set RX pin and UART"},
{"S-BC getrennt (Grund %d)", "S-BC disconnected (reason %d)"},
{"Kopplung abgelehnt – PIN prüfen, Taste am S-BC kurz drücken", "Pairing rejected – check the PIN, briefly press the button on the S-BC"},
{"S-BC verlangt PIN – gebe sie ein (%s)", "S-BC asks for the PIN – entering it (%s)"},
{"Kopplung %s (authentifiziert %d, gespeichert %d)", "Pairing %s (authenticated %d, bonded %d)"},
{"Kein S-BC gewählt", "No S-BC selected"},
{"Suche S-BC …", "Searching for S-BC …"},
{"Restkapazität", "Remaining capacity"},
{"Ah", "Ah"},
{"Nennkapazität", "Nominal capacity"},
{"PV-Leistung", "PV power"},
{"PV-Spannung", "PV voltage"},
{"PV-Strom", "PV current"},
{"Batteriespannung", "Battery voltage"},
{"Regler", "Controller"},
{"Reglertemperatur", "Controller temperature"},
{"Geladen (seit Zurücksetzen)", "Charged (since reset)"},
{"Energie (seit Zurücksetzen)", "Energy (since reset)"},
{"Lademodus", "Charging mode"},
{"Batterie 2", "Battery 2"},
{"Auslastung", "Load"},
{"%s, vor %lu s", "%s, %lu s ago"},
{"Kabel", "Cable"},
{"Empfang", "Reception"},
{"Votronic: nicht gestartet", "Votronic: not started"},
{"Votronic: Bluetooth %s (S-BC %s) – %s", "Votronic: Bluetooth %s (S-BC %s) – %s"},
{"Votronic: Kabel %s (UART%d RX %d) – %s, %lu Rahmen, %lu verworfen, letzter Typ %02X", "Votronic: cable %s (UART%d RX %d) – %s, %lu frames, %lu discarded, last type %02X"},
{"  %-22s %-28s %s", "  %-22s %-28s %s"},
{"S-BC %s: Kopplung fehlgeschlagen, Fehler %d", "S-BC %s: pairing failed, error %d"},
{"S-BC %s: kein Batteriecomputer angeschlossen?", "S-BC %s: no battery computer connected?"},
{"S-BC %s: kein Solarregler angeschlossen?", "S-BC %s: no solar charger connected?"},
{"S-BC %s: Dienst fehlt", "S-BC %s: service missing"},
{"S-BC nicht erreichbar – in Reichweite? App getrennt?", "S-BC not reachable – in range? App disconnected?"},
{"S-BC antwortet nicht wie erwartet", "S-BC does not respond as expected"},
{"S-BC %s: Verbindung fehlgeschlagen", "S-BC %s: connection failed"},
{"S-BC %s verbunden", "S-BC %s connected"},
{"WLED ", "WLED "},
{"CampAmp  ***  ", "CampAmp  ***  "},
{"Lang drücken auf die Kachel Musik öffnet dieses Fenster", "Long press on the Music tile opens this window"},
{"Ton ist ausgeschaltet – im Editor unter Einstellungen → Ton & Musik einschalten.", "Sound is switched off – switch it on in the editor under Settings → Ton & Musik."},
{"C A M P A M P", "C A M P A M P"},
{"kHz", "kHz"},
{"Lautstärke", "Volume"},
{"Zufall", "Shuffle"},
{"Wiederholen", "Repeat"},
{"Liste", "Playlist"},
{"CampAmp", "CampAmp"},
{"Simple Open Camper", "Simple Open Camper"},
{"Zeitpunkt unbekannt", "Time unknown"},
{"gerade eben", "just now"},
{"vor %ld Min.", "%ld min ago"},
{"vor %ld Std.", "%ld h ago"},
{"vor %ld %s", "%ld %s ago"},
{"Tag", "day"},
{"Tagen", "days"},
{"Truma LevelControl", "Truma LevelControl"},
{"Mopeka ", "Mopeka "},
{"Messung beim Satelliten angefordert.", "Measurement requested from the satellite."},
{"Messen geht nur, wenn der Satellit per MQTT verbunden ist.", "Measuring only works when the satellite is connected via MQTT."},
{"Messung angefordert. Der Sensor meldet sich nur alle paar Minuten – das kann etwas dauern.", "Measurement requested. The sensor only reports every few minutes – this can take a while."},
{"Der Name gilt nur für dieses Panel. Leer lassen für den Namen vom Satelliten.", "The name only applies to this panel. Leave empty for the satellite's name."},
{"Tank umbenennen", "Rename tank"},
{"Gasflasche umbenennen", "Rename gas bottle"},
{"Zum Beispiel „Frischwasser“.", "For example “Fresh water”."},
{"Zum Beispiel „Flasche links“ oder „Reserve“.", "For example “Left bottle” or “Reserve”."},
{"Sensor entfernen?", "Remove sensor?"},
{"Das Panel wertet diesen Sensor dann nicht mehr aus. Die Kachel bleibt leer, bis du sie im Editor entfernst.", "The panel will no longer read this sensor. The tile stays empty until you remove it in the editor."},
{"Füllhöhe bei leer (mm)", "Level when empty (mm)"},
{"Sensor misst von oben: Abstand zur Oberfläche, wenn der Tank leer ist – also etwa die Tankhöhe.", "Sensor measures from the top: distance to the surface when the tank is empty – roughly the tank height."},
{"Messwert, wenn die Flasche leer ist. Bei Gasflaschen meist 38 mm.", "Reading when the bottle is empty. Usually 38 mm for gas bottles."},
{"Füllhöhe bei voll (mm)", "Level when full (mm)"},
{"Abstand zur Oberfläche, wenn der Tank voll ist.", "Distance to the surface when the tank is full."},
{"Messwert bei voller Flasche (bei Gas: 80 % Füllung).", "Reading with a full bottle (gas: 80 % filled)."},
{"Gasmenge bei voll (kg)", "Gas amount when full (kg)"},
{"Inhalt bei voll (Liter)", "Capacity when full (litres)"},
{"0 = keine Menge anzeigen, nur Prozent.", "0 = don't show an amount, percent only."},
{"Gespeichert.", "Saved."},
{"Flasche", "Bottle"},
{"Eigene Werte …", "Custom values …"},
{"Dieser Sensor ist nicht mehr eingerichtet.", "This sensor is no longer set up."},
{"Gasmenge", "Gas amount"},
{"Akku des Sensors", "Sensor battery"},
{"Temperatur am Sensor", "Temperature at sensor"},
{"Messqualität", "Measurement quality"},
{"Letzter Empfang", "Last received"},
{"Letzte Messung", "Last measurement"},
{"Füllhöhe", "Fill height"},
{"Jetzt messen", "Measure now"},
{"Heiß", "Hot"},
{"Heizung aus", "Heating off"},
{"  ·  Boiler ", "  ·  Water heater "},
{"Noch kein Status vom Bedienteil – bitte kurz warten.", "No status from the control panel yet – please wait a moment."},
{"Modus", "Mode"},
{"Boiler", "Water heater"},
{"Eco 40°", "Eco 40°"},
{"Heiß 60°", "Hot 60°"},
{"Gas", "Gas"},
{"Elektro", "Electric"},
{"1 kW", "1 kW"},
{"2 kW", "2 kW"},
{"3 kW", "3 kW"},
{"Energie", "Energy"},
{"Mix 900 W", "Mix 900 W"},
{"Mix 1800 W", "Mix 1800 W"},
{"Elektro 900 W", "Electric 900 W"},
{"Elektro 1800 W", "Electric 1800 W"},
{"Elektro aus", "Electric off"},
{"Innen ", "Inside"},
{"   ·   Außen ", "   ·   Outside"},
{"   ·   Wasser ", "   ·   Water"},
{"   ·   Glykol ", "   ·   Glycol"},
{"   ·   %.1f V", "   ·   %.1f V"},
{"Diese Heizung ist in der Firmware nicht eingeschaltet.", "This heating system is not enabled in the firmware."},
{"Sensor nicht eingerichtet", "Sensor not set up"},
{"misst …", "measuring …"},
{"nicht eingerichtet", "not set up"},
{"in der Firmware ausgeschaltet", "disabled in the firmware"},
{"Sonden %d/%d", "Probes %d/%d"},
{"Sonden unplausibel", "Probes implausible"},
{"Der Satellit meldet diesen Anschluss gerade nicht.", "The satellite is currently not reporting this connection."},
{"Verbinde das Panel mit deinem Heimnetz – oder lass es im Router-Modus ein eigenes WLAN für deinen Zigbee-Hub öffnen.", "Connect the panel to your home network – or let it open its own Wi-Fi for your Zigbee hub in router mode."},
{"MQTT ist eingeschaltet, aber es ist noch kein Broker eingerichtet. Unter Einstellungen → MQTT die Adresse eintragen, den eingebauten Broker einschalten oder MQTT ausschalten, wenn du es nicht brauchst.", "MQTT is switched on, but no broker is set up yet. Under Settings → MQTT enter the address, switch on the built-in broker or switch MQTT off if you don’t need it."},
{"Akkus", "Batteries"},
{"Füllstand", "Level"},
{"Sensor-Batterie", "Sensor battery"},
{"%d von 3", "%d of 3"},
{"Verbindung", "Connection"},
{"WLAN: ", "Wi-Fi: "},
{"Passwort: ", "Password: "},
{"Einrichten im Browser:", "Set up in the browser:"},
{"MQTT verbunden", "MQTT connected"},
{"MQTT nicht verbunden", "MQTT not connected"},
{"MQTT aus", "MQTT off"},
{"Ladestrom (max.)", "Charging current (max.)"},
{"Netzstrom-Begrenzung", "Input current limit"},
{"Einschalten", "Switch on"},
{"Ausschalten", "Switch off"},
{"Fehler – nur Ausschalten", "Error – switch off only"},
{"Soll rechts (antippen: links)", "Set right (tap: left)"},
{"Soll links (antippen: rechts)", "Set left (tap: right)"},
{"innen ", "inside "},
{"jetzt ", "now "},
{"Die Heizung meldet einen Fehler – nur Ausschalten ist möglich.", "The heater reports an error – it can only be switched off."},
{"Das ging nicht.", "That did not work."},
{"Nur Anzeige.", "Display only."},
{"Unter diesem Namen findest du das Panel im WLAN. Änderung gilt nach einem Neustart.", "You find the panel on the Wi-Fi under this name. The change applies after a restart."},
{"8 bis 63 Zeichen. Änderung gilt nach einem Neustart.", "8 to 63 characters. The change applies after a restart."},
{"Funkkanal des Panel-WLANs (1–13).", "Radio channel of the panel Wi-Fi (1–13)."},
{"Wie in Zigbee2MQTT unter mqtt.base_topic – meistens zigbee2mqtt.", "As in Zigbee2MQTT under mqtt.base_topic – usually zigbee2mqtt."},
{"Geräte aus MQTT-Discovery werden gesucht.", "Looking for devices from MQTT discovery."},
{"MQTT-Discovery ist aus.", "MQTT discovery is off."},
{"ESPHome, Tasmota & Co.", "ESPHome, Tasmota & co."},
{"Geräte aus MQTT-Discovery anzeigen", "Show devices from MQTT discovery"},
{"Geräte, die sich am Broker per Home-Assistant-Discovery melden (ESPHome mit „mqtt:“, Tasmota …), erscheinen wie Satelliten in der Geräteliste – eigene Gruppe je Gerät.", "Devices that announce themselves on the broker via Home Assistant discovery (ESPHome with “mqtt:”, Tasmota …) appear like satellites in the device list – one group per device."},
{" Gefunden: %u Werte von %u Geräten.", " Found: %u values from %u devices."},
{"Shelly (MQTT)", "Shelly (MQTT)"},
{"Derselbe Broker, den auch Zigbee2MQTT benutzt – beim SMHUB Nano der eingebaute Mosquitto. Dort unter MQTT „Allow External“ einschalten, damit das Panel sich verbinden darf.", "The same broker Zigbee2MQTT uses – on the SMHUB Nano the built-in Mosquitto. Enable “Allow External” under MQTT there so the panel may connect."},
{"Name in Zigbee2MQTT: ", "Name in Zigbee2MQTT:"},
{"Shelly ", "Shelly "},
{"). Der Name gilt nur für dieses Panel.", "). The name only applies to this panel."},
{"Shelly per Bluetooth ", "Shelly via Bluetooth "},
{"WLED „", "WLED “"},
{"Noch keine Geräte mit Werten.", "No devices with values yet."},
{"Noch keine Geräte von Zigbee2MQTT empfangen.", "No devices received from Zigbee2MQTT yet."},
{"Fehlende Geräte wurden ergänzt.", "Missing devices have been added."},
{"Alles neu anordnen?", "Rearrange everything?"},
{"Alle Kacheln werden neu verteilt. Eigene Positionen und Größen gehen dabei verloren, Namen bleiben erhalten.", "All tiles will be rearranged. Custom positions and sizes are lost, names are kept."},
{"Neu anordnen", "Rearrange"},
{"Kacheln wurden neu verteilt.", "Tiles have been rearranged."},
{"Tippe auf ein Gerät, um seinen Namen zu ändern. Anordnen, Icons und Größen gehen bequemer im Browser-Editor.", "Tap a device to change its name. Arranging, icons and sizes are easier in the browser editor."},
{"Fehlende ergänzen", "Add missing"},
{"Alles neu anordnen", "Rearrange everything"},
{"Dieser Sensor ist schon eingerichtet.", "This sensor is already set up."},
{"Name der Gasflasche", "Name of the gas bottle"},
{"Bluetooth-Adresse ", "Bluetooth address"},
{". Zum Beispiel „Flasche links“ oder „Reserve“.", ". For example “Left bottle” or “Reserve”."},
{"Eingerichtet. Die erste Messung folgt, sobald sich der Sensor meldet.", "Set up. The first measurement follows as soon as the sensor reports."},
{"Es sind schon vier Gasflaschen eingerichtet.", "Four gas bottles are already set up."},
{"Suche läuft. Der Sensor sendet nur alle paar Minuten – bitte etwas Geduld.", "Searching. The sensor only advertises every few minutes – please be patient."},
{"Messung angefordert.", "Measurement requested."},
{"Name des Tanks", "Name of the tank"},
{". Den Flaschentyp wählst du danach in der Detailansicht.", ". You choose the bottle type afterwards in the detail view."},
{"Tank ", "Tank "},
{"Eingerichtet. Antippen, um den Flaschentyp zu wählen (vorgegeben: 11 kg).", "Set up. Tap to choose the bottle type (default: 11 kg)."},
{"Es sind schon vier Mopeka-Sensoren eingerichtet.", "Four Mopeka sensors are already set up."},
{"Suche läuft. Am Sensor kurz die Sync-Taste drücken, dann ist er leicht zu erkennen.", "Searching. Briefly press the sync button on the sensor to identify it easily."},
{"Pro Check, Pro Plus, Pro Universal, H2O, TD40 und die älteren Standard-Sensoren. Sie senden ihre Werte laufend – das Panel hört nur mit, die Mopeka-App bleibt nutzbar.", "Pro Check, Pro Plus, Pro Universal, H2O, TD40 and the older Standard sensors. They send their values continuously – the panel only listens, the Mopeka app keeps working."},
{"Noch kein Mopeka-Sensor eingerichtet.", "No Mopeka sensor set up yet."},
{"Suche läuft …", "Searching …"},
{"Mopeka suchen", "Search Mopeka"},
{"Gefundene Mopeka-Sensoren (Suche läuft …)", "Mopeka sensors found (searching …)"},
{"Gefundene Mopeka-Sensoren", "Mopeka sensors found"},
{"Noch nichts gefunden. Sync-Taste am Sensor drücken.", "Nothing found yet. Press the sync button on the sensor."},
{"Taste gedrückt, ", "button pressed,"},
{"eingerichtet, ", "set up,"},
{"Kopplung lösen?", "Unpair?"},
{"Lösen", "Unpair"},
{"Jetzt am iNet X „Gerät hinzufügen“ öffnen – du hast 3 Minuten.", "Now open “Add device” on the iNet X – you have 3 minutes."},
{"Das Panel trennt sich vom iNet X. Zum erneuten Verbinden musst du neu koppeln.", "The panel disconnects from the iNet X. To connect again you have to pair again."},
{"Die Uhrzeit geht beim nächsten Abruf ans CP Plus.", "The time is sent to the CP Plus on its next request."},
{"Das Panel kennt die Uhrzeit noch nicht.", "The panel does not know the time yet."},
{"Truma CP Plus (LIN-Bus)", "Truma CP Plus (LIN bus)"},
{" (LIN-Bus)", " (LIN bus)"},
{"Truma iNet X (Bluetooth)", "Truma iNet X (Bluetooth)"},
{"Uhr ans CP Plus", "Clock to CP Plus"},
{"Kopplung läuft …", "Pairing …"},
{"iNet X neu koppeln", "Pair iNet X again"},
{"iNet X koppeln", "Pair iNet X"},
{"Kopplung lösen", "Unpair"},
{"CP Plus: Nach dem Anschließen am CP Plus einmal „PR SET“ > Init ausführen, damit es das Panel als iNet Box anmeldet. ", "CP Plus: After connecting, run “PR SET” > Init once on the CP Plus so it registers the panel as an iNet Box."},
{"Alde: LIN-Leitung an die gelbe RJ12-Buchse (Pin 4, Masse Pin 2). Modell, Pins und Baudrate stehen in platformio.ini unter [alde]. ", "Alde: LIN wire to the yellow RJ12 socket (pin 4, ground pin 2). Model, pins and baud rate are set in platformio.ini under [alde]."},
{"iNet X: Erst hier „Koppeln“ tippen, dann am Bedienteil „Gerät hinzufügen“ öffnen. Das iNet X merkt sich höchstens vier Geräte.", "iNet X: First tap “Pair” here, then open “Add device” on the control panel. The iNet X remembers at most four devices."},
{"%s · %u Gerät(e) · %s", "%s · %u device(s) · %s"},
{"online", "online"},
{"Weboberfläche: http://", "Web interface: http://"},
{"Noch keine IP gemeldet.", "No IP reported yet."},
{"Bluetooth-Passwort der Satelliten", "Bluetooth password of the satellites"},
{"Gilt für alle Satelliten. Am Satelliten dasselbe Passwort in seiner Weboberfläche eintragen – nur dann nimmt das Panel ihn per Bluetooth auf.", "Applies to all satellites. Enter the same password in the satellite's web interface – only then does the panel accept it via Bluetooth."},
{"Passwort gespeichert.", "Password saved."},
{"Satelliten", "Satellites"},
{"Noch kein Satellit gehört.", "No satellite heard yet."},
{"Suche", "Search"},
{"Der Sensor erlaubt nur eine Verbindung gleichzeitig: Ist gerade die Truma-App, Home Assistant oder der Victron GX verbunden, misst das Panel beim nächsten Durchgang.", "The sensor allows only one connection at a time: if the Truma app, Home Assistant or the Victron GX is connected, the panel measures on the next round."},
{"Noch keine Gasflasche eingerichtet.", "No gas bottle set up yet."},
{"Truma suchen", "Search Truma"},
{"Alle jetzt messen", "Measure all now"},
{"Gefundene Sensoren (Suche läuft …)", "Sensors found (searching …)"},
{"Gefundene Sensoren", "Sensors found"},
{"Noch nichts gefunden. Der Sensor muss in Reichweite sein.", "Nothing found yet. The sensor must be in range."},
{"LevelControl ", "LevelControl "},
{"Messen", "Measuring"},
{"Abfrage alle", "Poll every"},
{"15 Minuten", "15 minutes"},
{"60 Minuten", "60 minutes"},
{"Häufigeres Messen kostet die Batterie des Sensors mehr.", "Measuring more often drains the sensor battery faster."},
{"Gefundene Geräte", "Devices found"},
{"Box gewählt – verbinde …", "Box selected – connecting …"},
{"Andere Box wählen", "Choose another box"},
{"Die gemerkte HobbyConnect-Box vergessen und neu suchen?", "Forget the saved HobbyConnect box and search again?"},
{"Vergessen", "Forget"},
{"RX-Pin (GPIO)", "RX pin (GPIO)"},
{"TX-Pin (GPIO)", "TX pin (GPIO)"},
{"GPIO, an dem die Sendeleitung des RS232-Wandlers (TXD) hängt; leer = keiner", "GPIO connected to the transmit line of the RS232 converter (TXD); empty = none"},
{"GPIO zur Empfangsleitung des RS232-Wandlers (RXD); leer = keiner", "GPIO to the receive line of the RS232 converter (RXD); empty = none"},
{"Gerade nicht schaltbar (nicht verbunden; Hauptschalter nur über das Kabel).", "Cannot switch right now (not connected; main switch only via cable)."},
{"Noch keine Werte – erst verbinden.", "No values yet – connect first."},
{"Kacheln angelegt (vorhandene bleiben).", "Tiles created (existing ones stay)."},
{"Wohnwagen und Reisemobile von Hobby: Licht, Bordbatterie, Wasser, Heizung, Kühlschrank und Klima – per Bluetooth über die HobbyConnect-Box oder per Kabel direkt am Steuergerät (LSG, CI-BUS).", "Hobby caravans and motorhomes: lights, leisure battery, water, heating, fridge and air conditioning – via Bluetooth through the HobbyConnect box or by cable directly at the control unit (LSG, CI-BUS)."},
{"HobbyConnect-Box", "HobbyConnect box"},
{"Box im Fahrzeug per Bluetooth verbinden", "Connect the box in the vehicle via Bluetooth"},
{"Box (Bluetooth)", "Box (Bluetooth)"},
{"Adresse", "Address"},
{"Suche läuft … Die Box muss eingeschaltet und in Reichweite sein; die Hobby-App auf dem Handy vorher trennen.", "Searching … The box must be switched on and in range; disconnect the Hobby app on the phone first."},
{"HobbyConnect", "HobbyConnect"},
{"CI-BUS am LSG (Kabel)", "CI-BUS at the LSG (cable)"},
{"Ersetzt die Box: RS232-Wandler an einer seriellen Schnittstelle", "Replaces the box: RS232 converter on a serial port"},
{"UART%d", "UART%d"},
{"Schnittstelle", "Port"},
{"GPIO ", "GPIO "},
{"RX-Pin", "RX pin"},
{"TX-Pin", "TX pin"},
{"Das LSG spricht RS232 (±12 V): nur über einen RS232-TTL-Wandler (z. B. MAX3232, 3,3 V) anschließen, 115200 Baud. Waveshare 7\": UART-Stiftleiste (GPIO 15/16). Die Nummern der Werte holt das Panel selbst vom LSG.", "The LSG talks RS232 (±12 V): connect only via an RS232-TTL converter (e.g. MAX3232, 3.3 V), 115200 baud. Waveshare 7\": UART header (GPIO 15/16). The panel reads the value numbers from the LSG itself."},
{"Achtung: UART%d benutzt das Zigbee-Modul – bitte eine andere wählen.", "Caution: UART%d is used by the Zigbee module – please choose another one."},
{"Kacheln anlegen", "Create tiles"},
{"Schalter und Lichter: Zeile antippen. Im Editor stehen die Werte in der Geräteliste unter „Hobby“, die Bordbatterie als Batteriewächter.", "Switches and lights: tap the row. In the editor the values are in the device list under “Hobby”, the leisure battery as a battery monitor."},
{"S-BC gewählt – verbinde und kopple …", "S-BC selected – connecting and pairing …"},
{"Anderen S-BC wählen", "Choose another S-BC"},
{"Den gemerkten Bluetooth Connector vergessen und neu suchen?", "Forget the saved Bluetooth Connector and search again?"},
{"Adresse des S-BC", "S-BC address"},
{"Bluetooth-Adresse, z. B. aa:bb:cc:dd:ee:ff – wenn die Suche den S-BC nicht findet", "Bluetooth address, e.g. aa:bb:cc:dd:ee:ff – if the search doesn't find the S-BC"},
{"Adresse im Format aa:bb:cc:dd:ee:ff eingeben.", "Enter the address in the format aa:bb:cc:dd:ee:ff."},
{"PIN des S-BC (ab Werk 173928); leer = Standard", "S-BC PIN (default 173928); empty = default"},
{"GPIO, an dem die Sendeleitung (TXD, RJ11 Pin 1) des Votronic-Geräts hängt; leer = keiner", "GPIO connected to the transmit line (TXD, RJ11 pin 1) of the Votronic device; empty = none"},
{"Batteriecomputer und Smart Shunt, Solarregler (SR/MPP), Ladegeräte (VBCS, VAC) und Ladebooster (VCC) von Votronic – per Bluetooth über den Bluetooth Connector S-BC oder per Kabel an der Display-Buchse eines Geräts. Nur Anzeige, das Panel stellt an den Geräten nichts ein. Noch nicht an echten Geräten getestet.", "Votronic battery computer and Smart Shunt, solar chargers (SR/MPP), chargers (VBCS, VAC) and DC-DC chargers (VCC) – via Bluetooth through the Bluetooth Connector S-BC or by cable at a device's display socket. Read-only, the panel doesn't change anything on the devices. Not yet tested with real devices."},
{"Bluetooth Connector S-BC", "Bluetooth Connector S-BC"},
{"Batteriecomputer und Solarregler per Bluetooth", "Battery computer and solar charger via Bluetooth"},
{"von Hand eingeben", "enter by hand"},
{"Suche läuft … Der S-BC muss Strom haben und in Reichweite sein; die Votronic-App auf dem Handy vorher trennen.", "Searching … The S-BC must be powered and in range; disconnect the Votronic app on the phone first."},
{"Erstes Koppeln: am S-BC die Taste kurz drücken, dann verbindet sich das Panel – leuchten beide LEDs, hat es geklappt. Die PIN ist ab Werk 173928.", "First pairing: briefly press the button on the S-BC, then the panel connects – if both LEDs light up, it worked. The default PIN is 173928."},
{"Display-Link (Kabel)", "Display Link (cable)"},
{"Display-Buchse eines Votronic-Geräts an einer seriellen Schnittstelle", "Display socket of a Votronic device on a serial port"},
{"Westernstecker RJ11 (6-polig): Pin 1 TXD an den RX-Pin, Pin 6 GND an GND. Pin 3 frei lassen, Pin 2 (VBAT+) nicht zur Versorgung nutzen. 1000 Baud, nur Empfang. Pegel vorher messen – über 3,3 V einen Spannungsteiler davor.", "RJ11 plug (6-pin): pin 1 TXD to the RX pin, pin 6 GND to GND. Leave pin 3 open, don't use pin 2 (VBAT+) as supply. 1000 baud, receive only. Measure the level first – above 3.3 V add a voltage divider."},
{"Achtung: diese Schnittstelle benutzt schon Hobby (CI-BUS).", "Caution: this port is already used by Hobby (CI-BUS)."},
{"Im Editor stehen die Geräte in der Geräteliste wie Victron-Geräte (Batteriewächter, Solarregler …).", "In the editor the devices appear in the device list like Victron devices (battery monitor, solar charger …)."},
{"Zigbee-Geräte (Lampen, Steckdosen, Sensoren) direkt am Panel – über das Funkmodul ESP32-H2 im Steckplatz auf der Rückseite, ohne Zigbee2MQTT und ohne Broker.", "Zigbee devices (lights, plugs, sensors) directly on the panel – via the ESP32-H2 radio module in the slot on the back, without Zigbee2MQTT and without a broker."},
{"Gas und Heizung", "Gas and heating"},
{"Füllstand und Heizung per Bluetooth. Wähle, welche Geräte das Panel auswerten soll – was aus ist, wird nicht gesucht und belastet Funk und WLAN nicht.", "Levels and heating over Bluetooth. Choose which devices the panel should read – disabled ones are not scanned and don't load radio and Wi-Fi."},
{"Gasflaschen, bis zu vier", "Gas bottles, up to four"},
{"Gas- und Tanksensoren, bis zu vier", "Gas and tank sensors, up to four"},
{"Heizung, Boiler und Klima über das Bedienteil", "Heating, boiler and air conditioning via the control panel"},
{"Kachel anlegen?", "Create tile?"},
{"Soll „", "Add “"},
{"“ als Kachel auf den Hauptbildschirm?", "” as a tile to the main screen?"},
{"Kachel anlegen", "Create tile"},
{"Kachel angelegt. Position und Größe änderst du im Editor.", "Tile created. Change position and size in the editor."},
{"Dieses Gerät ist schon eingerichtet.", "This device is already set up."},
{"Schlüssel für ", "Key for"},
{"32 Zeichen aus VictronConnect: Einstellungen > Produktinfo > Instant Readout > Details anzeigen.", "32 characters from VictronConnect: Settings > Product info > Instant Readout > Show details."},
{"Eingerichtet. Die Werte erscheinen in wenigen Sekunden.", "Set up. The values appear within a few seconds."},
{"Es sind schon sechs Victron-Geräte eingerichtet.", "Six Victron devices are already set up."},
{"Suche läuft. Victron-Geräte erscheinen meist nach wenigen Sekunden.", "Searching. Victron devices usually appear within a few seconds."},
{"gespeichert ", "saved "},
{"nicht eingetragen", "not entered"},
{"Gefunden (Suche läuft …)", "Found (searching …)"},
{"Gefunden", "Found"},
{"Suche läuft schon.", "Search already running."},
{"Adresse des Cerbo GX", "Cerbo GX address"},
{"IP-Adresse oder Name, z. B. 192.168.1.50. Leer = Cerbo GX aus. Am GX: Einstellungen > Dienste > MQTT einschalten.", "IP address or name, e.g. 192.168.1.50. Empty = Cerbo GX off. On the GX: Settings > Services > enable MQTT."},
{"Cerbo GX ausgeschaltet.", "Cerbo GX turned off."},
{"Gespeichert, verbinde …", "Saved, connecting …"},
{"Passwort des Cerbo GX", "Cerbo GX password"},
{"Nur nötig, wenn am GX ein Passwort für das lokale Netz gesetzt ist. Leer = kein Passwort.", "Only needed if a password for the local network is set on the GX. Empty = no password."},
{"Gespeichert, verbinde neu …", "Saved, reconnecting …"},
{"Cerbo GX (MQTT)", "Cerbo GX (MQTT)"},
{"SmartSolar, SmartShunt, BMV und Orion per Bluetooth („Instant Readout“). Das Panel hört nur mit – VictronConnect und ein GX bleiben ungestört. Pro Gerät brauchst du den Schlüssel aus VictronConnect: Einstellungen > Produktinfo > Instant Readout > Details anzeigen.", "SmartSolar, SmartShunt, BMV and Orion over Bluetooth (“Instant Readout”). The panel only listens – VictronConnect and a GX are not disturbed. For each device you need the key from VictronConnect: Settings > Product info > Instant Readout > Show details."},
{"Bluetooth (Instant Readout)", "Bluetooth (Instant Readout)"},
{"Victron auswerten", "Read Victron"},
{"Aus = das Panel sucht und lauscht nicht nach Victron-Geräten", "Off = the panel does not scan or listen for Victron devices"},
{"Noch kein Victron-Gerät eingerichtet.", "No Victron device set up yet."},
{"Geräte suchen", "Search devices"},
{"Gefundene Geräte (Suche läuft …)", "Devices found (searching …)"},
{"Noch nichts gefunden. Ist Bluetooth am Gerät eingeschaltet?", "Nothing found yet. Is Bluetooth enabled on the device?"},
{"Suche läuft (2 Minuten). Bluetooth muss am Shelly an sein (Shelly-App > Einstellungen > Bluetooth).", "Searching (2 minutes). Bluetooth must be enabled on the Shelly (Shelly app > Settings > Bluetooth)."},
{"Noch keine Kanäle – die erste Verbindung zum Shelly steht noch aus.", "No channels yet – the first connection to the Shelly is still pending."},
{"Kacheln angelegt.", "Tiles created."},
{"Passwort des Shelly", "Shelly password"},
{"Nur nötig, wenn am Shelly ein Passwort gesetzt ist (Shelly-App > Einstellungen > Authentifizierung). Meist leer lassen. Später änderbar: Shelly antippen.", "Only needed if a password is set on the Shelly (Shelly app > Settings > Authentication). Usually leave empty. Can be changed later: tap the Shelly."},
{"Eingerichtet – das Panel verbindet sich gleich. Danach „Kacheln anlegen“.", "Set up – the panel connects shortly. Then “Create tiles”."},
{"Dieser Shelly ist schon eingerichtet.", "This Shelly is already set up."},
{"Name des Shelly", "Shelly name"},
{"Zum Beispiel „Außenlicht“ oder „Wasserpumpe“.", "For example “Outdoor light” or “Water pump”."},
{"Shelly umbenennen", "Rename Shelly"},
{"Diesen Shelly entfernen", "Remove this Shelly"},
{"Entfernt.", "Removed."},
{"Wie in der Shelly-App unter Authentifizierung. Leer = kein Passwort.", "As in the Shelly app under Authentication. Empty = no password."},
{"Gespeichert – das Panel meldet sich gleich neu an.", "Saved – the panel signs in again shortly."},
{"noch nicht verbunden", "not connected yet"},
{"keine Kanäle", "no channels"},
{"Shelly per Bluetooth (Beta)", "Shelly via Bluetooth (beta)"},
{"Shelly Gen2, Gen3 und Gen4 (Plus, Pro, Mini …) ohne WLAN schalten – das Panel verbindet sich kurz per Bluetooth (Stand alle 30 s, Schalten sofort, dauert 1–2 s). Gen1 hat kein Bluetooth: dafür Shelly über MQTT.", "Switch Shelly Gen2, Gen3 and Gen4 (Plus, Pro, Mini …) without Wi-Fi – the panel connects briefly via Bluetooth (state every 30 s, switching immediately, takes 1–2 s). Gen1 has no Bluetooth: use Shelly over MQTT for those."},
{"Shellys per Bluetooth", "Shellys via Bluetooth"},
{"Shellys suchen", "Search Shellys"},
{"Eingerichtet", "Set up"},
{"gesetzt – antippen zum Ändern", "set – tap to change"},
{"VERLANGT – antippen zum Eintragen", "REQUIRED – tap to enter"},
{"Gefundene Shellys (Suche läuft)", "Shellys found (searching)"},
{"Gefundene Shellys", "Shellys found"},
{"Noch keiner gefunden … Shelly in der Nähe und Bluetooth an?", "None found yet … Is the Shelly nearby with Bluetooth on?"},
{" · schon eingerichtet", " · already set up"},
{"Sichert Layout, Namen, alle Einstellungen, Gasflaschen, Victron-Geräte, Logo und Hintergründe auf die microSD-Karte. Achtung: WLAN- und MQTT-Passwörter stehen dort lesbar.", "Saves layout, names, all settings, gas bottles, Victron devices, logo and backgrounds to the microSD card. Caution: Wi-Fi and MQTT passwords are stored there in plain text."},
{"Fahrzeug", "Vehicle"},
{"Shelly (BT)", "Shelly (BT)"},
{"über 10 Tage", "over 10 days"},
{"  ·  heute ", "  ·  today"},
{"  ·  Eingang ", "  ·  input"},
{"  ·  max. ", "  ·  max. "},
{"Antippen: abspielen", "Tap: play"},
{"  ·  Lautstärke ", "  ·  volume "},
{"  ·  längs ", "  ·  front/back "},
{", quer ", ", side "},
{"kein Empfang", "no reception"},
{"Ausgang an", "Output on"},
{"Ausgang aus", "Output off"},
{"Gerade nicht möglich – bitte gleich noch einmal.", "Not possible right now – please try again in a moment."},
{"Deichsel", "Drawbar"},
{"Front", "Front"},
{"rechts", "right"},
{"links", "left"},
{"Heck", "Rear"},
{" cm", " cm"},
{"Stützrad", "Jockey wheel"},
{"Der Name gilt nur für dieses Panel. Leer lassen für den Standardnamen.", "The name only applies to this panel. Leave empty for the default name."},
{"Victron-Gerät umbenennen", "Rename Victron device"},
{"Zum Beispiel „Solar Dach“ oder „Bordbatterie“.", "For example “Solar roof” or “House battery”."},
{"Schlüssel ändern", "Change key"},
{"Schlüssel gespeichert.", "Key saved."},
{"PIN zum Schalten", "PIN for switching"},
{"Die PIN aus VictronConnect (ab Werk 000000, bei neueren Geräten steht sie auf dem Aufkleber). Nur zum Schalten nötig.", "The PIN from VictronConnect (default 000000; on newer devices it is on the label). Only needed for switching."},
{"PIN gespeichert.", "PIN saved."},
{"Ertrag heute", "Yield today"},
{"Laststrom", "Load current"},
{"Verbraucht", "Consumed"},
{"Restlaufzeit", "Time remaining"},
{"Zusatzeingang", "Aux input"},
{"Eingang Spannung", "Input voltage"},
{"Eingang Strom", "Input current"},
{"Ausgang Spannung", "Output voltage"},
{"Ausgang Strom", "Output current"},
{"Strombegrenzung", "Current limit"},
{"Titel", "Title"},
{"Nummer", "Number"},
{"Als Nächstes", "Next step"},
{"Längs (Front/Heck)", "Front/back"},
{"Quer (links/rechts)", "Side (left/right)"},
{"noch nichts empfangen", "nothing received yet"},
{"vor %d s", "%d s ago"},
{"Cerbo GX verbunden", "Cerbo GX connected"},
{", Signal ", ", signal"},
{"Starterbatterie ", "Starter battery"},
{"Mittelpunkt ", "Midpoint"},
{"nicht belegt", "not used"},
{" von ", " of "},
{"  ·  Front tiefer", "  ·  front lower"},
{"  ·  Heck tiefer", "  ·  rear lower"},
{"  ·  links tiefer", "  ·  left lower"},
{"  ·  rechts tiefer", "  ·  right lower"},
{"Gerät meldet Fehler ", "Device reports fault"},
{" – Details in VictronConnect.", " – details in VictronConnect."},
{"Dieses Victron-Gerät ist nicht mehr eingerichtet.", "This Victron device is no longer set up."},
{"PIN", "PIN"},
{"Ungueltiges JSON", "Invalid JSON"},
{"Zu viele Versuche - bitte 30 Sekunden warten.", "Too many attempts - please wait 30 seconds."},
{"Passwort falsch.", "Wrong password."},
{"Das neue Passwort braucht 8 bis 63 Zeichen.", "The new password needs 8 to 63 characters."},
{"Bitte ein anderes als das Standardpasswort nehmen.", "Please choose a password other than the default."},
{"Das WLAN-Passwort braucht 8 bis 63 Zeichen.", "The WiFi password needs 8 to 63 characters."},
{"Dieses Gerät hat noch die alte Speicheraufteilung – einmal per USB neu aufspielen.", "This device still has the old partition layout – reflash once via USB."},
{"Kein Updater vorhanden – einmal per USB aufspielen (Umgebung …-updater).", "No updater present – flash it once via USB."},
{"Der Updater lässt sich nicht starten.", "The updater cannot be started."},
{" (Kanal ", " (channel"},
{"). Das Umbenennen in Zigbee2MQTT betrifft das ganze Gerät.", "). Renaming in Zigbee2MQTT affects the whole device."},
{"Auch in Zigbee2MQTT umbenennen", "Also rename in Zigbee2MQTT"},
{"Umbenennung an Zigbee2MQTT gesendet.", "Rename sent to Zigbee2MQTT."},
{"Geht gerade nicht - Cerbo verbunden und Wert einstellbar?", "Not possible right now - Cerbo connected and value adjustable?"},
{"Dieses Gerät lässt sich nicht schalten", "This device cannot be switched"},
{"Suche fehlgeschlagen - bitte nochmal.", "Search failed - please try again."},
{"Update fehlgeschlagen", "Update failed"},
{"Wie in der Zigbee-Bridge unter mqtt.base_topic – meistens zigbee2mqtt.", "As in the Zigbee bridge under mqtt.base_topic – usually zigbee2mqtt."},
{"Name in der Zigbee-Bridge: ", "Name in the Zigbee bridge: "},
{"). Das Umbenennen in der Zigbee-Bridge betrifft das ganze Gerät.", "). Renaming in the Zigbee bridge affects the whole device."},
{"Auch in der Zigbee-Bridge umbenennen", "Also rename in the Zigbee bridge"},
{"Umbenennung an die Zigbee-Bridge gesendet.", "Rename sent to the Zigbee bridge."},
{"Noch keine Geräte von der Zigbee-Bridge empfangen.", "No devices received from the Zigbee bridge yet."},
{"Zigbee (MQTT)", "Zigbee (MQTT)"},
{"MQTT-Broker eintragen", "Enter MQTT broker"},
{"Das Panel spricht direkt mit Zigbee2MQTT. Dafür braucht es die Adresse deines MQTT-Brokers.", "The panel talks directly to Zigbee2MQTT. It needs the address of your MQTT broker."},
{"Achtung: UART3 benutzt das Zigbee-Modul – bitte eine andere wählen.", "Caution: UART3 is used by the Zigbee module – please choose another one."},
{"Schalter und Lichter: Zeile antippen. Im Editor stehen die Werte wie die eines Satelliten „Hobby“, die Bordbatterie als Batteriewächter.", "Switches and lights: tap the row. In the editor the values appear like those of a satellite “Hobby”, the leisure battery as a battery monitor."},
{"Es sind höchstens sechs Geräte möglich", "At most six devices are possible"},
{"Satellit offline", "Satellite offline"},
{"Simply-Open-Camper-%04X", "Simply-Open-Camper-%04X"},
{"Dieses Gerät ist in Zigbee2MQTT nicht vorhanden.", "This device does not exist in Zigbee2MQTT."},
{"nicht in Zigbee2MQTT", "not in Zigbee2MQTT"},
{"Tippen zum Schalten", "Tap to switch"},
{"Satellit meldet sich nicht", "Satellite not reporting"},
{"Dieses Gerät ist in Zigbee2MQTT nicht (mehr) vorhanden.", "This device no longer exists in Zigbee2MQTT."},
{"Der Satellit hat keine IP-Adresse gemeldet – Einrichten über sein eigenes WLAN „SOC-Satellite-…“.", "The satellite has not reported an IP address – set it up via its own Wi-Fi “SOC-Satellite-…”."},
{"Einrichten im Browser: http://%s/", "Set up in the browser: http://%s/"},
{"Eigene ESP32 mit Bluetooth-Sensoren (Truma LevelControl, Mopeka, Victron). Sie senden per MQTT, UDP oder Bluetooth – ihre Geräte erscheinen hier und im Editor wie eigene.", "Your own ESP32 boards with Bluetooth sensors (Truma LevelControl, Mopeka, Victron). They send via MQTT, UDP or Bluetooth – their devices appear here and in the editor like the panel's own."},
{"Satelliten per Bluetooth", "Satellites via Bluetooth"},
{"Werte direkt per Funk empfangen, ohne WLAN", "Receive values directly over the air, without Wi-Fi"},
{"Bluetooth-Passwort", "Bluetooth password"},
{"Solar, Netz, Ladegerät, Batterie und DC-System vom Cerbo GX (Venus OS). Am GX unter Einstellungen > Dienste > MQTT einschalten und hier die IP-Adresse eintragen. Die Kacheln setzt du danach im Editor.", "Solar, grid, charger, battery and DC system from the Cerbo GX (Venus OS). On the GX enable Settings > Services > MQTT and enter its IP address here. Then place the tiles in the editor."},
{"Das Panel wertet dieses Victron-Gerät dann nicht mehr aus. Die Kachel bleibt leer, bis du sie im Editor entfernst.", "The panel will no longer read this Victron device. The tile stays empty until you remove it in the editor."},
{"TD40/TD200", "TD40/TD200"},
{"Gas/Heizung", "Gas/Heating"},
{"vor ", "ago"},
{"Einrichten", "Set up"},
{"Antippen", "Tap"},
{"für Adresse", "for address"},
{"Einrichtung ", "Setup "},
{"kein WLAN", "no WiFi"},
{"Noch nichts da", "Nothing yet"},
{"Touch kalibrieren", "Calibrate touch"},
{"Pfeilspitzen nacheinander antippen", "Tap the arrow tips one by one"},
{"Jetzt loslassen: Touch kalibrieren", "Release now: calibrate touch"},
{"Weiter halten (10 s): Passwort zuruecksetzen", "Keep holding (10 s): reset password"},
{"Passwort zurueckgesetzt (panelsat)", "Password reset (panelsat)"},
{"Fertig", "Done"},
{"Weboberfläche im Browser", "Web interface in the browser"},
{"Einrichtungs-WLAN verbinden", "Join the setup WiFi"},
{"Seite öffnet sich, sonst im Browser", "Page opens by itself, otherwise in the browser"},
{"Antippen zum Schließen", "Tap to close"},
{"WLAN", "WiFi"},
{"Zellen ", "Cells "},
{"Keine Kacheln", "No tiles"},
{"Zu viele Kacheln", "Too many tiles"},
{"Suche Hauptpanel", "Looking for main panel"},
{"niedrig", "low"},
{"Laden aus", "charging off"},
{"Entladen aus", "discharging off"},
{"bereit zur Abfrage", "ready to query"},
{"Geraetefehler", "Device error"},
{"Token erneuern", "Renew token"},
{"an ein anderes Konto gebunden", "bound to another account"},
{"Sendefehler", "Send error"},
{"erst in der App einrichten", "set it up in the app first"},
{"falscher Schluessel (Benutzer-ID?)", "wrong key (user ID?)"},
{"zu viele Geraete", "too many devices"},
{"EcoFlow-Server nicht erreichbar", "EcoFlow server not reachable"},
{"Angemeldet, Benutzer-ID gespeichert", "Signed in, user ID saved"},
{"Keine Benutzer-ID erhalten", "No user ID received"},
{"Router/GX", "Router/GX"},
{"DC-Energiezaehler", "DC energy meter"},
{"Reifen", "Tyre"},
// clang-format on
