// Uebersetzung der Panel-Oberflaeche: es
// Links der deutsche Originaltext (nicht aendern), rechts die Uebersetzung. "" = noch nicht uebersetzt,
// dann bleibt der Text deutsch. Pflege mit: python tools/i18n_update.py es
// Platzhalter wie %d, %s, %u und Sonderzeichen (\xE2\x80\xAF) in der Uebersetzung beibehalten.
// clang-format off
{"Ton lässt sich nicht starten (Speicher/I2S).", "No se puede iniciar el sonido (memoria/I2S)."},  // src/audio.cpp:524
{"Keine SD-Karte", "No hay tarjeta SD"},  // src/audio.cpp:532
{"Keine MP3-Dateien im Ordner /music der SD-Karte", "No hay archivos MP3 en la carpeta /music de la tarjeta SD"},  // src/audio.cpp:536
{"Datei lässt sich nicht öffnen", "No se puede abrir el archivo"},  // src/audio.cpp:544
{"Home Assistant", "Home Assistant"},  // src/audio.cpp:664
{"Stream lässt sich nicht öffnen", ""},  // src/audio.cpp:671
{"ELECROW CrowPanel Advanced 7\" (V1.0)", "ELECROW CrowPanel Advanced 7\" (V1.0)"},  // src/board_p4_boards.cpp:24
{"ELECROW CrowPanel Advanced 7\" (V1.1)", "ELECROW CrowPanel Advanced 7\" (V1.1)"},  // src/board_p4_boards.cpp:25
{"ELECROW CrowPanel Advanced 7\" (V1.2)", "ELECROW CrowPanel Advanced 7\" (V1.2)"},  // src/board_p4_boards.cpp:26
{"kein Touch erkannt", "no se detecta pantalla táctil"},  // src/board_p4_hw.cpp:31
{" 0x%02X", " 0x%02X"},  // src/board_p4_hw.cpp:154
{"GT%c%c%c%c @0x%02X, %ux%u", "GT%c%c%c%c @0x%02X, %ux%u"},  // src/board_p4_hw.cpp:230
{"Datei ", ""},  // src/c6_update.cpp:62
{" nicht gefunden (SD-Karte eingesteckt?)", ""},  // src/c6_update.cpp:62
{" ist keine Firmware für den ESP32-C6", ""},  // src/c6_update.cpp:73
{"Funkchip nicht bereit", ""},  // src/c6_update.cpp:78
{"Schreiben in den Funkchip fehlgeschlagen", ""},  // src/c6_update.cpp:94
{"Download oder Schreiben fehlgeschlagen – WLAN mit Internet? Einzelheiten im seriellen Log", ""},  // src/c6_update.cpp:104
{"Funkmodul aktualisiert – Panel startet neu.", ""},  // src/c6_update.cpp:109
{"Funkmodul-Update fehlgeschlagen: %s", ""},  // src/c6_update.cpp:113
{"Das Update läuft schon", ""},  // src/c6_update.cpp:120
{"Keine Datei c6.bin auf der SD-Karte", ""},  // src/c6_update.cpp:128
{"Kein WLAN – das Update kommt aus dem Internet", ""},  // src/c6_update.cpp:132
{"Kein Speicher für den Update-Task", ""},  // src/c6_update.cpp:141
{"Ausgeschaltet", "Desactivado"},  // src/esph.cpp:153
{"CrowPanel Advanced 7\" (ESP32-P4)", ""},  // src/esph.cpp:228
{"Elecrow", ""},  // src/esph.cpp:232
{"Lautsprecher", ""},  // src/esph.cpp:243
{"Verbunden", "Conectado"},  // src/esph.cpp:474
{"Home Assistant konnte den Sprachassistenten nicht starten", ""},  // src/esph.cpp:525
{"Wartet auf Home Assistant", ""},  // src/esph.cpp:572
{"Verbindung zu Home Assistant getrennt", ""},  // src/esph.cpp:578
{"Wartet auf WLAN", ""},  // src/esph.cpp:671
{"Port 6053 lässt sich nicht öffnen", ""},  // src/esph.cpp:699
{"Home Assistant will verschlüsseln – bitte ohne Schlüssel einrichten", ""},  // src/esph.cpp:742
{"Nicht eingerichtet", "Sin configurar"},  // src/ha.cpp:69
{"Token abgelehnt – in Home Assistant ein neues Token erzeugen", ""},  // src/ha.cpp:304
{"Adresse ungültig", ""},  // src/ha.cpp:479
{"Verbinde mit %s …", "Conectando a %s …"},  // src/ha.cpp:492
{"Getrennt, verbinde neu …", "Desconectado, reconectando …"},  // src/ha.cpp:577
{"%s:%d nicht erreichbar", ""},  // src/ha.cpp:579
{"Warte auf WLAN …", "Esperando Wi-Fi …"},  // src/ha.cpp:626
{"nicht erreichbar", "no accesible"},  // src/ha.cpp:689
{"Alarm", "Alarma"},  // src/ha.cpp:696
{"OK", "OK"},  // src/ha.cpp:696
{"Update da", ""},  // src/ha.cpp:700
{"An", "Encendido"},  // src/ha.cpp:701
{"Aus", "Apagado"},  // src/ha.cpp:701
{"offen", "abierto"},  // src/ha.cpp:704
{"zu", "cerrado"},  // src/ha.cpp:705
{"öffnet …", ""},  // src/ha.cpp:706
{"schließt …", ""},  // src/ha.cpp:707
{"verriegelt", ""},  // src/ha.cpp:710
{"entriegelt", ""},  // src/ha.cpp:711
{"verriegelt …", ""},  // src/ha.cpp:712
{"entriegelt …", ""},  // src/ha.cpp:713
{"klemmt", ""},  // src/ha.cpp:714
{"Heizen", ""},  // src/ha.cpp:719
{"Kühlen", ""},  // src/ha.cpp:720
{"Heizen/Kühlen", ""},  // src/ha.cpp:721
{"Automatik", ""},  // src/ha.cpp:722
{"Entfeuchten", ""},  // src/ha.cpp:723
{"Lüften", ""},  // src/ha.cpp:724
{"Eco", "Eco"},  // src/ha.cpp:725
{"spielt", ""},  // src/ha.cpp:728
{"Pause", "Pausa"},  // src/ha.cpp:729
{"bereit", ""},  // src/ha.cpp:730
{"Standby", "Standby"},  // src/ha.cpp:731
{"lädt …", ""},  // src/ha.cpp:732
{"zu Hause", ""},  // src/ha.cpp:735
{"unterwegs", ""},  // src/ha.cpp:736
{"unscharf", ""},  // src/ha.cpp:739
{"scharf (zu Hause)", ""},  // src/ha.cpp:740
{"scharf (abwesend)", ""},  // src/ha.cpp:741
{"scharf (Nacht)", ""},  // src/ha.cpp:742
{"wird scharf …", ""},  // src/ha.cpp:743
{"Verzögerung …", ""},  // src/ha.cpp:744
{"ALARM", ""},  // src/ha.cpp:745
{"arbeitet", ""},  // src/ha.cpp:748
{"in der Station", ""},  // src/ha.cpp:749
{"fährt zurück", ""},  // src/ha.cpp:750
{"Fehler", "Fallo"},  // src/ha.cpp:753
{"läuft", "en marcha"},  // src/ha.cpp:766
{"Licht", ""},  // src/ha.cpp:978
{"Schalter", "Interruptor"},  // src/ha.cpp:978
{"kW", ""},  // src/ha.cpp:1039
{"Energie: %s%s", ""},  // src/ha.cpp:1046
{"Einstellungen geladen", ""},  // src/ha.cpp:1046
{"noch keine Antwort", ""},  // src/ha.cpp:1046
{" (Fehler)", ""},  // src/ha.cpp:1047
{"Netz", "Red"},  // src/ha.cpp:1049
{"Solar", "Solar"},  // src/ha.cpp:1049
{"Batterie", "Batería"},  // src/ha.cpp:1049
{"Haus", ""},  // src/ha.cpp:1049
{"  %s %c %s = %s %s", ""},  // src/ha.cpp:1055
{"(kein Wert)", ""},  // src/ha.cpp:1056
{"  Ladestand %s = %s", ""},  // src/ha.cpp:1061
{"  roh: %s", ""},  // src/ha.cpp:1065
{"Home Assistant ist nicht verbunden.", "Home Assistant no está conectado."},  // src/ha.cpp:1075
{"In Home Assistant sind unter Einstellungen > Dashboards > Energie keine Leistungssensoren eingetragen.", ""},  // src/ha.cpp:1080
{"Energiefluss", ""},  // src/ha.cpp:1137
{"Ziel ", "Objetivo"},  // src/ha.cpp:1183
{"Tippen zum Starten", "Toque para empezar"},  // src/ha.cpp:1211
{"ausgeschaltet", ""},  // src/ha.cpp:1213
{"Akku ", ""},  // src/ha.cpp:1228
{"Kamera", ""},  // src/ha.cpp:1257
{"eigenes Zigbee-Gerät", ""},  // src/ha.cpp:1265
{"nicht in Home Assistant", ""},  // src/ha.cpp:1265
{"Home Assistant nicht verbunden", ""},  // src/ha.cpp:1265
{"Betriebsart", ""},  // src/ha.cpp:1347
{"Stopp", ""},  // src/ha.cpp:1361
{"Öffnen", ""},  // src/ha.cpp:1370
{"Zurück", "Atrás"},  // src/ha.cpp:1372
{"Weiter", ""},  // src/ha.cpp:1374
{"Quelle", "Fuente"},  // src/ha.cpp:1378
{"Voreinstellung", ""},  // src/ha.cpp:1394
{"Auswahl", ""},  // src/ha.cpp:1408
{"Anlagen mit Code lassen sich hier nicht schalten.", ""},  // src/ha.cpp:1430
{"Auslösen", ""},  // src/ha.cpp:1435
{"Abbrechen", "Cancelar"},  // src/ha.cpp:1440
{"Zurücksetzen", "Restablecer"},  // src/ha.cpp:1444
{"Art", "Tipo"},  // src/ha.cpp:1456
{"Entität", ""},  // src/ha.cpp:1459
{"Home Assistant nicht eingerichtet", ""},  // src/ha_cam.cpp:85
{"Kein Speicher", ""},  // src/ha_cam.cpp:104
{"Bearer ", "Bearer "},  // src/ha_cam.cpp:111
{"Authorization", "Authorization"},  // src/ha_cam.cpp:112
{"Home Assistant nicht erreichbar", ""},  // src/ha_cam.cpp:121
{"Token abgelehnt", ""},  // src/ha_cam.cpp:123
{"Kamera nicht gefunden", ""},  // src/ha_cam.cpp:123
{"Kein Bild", ""},  // src/ha_cam.cpp:124
{" (HTTP ", ""},  // src/ha_cam.cpp:124
{"Bild zu groß", ""},  // src/ha_cam.cpp:126
{"Kein JPEG-Bild", ""},  // src/ha_cam.cpp:128
{"Bild nicht lesbar (progressives JPEG?)", ""},  // src/ha_cam.cpp:180
{"Bild nicht lesbar", ""},  // src/ha_cam.cpp:194
{"hPa", "hPa"},  // src/ha_mqtt.cpp:190
{"kWh", "kWh"},  // src/ha_mqtt.cpp:195
{"'] in [true, 'ON', 'on', 1]", ""},  // src/ha_mqtt.cpp:308
{"MQTT ", "MQTT "},  // src/main.cpp:88
{" · HA ", ""},  // src/main.cpp:91
{" · Zigbee-Modul ", " · Módulo Zigbee "},  // src/main.cpp:94
{" · Panel-WLAN ", " · WiFi del panel "},  // src/main.cpp:98
{" Teilnehmer", " participantes"},  // src/main.cpp:98
{" · Sockets ", ""},  // src/main.cpp:101
{" (TCP ", ""},  // src/main.cpp:101
{", UDP ", ""},  // src/main.cpp:102
{"Sockets fast voll (", ""},  // src/main.cpp:116
{"nach 10 s", "tras 10 s"},  // src/main.cpp:212
{"nach 60 s", "tras 60 s"},  // src/main.cpp:213
{"Internet", "Internet"},  // src/net.cpp:109
{"Uhrenchip", "Reloj RTC"},  // src/net.cpp:129
{"WLAN ausgeschaltet", "WiFi desactivado"},  // src/net.cpp:131
{"Panel-WLAN %s aktiv", "Wi-Fi del panel %s activo"},  // src/net.cpp:153
{"Heimnetz nicht eingerichtet", "Wi-Fi de casa sin configurar"},  // src/net.cpp:165
{"Panel-WLAN %s aktiv, %d %s verbunden", "Wi-Fi del panel %s activo, %d %s conectados"},  // src/net.cpp:255
{"Gerät", "dispositivo"},  // src/net.cpp:256
{"Geräte", "dispositivos"},  // src/net.cpp:256
{"Verbunden mit %s", "Conectado a %s"},  // src/net.cpp:263
{"Verbindung verloren, verbinde neu …", "Conexión perdida, reconectando …"},  // src/net.cpp:268
{"Passwort falsch?", "¿Contraseña incorrecta?"},  // src/net.cpp:274
{"Netz %s nicht gefunden", "Red %s no encontrada"},  // src/net.cpp:276
{"Browser", "Navegador"},  // src/net.cpp:443
{"von Hand", "a mano"},  // src/net.cpp:452
{"kein Akku", "sin batería"},  // src/power.cpp:59
{"USB, lädt", "USB, cargando"},  // src/power.cpp:60
{"USB, Akku voll", "USB, batería llena"},  // src/power.cpp:61
{"Akkubetrieb", "con batería"},  // src/power.cpp:62
{"wird ermittelt …", "detectando …"},  // src/power.cpp:63
{"Gerät fehlt: ", "Falta el dispositivo: "},  // src/rules.cpp:296
{"Gerät lässt sich nicht schalten", "El dispositivo no se puede conmutar"},  // src/rules.cpp:303
{"Gerät ist nicht dimmbar", "El dispositivo no es regulable"},  // src/rules.cpp:320
{"Regel fehlt: ", "Falta la regla: "},  // src/rules.cpp:331
{"Regel „%s“ an", "Regla «%s» activada"},  // src/rules.cpp:336
{"Regel „%s“ aus", "Regla «%s» desactivada"},  // src/rules.cpp:336
{"  Fehler: ", "  Error: "},  // src/rules.cpp:348
{"  Regel \"", "  Regla \""},  // src/rules.cpp:354
{"\": ausgeschaltet", "\": desactivada"},  // src/rules.cpp:354
{"\": Bedingung nicht erfuellt", "\": condición no cumplida"},  // src/rules.cpp:358
{"\" ausgeloest", "\" disparada"},  // src/rules.cpp:361
{"Zigbee ", "Zigbee "},  // src/rules.cpp:373
{"Regeln zu gross (max. 64 KB)", "Reglas demasiado grandes (máx. 64 KB)"},  // src/rules.cpp:521
{"Speichern fehlgeschlagen (Dateisystem)", "Error al guardar (sistema de archivos)"},  // src/rules.cpp:529
{"Fehler: ", "Error: "},  // src/rules.cpp:564
{"wartet noch %d:%02d", "aún espera %d:%02d"},  // src/rules.cpp:568
{"noch nicht ausgelöst", "aún no se ha disparado"},  // src/rules.cpp:571
{"zuletzt vor %d s", "última vez hace %d s"},  // src/rules.cpp:574
{"zuletzt vor %d min", "última vez hace %d min"},  // src/rules.cpp:575
{"zuletzt vor %d h", "última vez hace %d h"},  // src/rules.cpp:576
{"Regeln: %u", "Reglas: %u"},  // src/rules.cpp:581
{"  [%u] %s", "  [%u] %s"},  // src/rules.cpp:585
{"Letzte Ereignisse:", "Últimos eventos:"},  // src/rules.cpp:587
{"Regeln sind in dieser Firmware nicht eingebaut", "Las reglas no están incluidas en este firmware"},  // src/rules.cpp:609
{"nicht geprüft", "sin comprobar"},  // src/sdcard.cpp:20
{"kein Kartenleser", "sin lector de tarjetas"},  // src/sdcard.cpp:29
{"Karte nicht lesbar (FAT32 oder exFAT nötig)", "Tarjeta ilegible (se necesita FAT32 o exFAT)"},  // src/sdcard.cpp:47
{"keine Karte eingesteckt", "no hay tarjeta"},  // src/sdcard.cpp:47
{"open-simple-HA-%04X", ""},  // src/settings.cpp:81
{"wartet auf WLAN", "esperando WiFi"},  // src/tailscale.cpp:63
{"verbindet …", "conectando …"},  // src/tailscale.cpp:64
{"meldet sich an …", "iniciando sesión …"},  // src/tailscale.cpp:65
{"verbindet neu …", "reconectando …"},  // src/tailscale.cpp:67
{"Anmeldung abgelehnt – Auth-Key abgelaufen oder Gerät nicht freigegeben", "Inicio de sesión rechazado – clave de autenticación caducada o dispositivo no aprobado"},  // src/tailscale.cpp:69
{"wartet auf Anmeldung (Link öffnen)", "esperando inicio de sesión (abrir enlace)"},  // src/tailscale.cpp:70
{"startet …", "iniciando …"},  // src/tailscale.cpp:192
{"Tailscale ", "Tailscale "},  // src/tailscale.cpp:232
{" Geräte)", " dispositivos)"},  // src/tailscale.cpp:232
{"Datei nicht lesbar oder größer als 300 KB", ""},  // src/user_icons.cpp:79
{"Kein gültiges PNG", ""},  // src/user_icons.cpp:87
{"Bild höchstens 512 × 512 Pixel", ""},  // src/user_icons.cpp:93
{"Name: 1–20 Zeichen aus a–z, 0–9, - und _", ""},  // src/user_icons.cpp:223
{"Datei ist kein PNG", ""},  // src/user_icons.cpp:227
{"Zu wenig Speicher im Panel", ""},  // src/user_icons.cpp:232
{"Speichern im Flash fehlgeschlagen", ""},  // src/user_icons.cpp:237
{"Ich habe nichts verstanden.", ""},  // src/voice.cpp:144
{"In Home Assistant ist keine Spracherkennung eingerichtet.", ""},  // src/voice.cpp:146
{"In Home Assistant ist kein Sprachassistent eingerichtet.", ""},  // src/voice.cpp:147
{"In Home Assistant ist keine Aufweckwort-Erkennung eingerichtet (openWakeWord).", ""},  // src/voice.cpp:149
{"In Home Assistant ist keine Sprachausgabe eingerichtet.", ""},  // src/voice.cpp:150
{"Zeit abgelaufen.", ""},  // src/voice.cpp:151
{"Fehler im Sprachassistenten", ""},  // src/voice.cpp:152
{"Mikrofon lässt sich nicht starten", ""},  // src/voice.cpp:175
{"Bereit – wartet auf das Aufweckwort", ""},  // src/voice.cpp:219
{"Aufweckwort-Modell fehlt", ""},  // src/voice.cpp:219
{"Bereit", ""},  // src/voice.cpp:220
{"Home Assistant hat das Display (ESPHome) nicht als Sprach-Satellit verbunden.", ""},  // src/voice.cpp:241
{"Mikrofon liefert keine Daten", ""},  // src/voice.cpp:261
{"Keine Antwort von Home Assistant.", ""},  // src/voice.cpp:380
{"Noch keine Geräteliste empfangen", "Aún no se ha recibido la lista de dispositivos"},  // src/z2m.cpp:75
{"Geräteliste empfangen (%u KB), wird ausgewertet …", "Lista de dispositivos recibida (%u KB), procesando …"},  // src/z2m.cpp:210
{"Zugang abgelehnt – Benutzer/Passwort prüfen", "Acceso denegado – compruebe usuario/contraseña"},  // src/z2m.cpp:332
{"Verbindung vom Broker abgelehnt", "El bróker rechazó la conexión"},  // src/z2m.cpp:333
{"Broker %s:%u nicht erreichbar", "Bróker %s:%u no accesible"},  // src/z2m.cpp:335
{"zu groß", "demasiado grande"},  // src/z2m.cpp:346
{"zu wenig Speicher", "memoria insuficiente"},  // src/z2m.cpp:352
{"Geräteliste %s (%u KB, frei %u KB)", "Lista de dispositivos %s (%u KB, libre %u KB)"},  // src/z2m.cpp:361
{"MQTT ausgeschaltet", "MQTT desactivado"},  // src/z2m.cpp:403
{"MQTT-Client konnte nicht starten", "No se pudo iniciar el cliente MQTT"},  // src/z2m.cpp:447
{"%u Geräte mit Lampe/Schalter aus dem Zwischenspeicher – im Editor neu laden", "%u dispositivos con lámpara/interruptor de la caché – recargar en el editor"},  // src/z2m.cpp:580
{"Geräteliste nicht lesbar (%s, %u KB)", "Lista de dispositivos ilegible (%s, %u KB)"},  // src/z2m.cpp:619
{", einige ohne Gerätedefinition", ", algunos sin definición de dispositivo"},  // src/z2m.cpp:714
{"Geräteliste wird geholt …", "Obteniendo la lista de dispositivos …"},  // src/z2m.cpp:771
{"Warte, bis sich der Hub mit dem Panel-WLAN verbindet …", "Esperando a que el hub se conecte al Wi-Fi del panel …"},  // src/z2m.cpp:799
{"Suche MQTT-Broker im Panel-WLAN …", "Buscando bróker MQTT en el Wi-Fi del panel …"},  // src/z2m.cpp:802
{"Kein Broker im Panel-WLAN gefunden – läuft Mosquitto auf dem Hub?", "No se encontró ningún bróker en el Wi-Fi del panel – ¿funciona Mosquitto en el hub?"},  // src/z2m.cpp:809
{"Keine Geräteliste unter „%s/bridge/devices“ – Basis-Topic prüfen", "No hay lista de dispositivos en «%s/bridge/devices» – compruebe el topic base"},  // src/z2m.cpp:821
{"Keine Verbindung zu MQTT", "Sin conexión con MQTT"},  // src/z2m.cpp:1099
{"Name darf nicht leer sein", "El nombre no puede estar vacío"},  // src/z2m.cpp:1103
{"Die Zeichen # und + sind nicht erlaubt", "Los caracteres # y + no están permitidos"},  // src/z2m.cpp:1104
{"Name darf nicht auf /Zahl enden", "El nombre no puede terminar en /número"},  // src/z2m.cpp:1108
{"Gerät nicht gefunden", "Dispositivo no encontrado"},  // src/z2m.cpp:1115
{"Modul gestartet", "Módulo iniciado"},  // src/zb_direct.cpp:138
{"Geraet angemeldet: ", "Dispositivo registrado: "},  // src/zb_direct.cpp:177
{" (bekannt)", " (conocido)"},  // src/zb_direct.cpp:177
{" – wird abgefragt", " – consultando"},  // src/zb_direct.cpp:177
{"Geraet abgemeldet: ", "Dispositivo dado de baja: "},  // src/zb_direct.cpp:187
{"Nicht gesetzt: ", "No establecido: "},  // src/zb_direct.cpp:248
{"Treiber: ", "Controlador: "},  // src/zb_direct.cpp:269
{"Kein Treiber gefunden", "No se encontró controlador"},  // src/zb_direct.cpp:273
{"Anlernen offen (", "Emparejamiento abierto ("},  // src/zb_direct.cpp:278
{"Anlernen geschlossen", "Emparejamiento cerrado"},  // src/zb_direct.cpp:278
{" % rF", " % HR"},  // src/zb_direct.cpp:555
{" kWh", " kWh"},  // src/zb_direct.cpp:556
{" lx", " lx"},  // src/zb_direct.cpp:557
{"kurz", "corto"},  // src/zb_direct.cpp:567
{"doppelt", "doble"},  // src/zb_direct.cpp:567
{"lang", "largo"},  // src/zb_direct.cpp:567
{"Taste ", "Botón "},  // src/zb_direct.cpp:568
{"Bewegung", "Movimiento"},  // src/zb_direct.cpp:583
{"ruhig", "tranquilo"},  // src/zb_direct.cpp:583
{"Wasser!", "¡Agua!"},  // src/zb_direct.cpp:584
{"trocken", "seco"},  // src/zb_direct.cpp:584
{"Werte", "Valores"},  // src/zb_direct.cpp:630
{"Netz wird neu gebildet", "Se está formando la red de nuevo"},  // src/zb_direct.cpp:706
{"Zigbee: Anlernen %d s angefordert", "Zigbee: emparejamiento de %d s solicitado"},  // src/zb_direct.cpp:1011
{"Zigbee: Anlernen schliessen", "Zigbee: cerrar emparejamiento"},  // src/zb_direct.cpp:1011
{"Zigbee: Zustaende angefordert", "Zigbee: estados solicitados"},  // src/zb_direct.cpp:1016
{"Zigbee: \"%s\" ans Modul gesendet (Ergebnis mit \"zb\" unter log)", ""},  // src/zb_direct.cpp:1022
{"Zigbee: Mitschrift Schalten %s", "Zigbee: registro de conmutación %s"},  // src/zb_direct.cpp:1041
{"Zigbee: Diagnose im Modul %s (Ausgabe mit \"zb\" unter log)", "Zigbee: diagnóstico en el módulo %s (salida con \"zb\" en log)"},  // src/zb_direct.cpp:1049
{"raw ", "raw "},  // src/zb_direct.cpp:1052
{"Zigbee: gesendet %s", "Zigbee: enviado %s"},  // src/zb_direct.cpp:1054
{"WLAN verbinden …", ""},  // src/ui/ui_boot.cpp:36
{"Mit Home Assistant verbinden …", ""},  // src/ui/ui_boot.cpp:36
{"Geräte und Entitäten laden …", ""},  // src/ui/ui_boot.cpp:36
{"Oberfläche starten …", ""},  // src/ui/ui_boot.cpp:37
{"Oberfläche", ""},  // src/ui/ui_boot.cpp:38
{"HA", "HA"},  // src/ui/ui_boot.cpp:170
{"Firmware %s", ""},  // src/ui/ui_boot.cpp:221
{"Nicht erreichbar", "No accesible"},  // src/ui/ui_detail.cpp:174
{"  ·  Kanal ", "  ·  Canal"},  // src/ui/ui_detail.cpp:261
{"Helligkeit", "Brillo"},  // src/ui/ui_detail.cpp:300
{"Farbtemperatur", "Temperatura de color"},  // src/ui/ui_detail.cpp:305
{"Sättigung", "Saturación"},  // src/ui/ui_detail.cpp:315
{"Schaltbares Gerät ohne weitere Einstellungen.", "Dispositivo conmutable sin más ajustes."},  // src/ui/ui_detail.cpp:349
{"Diese Lampe lässt sich nur ein- und ausschalten.", "Esta luz solo se puede encender y apagar."},  // src/ui/ui_detail.cpp:350
{"Energiefluss wird geladen …", ""},  // src/ui/ui_energy.cpp:187
{"Ausführen", ""},  // src/ui/ui_ha.cpp:77
{"Bild wird geholt …", ""},  // src/ui/ui_ha.cpp:308
{"Tippen zum Schließen", ""},  // src/ui/ui_ha.cpp:318
{"Kamera: Vollbild %s, Bilder gezeigt %u, letztes Bild nach %u ms", ""},  // src/ui/ui_ha.cpp:500
{"ABC", "ABC"},  // src/ui/ui_input.cpp:11
{"Übernehmen", "Aplicar"},  // src/ui/ui_input.cpp:145
{"Zigbee-Modul nicht verbunden", "Módulo Zigbee no conectado"},  // src/ui/ui_main.cpp:21
{"nicht verfügbar", "no disponible"},  // src/ui/ui_main.cpp:23
{"Unbekanntes Gerät", "Dispositivo desconocido"},  // src/ui/ui_main.cpp:88
{"Keine Verbindung zum MQTT-Broker.", "Sin conexión con el bróker MQTT."},  // src/ui/ui_main.cpp:295
{"Noch keine Verbindung zum MQTT-Broker.", "Aún sin conexión con el bróker MQTT."},  // src/ui/ui_main.cpp:530
{"Geräte wurden verteilt. Feinschliff im Browser-Editor.", "Dispositivos distribuidos. Ajuste fino en el editor del navegador."},  // src/ui/ui_main.cpp:534
{"Willkommen", "Bienvenido"},  // src/ui/ui_main.cpp:557
{"Verbinde das Display hier mit deinem WLAN – oder wähle am Handy das WLAN „%s“ (Passwort %s): dort öffnet sich die Einrichtung von selbst, sonst http://4.3.2.1/ aufrufen.", ""},  // src/ui/ui_main.cpp:559
{"Home Assistant einrichten", ""},  // src/ui/ui_main.cpp:566
{"Öffne im Browser http://%s/ und trage unter Einstellungen → Home Assistant die Adresse und ein langlebiges Zugangs-Token ein (in Home Assistant: Profil → Sicherheit).", ""},  // src/ui/ui_main.cpp:568
{"Kein MQTT-Broker eingerichtet", "No hay broker MQTT configurado"},  // src/ui/ui_main.cpp:575
{"MQTT ist eingeschaltet, aber es ist noch kein Broker eingerichtet. Unter Einstellungen → MQTT die Adresse eintragen oder MQTT ausschalten, wenn du es nicht brauchst.", "MQTT está activado, pero aún no hay ningún broker configurado. En Ajustes → MQTT introduzca la dirección o desactive MQTT si no lo necesita."},  // src/ui/ui_main.cpp:576
{"Panel-WLAN ist bereit", "El Wi-Fi del panel está listo"},  // src/ui/ui_main.cpp:581
{"Verbinde den SMHUB Nano im WLAN-Menü mit „%s“, Passwort %s. Das Panel findet den MQTT-Broker darauf von selbst. Stand: %s", "Conecte el SMHUB Nano en su menú Wi-Fi a «%s», contraseña %s. El panel encuentra el bróker MQTT por sí solo. Estado: %s"},  // src/ui/ui_main.cpp:583
{"Noch keine Geräte auf dem Panel", "Aún no hay dispositivos en el panel"},  // src/ui/ui_main.cpp:590
{"Ordne sie im Browser an: http://%s/ – oder lass alle Lampen und Schalter automatisch verteilen.", "Ordénelos en el navegador: http://%s/ – o deje que todas las luces e interruptores se distribuyan automáticamente."},  // src/ui/ui_main.cpp:591
{"Diese Seite ist leer", "Esta página está vacía"},  // src/ui/ui_main.cpp:597
{"Zieh im Editor unter http://%s/ Geräte auf diese Seite.", "Arrastre dispositivos a esta página en el editor en http://%s/."},  // src/ui/ui_main.cpp:598
{"Netzwerk einrichten", "Configurar red"},  // src/ui/ui_main.cpp:614
{"Status", "Estado"},  // src/ui/ui_main.cpp:615
{"MQTT einrichten", "Configurar MQTT"},  // src/ui/ui_main.cpp:616
{"Adresse anzeigen", "Mostrar dirección"},  // src/ui/ui_main.cpp:617
{"Automatisch anordnen", "Ordenar automáticamente"},  // src/ui/ui_main.cpp:619
{"Zustand", "Estado"},  // src/ui/ui_main.cpp:663
{"Modell", "Modelo"},  // src/ui/ui_main.cpp:666
{"Kein WLAN: %s  –  antippen, um ein Netz zu wählen", "Sin Wi-Fi: %s  –  toque para elegir una red"},  // src/ui/ui_main.cpp:739
{"Nur am Display bedienbar.", ""},  // src/ui/ui_main.cpp:873
{"Gerät nicht gefunden.", "Dispositivo no encontrado."},  // src/ui/ui_main.cpp:878
{"Kein Schalter.", "No es un interruptor."},  // src/ui/ui_main.cpp:891
{"Neues Zigbee-Gerät – Kachel angelegt.", "Nuevo dispositivo Zigbee – mosaico creado."},  // src/ui/ui_main.cpp:1096
{"Neue Zigbee-Geräte – Kacheln angelegt.", "Nuevos dispositivos Zigbee – mosaicos creados."},  // src/ui/ui_main.cpp:1096
{"Das ist ein Zigbee-Gerät dieses Displays – bitte seine Zigbee-Kachel verwenden.", ""},  // src/ui/ui_main.cpp:1156
{"Diese Entität gibt es in Home Assistant nicht (mehr).", ""},  // src/ui/ui_main.cpp:1157
{"Dieses Gerät ist gerade nicht verfügbar.", "Este dispositivo no está disponible ahora."},  // src/ui/ui_main.cpp:1160
{"Sonntag", "Domingo"},  // src/ui/ui_saver.cpp:33
{"Montag", "Lunes"},  // src/ui/ui_saver.cpp:33
{"Dienstag", "Martes"},  // src/ui/ui_saver.cpp:33
{"Mittwoch", "Miércoles"},  // src/ui/ui_saver.cpp:33
{"Donnerstag", "Jueves"},  // src/ui/ui_saver.cpp:33
{"Freitag", "Viernes"},  // src/ui/ui_saver.cpp:33
{"Samstag", "Sábado"},  // src/ui/ui_saver.cpp:33
{"Januar", "Enero"},  // src/ui/ui_saver.cpp:34
{"Februar", "Febrero"},  // src/ui/ui_saver.cpp:34
{"März", "Marzo"},  // src/ui/ui_saver.cpp:34
{"April", "Abril"},  // src/ui/ui_saver.cpp:34
{"Mai", "Mayo"},  // src/ui/ui_saver.cpp:34
{"Juni", "Junio"},  // src/ui/ui_saver.cpp:34
{"Juli", "Julio"},  // src/ui/ui_saver.cpp:34
{"August", "Agosto"},  // src/ui/ui_saver.cpp:35
{"September", "Septiembre"},  // src/ui/ui_saver.cpp:35
{"Oktober", "Octubre"},  // src/ui/ui_saver.cpp:35
{"November", "Noviembre"},  // src/ui/ui_saver.cpp:35
{"Dezember", "Diciembre"},  // src/ui/ui_saver.cpp:35
{"Ecke getroffen! (%lu)", "¡Esquina alcanzada! (%lu)"},  // src/ui/ui_saver.cpp:154
{"Los!", "¡Vamos!"},  // src/ui/ui_saver.cpp:340
{"Links gewinnt!", "¡Gana la izquierda!"},  // src/ui/ui_saver.cpp:402
{"Rechts gewinnt!", "¡Gana la derecha!"},  // src/ui/ui_saver.cpp:402
{"Verbinde mit ", "Conectar con"},  // src/ui/ui_settings.cpp:112
{"Passwort für ", "Contraseña de"},  // src/ui/ui_settings.cpp:117
{"WLAN-Passwort eingeben. Mit dem Auge-Symbol wird es sichtbar.", "Introduzca la contraseña Wi-Fi. El icono del ojo la hace visible."},  // src/ui/ui_settings.cpp:118
{"Die Suche hat nicht geklappt. Bitte noch einmal auf „Netzwerke suchen“ tippen.", "La búsqueda no funcionó. Toque de nuevo «Buscar redes»."},  // src/ui/ui_settings.cpp:138
{"Keine Netze gefunden. Das Panel unterstützt nur 2,4 GHz.", "No se encontraron redes. El panel solo admite 2,4 GHz."},  // src/ui/ui_settings.cpp:139
{"Suche nach Netzen …", "Buscando redes …"},  // src/ui/ui_settings.cpp:167
{"Netzname (SSID)", "Nombre de red (SSID)"},  // src/ui/ui_settings.cpp:173
{"Name des verborgenen Netzes, genau wie im Router eingetragen.", "Nombre de la red oculta, exactamente como en el router."},  // src/ui/ui_settings.cpp:174
{"Panel startet neu …", "El panel se reinicia …"},  // src/ui/ui_settings.cpp:189
{"Netzwerk", "Red"},  // src/ui/ui_settings.cpp:193
{"Router", "Router"},  // src/ui/ui_settings.cpp:193
{"Kombi", "Combinado"},  // src/ui/ui_settings.cpp:193
{"WLAN aus", "WiFi apagado"},  // src/ui/ui_settings.cpp:193
{"Panel und Hub hängen beide im Heimnetz.", "El panel y el hub están en el Wi-Fi de casa."},  // src/ui/ui_settings.cpp:194
{"Panel öffnet ein eigenes WLAN für den Hub. Kein Heimnetz nötig.", "El panel abre su propio Wi-Fi para el hub. No se necesita red doméstica."},  // src/ui/ui_settings.cpp:195
{"Eigenes WLAN für den Hub plus Heimnetz mit Internet-Weiterleitung.", "Wi-Fi propio para el hub más Wi-Fi de casa con reenvío a internet."},  // src/ui/ui_settings.cpp:196
{"Kein WLAN: mehr Speicher, Bluetooth läuft ungestört. Kein MQTT, kein Editor.", "Sin WiFi: más memoria, el Bluetooth funciona sin interferencias. Sin MQTT, sin editor."},  // src/ui/ui_settings.cpp:197
{"Das Panel wechselt in den %s-Modus und startet dafür neu.", "El panel cambia al modo %s y se reinicia."},  // src/ui/ui_settings.cpp:205
{"Betriebsart wechseln?", "¿Cambiar modo de funcionamiento?"},  // src/ui/ui_settings.cpp:206
{"Wechseln und neu starten", "Cambiar y reiniciar"},  // src/ui/ui_settings.cpp:206
{"Name des Panel-WLANs", "Nombre del Wi-Fi del panel"},  // src/ui/ui_settings.cpp:218
{"Unter diesem Namen findet der Hub das Panel. Änderung gilt nach einem Neustart.", "Con este nombre el hub encuentra el panel. El cambio se aplica tras reiniciar."},  // src/ui/ui_settings.cpp:219
{"Passwort des Panel-WLANs", "Contraseña del Wi-Fi del panel"},  // src/ui/ui_settings.cpp:223
{"8 bis 63 Zeichen. Änderung gilt nach einem Neustart – der Hub muss dann neu verbunden werden.", "De 8 a 63 caracteres. El cambio se aplica tras reiniciar – el hub debe volver a conectarse."},  // src/ui/ui_settings.cpp:224
{"Funkkanal (1–13)", "Canal de radio (1–13)"},  // src/ui/ui_settings.cpp:228
{"Möglichst weit weg vom Zigbee-Kanal: bei Zigbee 11 eignet sich WLAN 13, bei Zigbee 25 WLAN 1.", "Lo más lejos posible del canal Zigbee: con Zigbee 11 conviene Wi-Fi 13, con Zigbee 25 Wi-Fi 1."},  // src/ui/ui_settings.cpp:229
{"Das Passwort braucht mindestens 8 Zeichen.", "La contraseña necesita al menos 8 caracteres."},  // src/ui/ui_settings.cpp:243
{"Bitte einen Kanal zwischen 1 und 13 wählen.", "Elija un canal entre 1 y 13."},  // src/ui/ui_settings.cpp:250
{"Zugangspasswort zurücksetzen?", "¿Restablecer la contraseña de acceso?"},  // src/ui/ui_settings.cpp:271
{"Das Passwort für Editor und Weboberfläche ist danach wieder „panelsat“. Beim nächsten Öffnen im Browser muss ein neues festgelegt werden. Angemeldete Browser werden abgemeldet.", "La contraseña del editor y la interfaz web vuelve a ser «panelsat». Al abrirla de nuevo en el navegador hay que fijar una nueva. Los navegadores conectados se desconectan."},  // src/ui/ui_settings.cpp:272
{"Zurückgesetzt – im Browser ein neues Passwort festlegen.", "Restablecida – fije una nueva contraseña en el navegador."},  // src/ui/ui_settings.cpp:276
{"Aus (WLAN ausgeschaltet)", "Apagado (WiFi desactivado)"},  // src/ui/ui_settings.cpp:286
{"Aus – zum Bearbeiten freigeben", "Apagado – habilitar para editar"},  // src/ui/ui_settings.cpp:287
{"Läuft", "En marcha"},  // src/ui/ui_settings.cpp:289
{"Läuft, aus in %lu min ohne Zugriff", "En marcha, se apaga en %lu min sin acceso"},  // src/ui/ui_settings.cpp:291
{"Webinterface (Editor)", "Interfaz web (editor)"},  // src/ui/ui_settings.cpp:298
{"Webinterface", "Interfaz web"},  // src/ui/ui_settings.cpp:299
{"Immer an", "Siempre activa"},  // src/ui/ui_settings.cpp:299
{"Nur bei Bedarf", "Solo cuando se necesite"},  // src/ui/ui_settings.cpp:299
{"Zugangspasswort", "Contraseña de acceso"},  // src/ui/ui_settings.cpp:303
{"festgelegt – antippen zum Zurücksetzen", "establecida – tocar para restablecer"},  // src/ui/ui_settings.cpp:303
{"noch nicht festgelegt (beim ersten Öffnen im Browser)", "aún no establecida (al abrirla por primera vez en el navegador)"},  // src/ui/ui_settings.cpp:303
{"Webinterface beenden", "Cerrar interfaz web"},  // src/ui/ui_settings.cpp:307
{"Webinterface freigeben", "Habilitar interfaz web"},  // src/ui/ui_settings.cpp:307
{"„Nur bei Bedarf“ spart internen Speicher: Der Editor ist erst nach „freigeben“ erreichbar und schaltet sich nach 15 Minuten ohne Zugriff wieder ab.", "«Solo cuando se necesite» ahorra memoria interna: el editor solo es accesible tras «habilitar» y se apaga tras 15 minutos sin acceso."},  // src/ui/ui_settings.cpp:311
{"Tailscale (Beta)", "Tailscale (beta)"},  // src/ui/ui_settings.cpp:318
{"Adresse im Tailnet", "Dirección en el tailnet"},  // src/ui/ui_settings.cpp:320
{"Neue Betriebsart ist gespeichert und gilt nach dem Neustart.", "El nuevo modo está guardado y se aplica tras el reinicio."},  // src/ui/ui_settings.cpp:357
{"Panel-WLAN", "Wi-Fi del panel"},  // src/ui/ui_settings.cpp:361
{" (folgt dem Heimnetz)", " (sigue al Wi-Fi de casa)"},  // src/ui/ui_settings.cpp:365
{"Name", "Nombre"},  // src/ui/ui_settings.cpp:366
{"Passwort", "Contraseña"},  // src/ui/ui_settings.cpp:367
{"Kanal", "Canal"},  // src/ui/ui_settings.cpp:368
{"Am SMHUB Nano unter Einstellungen > WLAN dieses Netz wählen (2,4 GHz). Der Editor ist dann unter http://192.168.4.1/ erreichbar, wenn dein Handy ebenfalls verbunden ist.", "En el SMHUB Nano elija esta red en Ajustes > Wi-Fi (2,4 GHz). El editor estará en http://192.168.4.1/ si su móvil también está conectado."},  // src/ui/ui_settings.cpp:370
{"Heimnetz", "Wi-Fi de casa"},  // src/ui/ui_settings.cpp:377
{"Netzwerke suchen", "Buscar redes"},  // src/ui/ui_settings.cpp:387
{"Verborgenes Netz", "Red oculta"},  // src/ui/ui_settings.cpp:388
{"nicht gesetzt", "sin definir"},  // src/ui/ui_settings.cpp:403
{"IP-Adresse oder Hostname des Brokers, z. B. 192.168.1.10 oder homeassistant.local", "Dirección IP o nombre del bróker, p. ej. 192.168.1.10 o homeassistant.local"},  // src/ui/ui_settings.cpp:417
{"Standard ist 1883.", "El valor por defecto es 1883."},  // src/ui/ui_settings.cpp:421
{"Leer lassen, wenn der Broker ohne Anmeldung arbeitet.", "Dejar vacío si el bróker funciona sin inicio de sesión."},  // src/ui/ui_settings.cpp:427
{"Unter diesem Topic meldet das Display seine Geräte an Home Assistant. Vorgabe: open-simple-ha.", ""},  // src/ui/ui_settings.cpp:436
{"Gespeichert – verbinde mit dem Broker …", "Guardado – conectando con el bróker …"},  // src/ui/ui_settings.cpp:465
{"MQTT-Broker", "Bróker MQTT"},  // src/ui/ui_settings.cpp:486
{"Der Broker von Home Assistant (Add-on „Mosquitto broker“). Darüber meldet das Display seine Zigbee-Geräte, die Display-Helligkeit und den Ton an Home Assistant. Kacheln aus Home Assistant brauchen kein MQTT.", ""},  // src/ui/ui_settings.cpp:486
{"MQTT verwenden", "Usar MQTT"},  // src/ui/ui_settings.cpp:494
{"MQTT ist aus: Home Assistant sieht die Zigbee-Geräte des Displays nicht. Kacheln aus Home Assistant laufen weiter.", ""},  // src/ui/ui_settings.cpp:505
{"Broker im Panel-WLAN automatisch finden", "Buscar bróker en el Wi-Fi del panel automáticamente"},  // src/ui/ui_settings.cpp:516
{"Speichern und verbinden", "Guardar y conectar"},  // src/ui/ui_settings.cpp:532
{"Display aus", "Pantalla apagada"},  // src/ui/ui_settings.cpp:558
{"Gerätename im Netzwerk", "Nombre del dispositivo en la red"},  // src/ui/ui_settings.cpp:585
{"Erreichbar als <name>.local. Erlaubt sind a–z, 0–9 und Bindestrich. Gilt nach einem Neustart.", "Accesible como <name>.local. Se permiten a–z, 0–9 y guion. Se aplica tras reiniciar."},  // src/ui/ui_settings.cpp:586
{"Wird nach dem nächsten Neustart übernommen.", "Se aplicará tras el próximo reinicio."},  // src/ui/ui_settings.cpp:600
{"Das Dashboard bleibt gedimmt sichtbar. Ein LCD kann bei dauerhaft gleichem Bild einen Abdruck behalten.", "El panel sigue visible atenuado. Una pantalla LCD puede quedar marcada si la imagen no cambia nunca."},  // src/ui/ui_settings.cpp:629
{"Bild schwarz, Beleuchtung aus. Schont das Display am meisten.", "Imagen negra, retroiluminación apagada. Lo que más protege la pantalla."},  // src/ui/ui_settings.cpp:630
{"Uhrzeit und Datum, gedimmt. Die Uhr springt jede Minute an eine neue Stelle.", "Hora y fecha, atenuadas. El reloj salta a otra posición cada minuto."},  // src/ui/ui_settings.cpp:631
{"Ein Abzeichen mit Uhrzeit hüpft über den Bildschirm und wechselt an jedem Rand die Farbe. Ein eigenes Logo lädst du im Browser-Editor hoch.", "Una insignia con la hora rebota por la pantalla y cambia de color en cada borde. Su propio logo se sube en el editor del navegador."},  // src/ui/ui_settings.cpp:632
{"Zwei Schläger spielen von selbst Ball gegeneinander, oben steht der Punktestand.", "Dos palas juegan solas a la pelota, arriba se ve el marcador."},  // src/ui/ui_settings.cpp:634
{"nicht gestellt", "sin ajustar"},  // src/ui/ui_settings.cpp:675
{"Diesen Tag gibt es in dem Monat nicht.", "Ese día no existe en ese mes."},  // src/ui/ui_settings.cpp:722
{"Uhrzeit gestellt.", "Hora ajustada."},  // src/ui/ui_settings.cpp:727
{"Datum und Uhrzeit", "Fecha y hora"},  // src/ui/ui_settings.cpp:755
{"Jan.", "ene."},  // src/ui/ui_settings.cpp:773
{"Feb.", "feb."},  // src/ui/ui_settings.cpp:773
{"Aug.", "ago."},  // src/ui/ui_settings.cpp:773
{"Sep.", "sep."},  // src/ui/ui_settings.cpp:773
{"Okt.", "oct."},  // src/ui/ui_settings.cpp:773
{"Nov.", "nov."},  // src/ui/ui_settings.cpp:773
{"Dez.", "dic."},  // src/ui/ui_settings.cpp:773
{"Anzeige", "Pantalla"},  // src/ui/ui_settings.cpp:801
{"Ruhezustand", "Reposo"},  // src/ui/ui_settings.cpp:807
{"Starten nach", "Empezar tras"},  // src/ui/ui_settings.cpp:811
{"Nie", "Nunca"},  // src/ui/ui_settings.cpp:811
{"30 Sekunden", "30 segundos"},  // src/ui/ui_settings.cpp:811
{"1 Minute", "1 minuto"},  // src/ui/ui_settings.cpp:811
{"2 Minuten", "2 minutos"},  // src/ui/ui_settings.cpp:811
{"5 Minuten", "5 minutos"},  // src/ui/ui_settings.cpp:811
{"10 Minuten", "10 minutos"},  // src/ui/ui_settings.cpp:811
{"30 Minuten", "30 minutos"},  // src/ui/ui_settings.cpp:811
{"Abdunkeln", "Atenuar"},  // src/ui/ui_settings.cpp:815
{"Schwarz", "Negro"},  // src/ui/ui_settings.cpp:815
{"Dunkle Uhr", "Reloj oscuro"},  // src/ui/ui_settings.cpp:815
{"Hüpfendes Logo", "Logo rebotando"},  // src/ui/ui_settings.cpp:815
{"Ball-Duell", "Duelo de pelota"},  // src/ui/ui_settings.cpp:815
{"Helligkeit im Ruhezustand", "Brillo en reposo"},  // src/ui/ui_settings.cpp:821
{"Helligkeit von Uhr und Logo", "Brillo del reloj y del logo"},  // src/ui/ui_settings.cpp:821
{"Eigenes Logo beim Abprallen umfärben", "Cambiar el color del logo propio al rebotar"},  // src/ui/ui_settings.cpp:829
{"Vorschau", "Vista previa"},  // src/ui/ui_settings.cpp:839
{"Uhrzeit", "Hora"},  // src/ui/ui_settings.cpp:841
{"Mit Internet stellt sich die Uhr selbst. Ohne Internet hier von Hand stellen – der Uhrenchip der Platine behält die Zeit auch ohne Strom.", "Con internet el reloj se ajusta solo. Sin internet, ajústelo aquí a mano – el reloj RTC de la placa conserva la hora sin corriente."},  // src/ui/ui_settings.cpp:846
{"Mit Internet stellt sich die Uhr selbst, ebenso beim Öffnen des Editors im Browser. Ohne beides hier von Hand stellen. Ohne Uhrenchip geht die Zeit nach einem Stromausfall verloren.", "Con internet el reloj se ajusta solo, también al abrir el editor en el navegador. Si no hay ninguno de los dos, ajústelo aquí a mano. Sin reloj RTC la hora se pierde tras un corte de corriente."},  // src/ui/ui_settings.cpp:848
{"Kopfleiste", ""},  // src/ui/ui_settings.cpp:854
{"Nur das Einstellungs-Symbol zeigen", ""},  // src/ui/ui_settings.cpp:855
{"Ohne Seitenreiter, Uhr und Statussymbole – Kacheln und Hintergrundbild reichen dann bis ganz nach oben. Zwischen den Seiten wechselst du durch Wischen; unten zeigen Punkte, auf welcher Seite du bist.", ""},  // src/ui/ui_settings.cpp:856
{"Netzwerkname", "Nombre de red"},  // src/ui/ui_settings.cpp:859
{"Gerät umbenennen", "Renombrar dispositivo"},  // src/ui/ui_settings.cpp:870
{"Name in Home Assistant: ", ""},  // src/ui/ui_settings.cpp:871
{". Der Name gilt nur für dieses Panel.", ". El nombre solo es válido para este panel."},  // src/ui/ui_settings.cpp:871
{"Zigbee-Gerät ", "Dispositivo Zigbee "},  // src/ui/ui_settings.cpp:876
{"Name gespeichert.", "Nombre guardado."},  // src/ui/ui_settings.cpp:888
{"nicht gestartet", "no iniciado"},  // src/ui/ui_settings.cpp:902
{"nicht gefunden – Modul gesteckt und aufgespielt?", "no encontrado – ¿módulo insertado y flasheado?"},  // src/ui/ui_settings.cpp:903
{"verbunden", "conectado"},  // src/ui/ui_settings.cpp:904
{" · Firmware ", " · Firmware "},  // src/ui/ui_settings.cpp:904
{"wird gebildet …", "formándose …"},  // src/ui/ui_settings.cpp:908
{"PAN 0x%04X · %s %d", "PAN 0x%04X · %s %d"},  // src/ui/ui_settings.cpp:910
{"geschlossen", "cerrado"},  // src/ui/ui_settings.cpp:914
{"offen, noch %d s", "abierto, quedan %d s"},  // src/ui/ui_settings.cpp:916
{"Noch keine Meldungen.", "Aún no hay mensajes."},  // src/ui/ui_settings.cpp:924
{"wird abgefragt …", "consultando …"},  // src/ui/ui_settings.cpp:927
{"noch keine Werte", "aún no hay valores"},  // src/ui/ui_settings.cpp:928
{"Ausgeschaltet – wirkt nach dem nächsten Neustart des Panels.", "Desactivado – surte efecto tras el próximo reinicio del panel."},  // src/ui/ui_settings.cpp:937
{"Anlernen beendet.", "Emparejamiento finalizado."},  // src/ui/ui_settings.cpp:943
{"Anlernen 3 Minuten offen – jetzt das Gerät in den Kopplungsmodus bringen.", "Emparejamiento abierto 3 minutos – ponga ahora el dispositivo en modo de emparejamiento."},  // src/ui/ui_settings.cpp:946
{"' && json.back() == '", "' && json.back() == '"},  // src/ui/ui_settings.cpp:968
{"Änderungen verwerfen?", "¿Descartar los cambios?"},  // src/ui/ui_settings.cpp:999
{"Die geänderten Einstellungen wurden noch nicht gespeichert.", "Los ajustes modificados aún no se han guardado."},  // src/ui/ui_settings.cpp:999
{"Verwerfen", "Descartar"},  // src/ui/ui_settings.cpp:999
{"Zigbee-Modul nicht verbunden.", "Módulo Zigbee no conectado."},  // src/ui/ui_settings.cpp:1015
{"Gesendet – das Gerät übernimmt die Einstellungen.", "Enviado – el dispositivo aplica los ajustes."},  // src/ui/ui_settings.cpp:1019
{"Name des Geräts", "Nombre del dispositivo"},  // src/ui/ui_settings.cpp:1033
{"z. B. „Bewegung Flur“ oder „Taster Bett“. Leer lassen = Modellname.", "p. ej. «Movimiento pasillo» o «Pulsador cama». Vacío = nombre del modelo."},  // src/ui/ui_settings.cpp:1034
{"Das Gerät ", "El dispositivo "},  // src/ui/ui_settings.cpp:1045
{" wird abgemeldet und vergessen. Zum erneuten Verwenden neu anlernen.", " se da de baja y se olvida. Para volver a usarlo, emparéjelo de nuevo."},  // src/ui/ui_settings.cpp:1045
{"Gerät entfernen?", "¿Quitar dispositivo?"},  // src/ui/ui_settings.cpp:1046
{"Entfernen", "Quitar"},  // src/ui/ui_settings.cpp:1046
{"Gerät entfernt.", "Dispositivo eliminado."},  // src/ui/ui_settings.cpp:1049
{"Wert von %g bis %g%s%s", "Valor de %g a %g%s%s"},  // src/ui/ui_settings.cpp:1067
{"Wert außerhalb des erlaubten Bereichs.", "Valor fuera del rango permitido."},  // src/ui/ui_settings.cpp:1078
{"Zurück zur Liste", "Volver a la lista"},  // src/ui/ui_settings.cpp:1116
{"Umbenennen", "Renombrar"},  // src/ui/ui_settings.cpp:1121
{"Aktuelle Werte", "Valores actuales"},  // src/ui/ui_settings.cpp:1123
{"Noch keine Werte – das Gerät meldet sich bei der nächsten Änderung.", "Aún no hay valores – el dispositivo informa en el próximo cambio."},  // src/ui/ui_settings.cpp:1126
{"Einstellungen", "Ajustes"},  // src/ui/ui_settings.cpp:1132
{"Werden vom Funkmodul geladen …", "Cargando desde el módulo de radio …"},  // src/ui/ui_settings.cpp:1135
{"Dieses Gerät hat keine Einstellungen.", "Este dispositivo no tiene ajustes."},  // src/ui/ui_settings.cpp:1137
{"Mit * markiert: geändert, noch nicht gespeichert.", "Marcado con *: cambiado, aún sin guardar."},  // src/ui/ui_settings.cpp:1159
{"Speichern", "Guardar"},  // src/ui/ui_settings.cpp:1164
{"Gerät entfernen", "Eliminar dispositivo"},  // src/ui/ui_settings.cpp:1166
{"Zigbee-Netz neu bilden?", "¿Formar de nuevo la red Zigbee?"},  // src/ui/ui_settings.cpp:1169
{"Alle Geräte verlieren die Verbindung und müssen neu angelernt werden. Nur bei Störungen nötig.", "Todos los dispositivos pierden la conexión y hay que emparejarlos de nuevo. Solo necesario en caso de fallos."},  // src/ui/ui_settings.cpp:1170
{"Neu bilden", "Formar de nuevo"},  // src/ui/ui_settings.cpp:1170
{"Netz wird neu gebildet …", "Formando la red de nuevo …"},  // src/ui/ui_settings.cpp:1173
{"Zigbee-Kanal wechseln?", ""},  // src/ui/ui_settings.cpp:1191
{"Das Modul fordert alle Geräte auf, mit umzuziehen. Geräte am Netz folgen meist sofort, Batteriegeräte erst beim nächsten Aufwachen – manche müssen neu angelernt werden.", ""},  // src/ui/ui_settings.cpp:1192
{"Wechseln", ""},  // src/ui/ui_settings.cpp:1194
{"Kanalwechsel angefordert – dauert etwa 15 Sekunden.", ""},  // src/ui/ui_settings.cpp:1196
{"Kanalmessung läuft – Ergebnis gleich unter „Meldungen des Moduls“.", ""},  // src/ui/ui_settings.cpp:1210
{"Empfang wird abgefragt – Ergebnis unter „Meldungen des Moduls“.", ""},  // src/ui/ui_settings.cpp:1214
{"Geräte werden neu eingerichtet.", ""},  // src/ui/ui_settings.cpp:1218
{"Zigbee-Modul neu starten?", ""},  // src/ui/ui_settings.cpp:1221
{"Netz und Geräte bleiben erhalten. Das Modul ist nach etwa 10 Sekunden wieder da.", ""},  // src/ui/ui_settings.cpp:1221
{"Neu starten", "Reiniciar"},  // src/ui/ui_settings.cpp:1222
{"Modul startet neu …", ""},  // src/ui/ui_settings.cpp:1224
{"Funk", "Radio"},  // src/ui/ui_settings.cpp:1230
{"Die Firmware des Zigbee-Moduls ist zu alt für diese Einstellungen – bitte das Modul aktualisieren.", ""},  // src/ui/ui_settings.cpp:1232
{"Zigbee und WLAN teilen sich das 2,4-GHz-Band. Neben WLAN-Kanal 1, 6 und 11 sind die Zigbee-Kanäle 15, 20 und 25 am ruhigsten. „Kanäle messen“ zeigt, wo es still ist.", ""},  // src/ui/ui_settings.cpp:1237
{"Sendeleistung", ""},  // src/ui/ui_settings.cpp:1242
{"20 dBm (voll)", ""},  // src/ui/ui_settings.cpp:1242
{"15 dBm", ""},  // src/ui/ui_settings.cpp:1242
{"10 dBm", ""},  // src/ui/ui_settings.cpp:1242
{"5 dBm", ""},  // src/ui/ui_settings.cpp:1242
{"0 dBm", ""},  // src/ui/ui_settings.cpp:1242
{"-10 dBm", ""},  // src/ui/ui_settings.cpp:1242
{"-24 dBm (kleinste)", ""},  // src/ui/ui_settings.cpp:1242
{"Messwerte abfragen", ""},  // src/ui/ui_settings.cpp:1246
{"alle 30 s", ""},  // src/ui/ui_settings.cpp:1246
{"jede Minute", ""},  // src/ui/ui_settings.cpp:1246
{"alle 2 min", ""},  // src/ui/ui_settings.cpp:1246
{"alle 5 min", ""},  // src/ui/ui_settings.cpp:1246
{"alle 10 min", ""},  // src/ui/ui_settings.cpp:1246
{"Fragt Leistung, Spannung und Zähler ab, wenn ein Gerät sie nicht von selbst meldet. Bei schwachem Empfang seltener oder aus – jede Abfrage belegt den Funk.", ""},  // src/ui/ui_settings.cpp:1247
{"Sendefehler / Netzfehler / nicht erreichbar", ""},  // src/ui/ui_settings.cpp:1250
{"Kanäle messen", ""},  // src/ui/ui_settings.cpp:1252
{"Empfang prüfen", ""},  // src/ui/ui_settings.cpp:1253
{"Geräte neu einrichten", ""},  // src/ui/ui_settings.cpp:1255
{"Modul neu starten", ""},  // src/ui/ui_settings.cpp:1256
{"Zigbee", "Zigbee"},  // src/ui/ui_settings.cpp:1270
{"Zigbee-Geräte (Lampen, Steckdosen, Sensoren) direkt am Display – über das Funkmodul ESP32-H2 im Steckplatz auf der Rückseite. Home Assistant sieht sie über MQTT.", ""},  // src/ui/ui_settings.cpp:1270
{"Zigbee-Modul", "Módulo Zigbee"},  // src/ui/ui_settings.cpp:1279
{"Funkmodul im Steckplatz verwenden", "Usar el módulo de radio de la ranura"},  // src/ui/ui_settings.cpp:1280
{"Funkmodul", "Módulo de radio"},  // src/ui/ui_settings.cpp:1290
{"Modul", "Módulo"},  // src/ui/ui_settings.cpp:1292
{"Zigbee-Netz", "Red Zigbee"},  // src/ui/ui_settings.cpp:1293
{"Anlernen", "Emparejar"},  // src/ui/ui_settings.cpp:1294
{"Anlernen beenden", "Finalizar emparejamiento"},  // src/ui/ui_settings.cpp:1297
{"Gerät anlernen", "Emparejar dispositivo"},  // src/ui/ui_settings.cpp:1297
{"„Gerät anlernen“ öffnet das Netz für 3 Minuten. Dann das Gerät in den Kopplungsmodus bringen (meist Taste lange drücken oder Lampe mehrmals aus- und einschalten). Das Modul fragt neue Geräte selbst ab und richtet die Meldungen ein.", "«Emparejar dispositivo» abre la red durante 3 minutos. Luego ponga el dispositivo en modo de emparejamiento (normalmente mantener pulsada la tecla o apagar y encender la lámpara varias veces). El módulo consulta los dispositivos nuevos y configura los avisos."},  // src/ui/ui_settings.cpp:1300
{"Noch keine Geräte angelernt.", "Aún no hay dispositivos emparejados."},  // src/ui/ui_settings.cpp:1312
{"Ohne Funkmodul keine Geräte.", "Sin módulo de radio no hay dispositivos."},  // src/ui/ui_settings.cpp:1312
{"Gerät antippen: Werte, Einstellungen, Name, Entfernen.", "Toque un dispositivo: valores, ajustes, nombre, eliminar."},  // src/ui/ui_settings.cpp:1323
{"Meldungen des Moduls", "Mensajes del módulo"},  // src/ui/ui_settings.cpp:1328
{"Netz neu bilden", "Formar de nuevo la red"},  // src/ui/ui_settings.cpp:1334
{"Firmware", "Firmware"},  // src/ui/ui_settings.cpp:1375
{"IP-Adresse", "Dirección IP"},  // src/ui/ui_settings.cpp:1375
{"WLAN-Signal", "Señal Wi-Fi"},  // src/ui/ui_settings.cpp:1375
{"Geräteliste", "Lista de dispositivos"},  // src/ui/ui_settings.cpp:1375
{"Touch", "Táctil"},  // src/ui/ui_settings.cpp:1376
{"Akku", "Batería"},  // src/ui/ui_settings.cpp:1376
{"Freier Speicher", "Memoria libre"},  // src/ui/ui_settings.cpp:1376
{"Laufzeit", "Tiempo activo"},  // src/ui/ui_settings.cpp:1376
{"Aus – zum Einschalten antippen. Ab Werk aus.", "Apagado – tocar para encender. Apagado de fábrica."},  // src/ui/ui_settings.cpp:1383
{"Schreibt auf die SD-Karte: ", "Escribe en la tarjeta SD: "},  // src/ui/ui_settings.cpp:1384
{"An – SD-Karte wird eingebunden …", "Encendido – montando la tarjeta SD …"},  // src/ui/ui_settings.cpp:1385
{"An – keine SD-Karte, nur die letzten 64 KB im Arbeitsspeicher (im Editor unter Info ansehen).", "Encendido – sin tarjeta SD, solo los últimos 64 KB en la memoria de trabajo (ver en el editor en Info)."},  // src/ui/ui_settings.cpp:1386
{"Debug-Log läuft – alle Meldungen werden mitgeschrieben.", "Registro de depuración activo – se registran todos los mensajes."},  // src/ui/ui_settings.cpp:1392
{"Debug-Log ist aus.", "El registro de depuración está apagado."},  // src/ui/ui_settings.cpp:1392
{"aus (einschalten im Editor unter Netzwerk)", "apagado (activar en el editor en Red)"},  // src/ui/ui_settings.cpp:1401
{"nicht bereit", ""},  // src/ui/ui_settings.cpp:1410
{" – passend wäre ", ""},  // src/ui/ui_settings.cpp:1411
{" (passend)", ""},  // src/ui/ui_settings.cpp:1411
{" – Update läuft …", ""},  // src/ui/ui_settings.cpp:1412
{"oder http://%s.local/", "o http://%s.local/"},  // src/ui/ui_settings.cpp:1422
{"nicht verbunden", "no conectado"},  // src/ui/ui_settings.cpp:1426
{" (Bridge offline)", " (Bridge offline)"},  // src/ui/ui_settings.cpp:1430
{"Zustände werden neu abgefragt.", "Se vuelven a consultar los estados."},  // src/ui/ui_settings.cpp:1451
{"Panel neu starten?", "¿Reiniciar el panel?"},  // src/ui/ui_settings.cpp:1455
{"Das dauert etwa zehn Sekunden.", "Tarda unos diez segundos."},  // src/ui/ui_settings.cpp:1455
{"Funkmodul-Update läuft – bitte warten, das Panel startet danach neu.", ""},  // src/ui/ui_settings.cpp:1466
{"Funkmodul aktualisieren?", ""},  // src/ui/ui_settings.cpp:1469
{"Lädt die passende Firmware aus dem Internet und schreibt sie in den Funkchip (etwa eine Minute). Danach startet das Panel neu.", ""},  // src/ui/ui_settings.cpp:1470
{"Aktualisieren", ""},  // src/ui/ui_settings.cpp:1471
{"Funkmodul aus SD-Datei aktualisieren?", ""},  // src/ui/ui_settings.cpp:1474
{"Schreibt die Datei c6.bin von der SD-Karte in den Funkchip. Danach startet das Panel neu.", ""},  // src/ui/ui_settings.cpp:1474
{"Info", "Info"},  // src/ui/ui_settings.cpp:1480
{"Layout-Editor im Browser", "Editor de diseño en el navegador"},  // src/ui/ui_settings.cpp:1487
{"Zustände neu abfragen", "Volver a consultar estados"},  // src/ui/ui_settings.cpp:1496
{"Funkmodul (ESP32-C6)", ""},  // src/ui/ui_settings.cpp:1499
{"Firmware im Funkchip", ""},  // src/ui/ui_settings.cpp:1502
{"Funkmodul aktualisieren", ""},  // src/ui/ui_settings.cpp:1506
{"Aus SD-Datei c6.bin", ""},  // src/ui/ui_settings.cpp:1507
{"Der Funkchip für WLAN und Bluetooth hat eine eigene Firmware. Passt sie nicht zur Panel-Firmware, lädt das Panel die richtige aus dem Internet und schreibt sie selbst – nur auf Knopfdruck, danach Neustart.", ""},  // src/ui/ui_settings.cpp:1509
{"Fehlersuche (Debug-Log)", "Diagnóstico (registro de depuración)"},  // src/ui/ui_settings.cpp:1517
{"Debug-Log auf die SD-Karte schreiben", "Escribir el registro de depuración en la tarjeta SD"},  // src/ui/ui_settings.cpp:1522
{"Alle Meldungen mit Uhrzeit, alle 60 s Speicher, WLAN und Verbindungen. Dateien je bis 1 MB, die letzten 10. Ansehen und herunterladen im Editor unter Einstellungen → Info.", "Todos los mensajes con hora, cada 60 s memoria, WiFi y conexiones. Archivos de hasta 1 MB cada uno, los 10 últimos. Ver y descargar en el editor en Ajustes → Info."},  // src/ui/ui_settings.cpp:1533
{"Projekt auf GitHub", "Proyecto en GitHub"},  // src/ui/ui_settings.cpp:1542
{"Unterstütze das Projekt", "Apoya el proyecto"},  // src/ui/ui_settings.cpp:1543
{"Gefällt dir das Panel? Über eine kleine Spende freue ich mich:", "¿Te gusta el panel? Me alegraría una pequeña donación:"},  // src/ui/ui_settings.cpp:1550
{"Sicherung läuft …", "Copia de seguridad en curso …"},  // src/ui/ui_settings.cpp:1585
{"Sicherung liegt auf der SD-Karte.", "La copia de seguridad está en la tarjeta SD."},  // src/ui/ui_settings.cpp:1588
{"Diese Sicherung ist unvollständig.", "Esta copia de seguridad está incompleta."},  // src/ui/ui_settings.cpp:1598
{"Layout, Einstellungen und Hintergründe werden durch den Stand vom ", "El diseño, los ajustes y los fondos se sustituyen por el estado del"},  // src/ui/ui_settings.cpp:1602
{" ersetzt. Danach startet das Panel neu.", ". Después el panel se reinicia."},  // src/ui/ui_settings.cpp:1603
{"Sicherung einspielen?", "¿Restaurar copia de seguridad?"},  // src/ui/ui_settings.cpp:1604
{"Einspielen", "Restaurar"},  // src/ui/ui_settings.cpp:1604
{"Sicherung wird eingespielt …", "Restaurando copia de seguridad …"},  // src/ui/ui_settings.cpp:1605
{"Die Sicherung vom ", "La copia de seguridad del"},  // src/ui/ui_settings.cpp:1622
{" wird von der SD-Karte entfernt.", " se borrará de la tarjeta SD."},  // src/ui/ui_settings.cpp:1622
{"Sicherung löschen?", "¿Borrar copia de seguridad?"},  // src/ui/ui_settings.cpp:1623
{"Löschen", "Borrar"},  // src/ui/ui_settings.cpp:1623
{"Sicherung", "Copia de seguridad"},  // src/ui/ui_settings.cpp:1631
{"Sichert Layout, Namen, Einstellungen, Logo und Hintergründe auf die microSD-Karte. Achtung: WLAN- und MQTT-Passwörter stehen dort lesbar.", ""},  // src/ui/ui_settings.cpp:1632
{"SD-Karte", "Tarjeta SD"},  // src/ui/ui_settings.cpp:1636
{"Karte (FAT32 oder exFAT) einstecken und das Panel neu starten.", "Inserte una tarjeta (FAT32 o exFAT) y reinicie el panel."},  // src/ui/ui_settings.cpp:1637
{" frei von ", " libres de"},  // src/ui/ui_settings.cpp:1643
{"Jetzt sichern", "Hacer copia ahora"},  // src/ui/ui_settings.cpp:1646
{"Tippen zum Einspielen", "Toque para restaurar"},  // src/ui/ui_settings.cpp:1648
{"Noch keine Sicherung auf der Karte.", "Aún no hay ninguna copia en la tarjeta."},  // src/ui/ui_settings.cpp:1652
{"%d Hintergrund", "%d fondo"},  // src/ui/ui_settings.cpp:1658
{"%d Hintergründe", "%d fondos"},  // src/ui/ui_settings.cpp:1658
{"unvollständig", "incompleta"},  // src/ui/ui_settings.cpp:1659
{" · Home Assistant ", ""},  // src/ui/ui_settings.cpp:1702
{"Adresse von Home Assistant", ""},  // src/ui/ui_settings.cpp:1715
{"z. B. http://192.168.1.10:8123 oder homeassistant.local", ""},  // src/ui/ui_settings.cpp:1716
{"Zugangs-Token", ""},  // src/ui/ui_settings.cpp:1732
{"Langlebiges Zugangs-Token aus Home Assistant (dein Name unten links → Sicherheit). Das Token ist sehr lang – bequemer fügst du es im Editor im Browser ein. Leer lassen = unverändert.", ""},  // src/ui/ui_settings.cpp:1733
{"Token löschen?", ""},  // src/ui/ui_settings.cpp:1750
{"Das Display trennt die Verbindung zu Home Assistant.", ""},  // src/ui/ui_settings.cpp:1750
{"hört zu", ""},  // src/ui/ui_settings.cpp:1760
{"denkt nach", ""},  // src/ui/ui_settings.cpp:1760
{" · %s %d\xE2\x80\xAF%%", ""},  // src/ui/ui_settings.cpp:1767
{"Pegel", ""},  // src/ui/ui_settings.cpp:1767
{"Standard", ""},  // src/ui/ui_settings.cpp:1812
{"Sprachassistent (Beta)", ""},  // src/ui/ui_settings.cpp:1826
{"Sprachassistent von Home Assistant verwenden", ""},  // src/ui/ui_settings.cpp:1827
{"Das Display hört über sein Mikrofon zu und schickt deine Frage an den Assistenten von Home Assistant. Dort müssen Spracherkennung und – für die gesprochene Antwort – Sprachausgabe eingerichtet sein.", ""},  // src/ui/ui_settings.cpp:1828
{"Weg zu Home Assistant", ""},  // src/ui/ui_settings.cpp:1831
{"Über das Zugangs-Token", ""},  // src/ui/ui_settings.cpp:1831
{"Als ESPHome-Sprach-Satellit", ""},  // src/ui/ui_settings.cpp:1831
{"Aufweckwort", ""},  // src/ui/ui_settings.cpp:1832
{"Am Display", ""},  // src/ui/ui_settings.cpp:1832
{"Aus Home Assistant", ""},  // src/ui/ui_settings.cpp:1832
{"Wort am Display", ""},  // src/ui/ui_settings.cpp:1836
{"Das Display sendet dafür laufend den Mikrofon-Ton an Home Assistant (braucht dort openWakeWord).", ""},  // src/ui/ui_settings.cpp:1838
{"Mikrofon-Verstärkung", ""},  // src/ui/ui_settings.cpp:1840
{"Beim normalen Sprechen sollte der Pegel etwa 30–70 % zeigen. Bleibt er bei 100 %, ist die Verstärkung zu hoch.", ""},  // src/ui/ui_settings.cpp:1842
{"Aufweckwort – Strenge", ""},  // src/ui/ui_settings.cpp:1844
{"Springt der Assistent von selbst an (Fernseher, Gespräche), höher stellen. Reagiert er auf das Wort nicht mehr, niedriger.", ""},  // src/ui/ui_settings.cpp:1846
{"Antwort vorlesen", ""},  // src/ui/ui_settings.cpp:1849
{"Stand", "Estado"},  // src/ui/ui_settings.cpp:1851
{"Jetzt zuhören", ""},  // src/ui/ui_settings.cpp:1853
{"ESPHome-Schnittstelle (Beta)", ""},  // src/ui/ui_settings.cpp:1869
{"Als ESPHome-Gerät in Home Assistant erscheinen", ""},  // src/ui/ui_settings.cpp:1870
{"Das Display taucht dann in Home Assistant unter Geräte & Dienste als ESPHome-Gerät auf (Port 6053, ohne Schlüssel) und bringt einen Media Player für Musik und Ansagen mit – und den Sprach-Satelliten, wenn der Sprachassistent oben auf „ESPHome“ steht.", ""},  // src/ui/ui_settings.cpp:1871
{"Das Display holt sich die Geräte direkt aus Home Assistant – ohne Integration. Du brauchst die Adresse von Home Assistant und ein langlebiges Zugangs-Token. Die Kacheln legst du im Editor im Browser an.", ""},  // src/ui/ui_settings.cpp:1881
{"Mit Home Assistant verbinden", ""},  // src/ui/ui_settings.cpp:1885
{"Token löschen", ""},  // src/ui/ui_settings.cpp:1892
{"Ton", ""},  // src/ui/ui_settings.cpp:1929
{"Das Display spielt Töne und Ansagen über den Lautsprecher-Anschluss. Home Assistant spielt sie über die Benachrichtigung „Ton“ dieses Displays ab (dafür muss MQTT eingerichtet sein) oder über den Media Player der ESPHome-Schnittstelle. Beta – noch nicht mit Lautsprecher getestet.", ""},  // src/ui/ui_settings.cpp:1929
{"Ton einschalten", ""},  // src/ui/ui_settings.cpp:1933
{"Lautstärke Musik", ""},  // src/ui/ui_settings.cpp:1935
{"Lautstärke Hinweistöne", ""},  // src/ui/ui_settings.cpp:1937
{"Hinweistöne", ""},  // src/ui/ui_settings.cpp:1939
{"Gong", ""},  // src/ui/ui_settings.cpp:1941
{"Piepton", ""},  // src/ui/ui_settings.cpp:1942
{"Regel „%s“ ausgeführt", "Regla «%s» ejecutada"},  // src/ui/ui_settings.cpp:1961
{"Regeln", "Reglas"},  // src/ui/ui_settings.cpp:1967
{"Automatisch schalten, direkt am Display: wenn etwas passiert (Taster, Bewegungsmelder, Kachel, Uhrzeit), und falls eine Bedingung stimmt, dann Aktionen ausführen. Läuft auch, wenn Home Assistant nicht erreichbar ist. Angelegt und bearbeitet werden Regeln im Editor im Browser (Knopf „Regeln“).", ""},  // src/ui/ui_settings.cpp:1967
{"Noch keine Regel angelegt.", "Aún no hay ninguna regla."},  // src/ui/ui_settings.cpp:1971
{"Pfeil: Regel sofort ausführen (ohne Auslöser und Bedingung). Schalter: Regel an/aus.", "Flecha: ejecutar la regla ahora (sin disparador ni condición). Interruptor: regla activada/desactivada."},  // src/ui/ui_settings.cpp:1998
{"IP-Adresse ", "Dirección IP"},  // src/ui/ui_settings.cpp:2167
{"Panel-WLAN 192.168.4.1", "Wi-Fi del panel 192.168.4.1"},  // src/ui/ui_settings.cpp:2168
{"Antippen zum Abbrechen", ""},  // src/ui/ui_voice.cpp:61
{"Ich höre …", ""},  // src/ui/ui_voice.cpp:86
{"Einen Moment …", ""},  // src/ui/ui_voice.cpp:86
{"Das hat nicht geklappt", ""},  // src/ui/ui_voice.cpp:87
// --- nicht mehr im Quelltext gefunden ---
{"Alde Compact 3020", "Alde Compact 3020"},
{"Alde Compact 3030", "Alde Compact 3030"},
{"Alde Compact 3030 Plus", "Alde Compact 3030 Plus"},
{"LIN-Pins nicht eingestellt", "Pines LIN no configurados"},
{"Keine Antwort vom Alde-Kessel (LIN)", "Sin respuesta de la caldera Alde (LIN)"},
{"Störung am Alde-Kessel", "Avería en la caldera Alde"},
{"Befehl wird übertragen …", "Enviando orden …"},
{"Musik", "Música"},
{"-Wunused-function", "-Wunused-function"},
{"Super B", "Super B"},
{"Power Quarry / Shentec", "Power Quarry / Shentec"},
{"Renogy", "Renogy"},
{"Renogy Pro", "Renogy Pro"},
{"Renogy BT-1/BT-2", "Renogy BT-1/BT-2"},
{"Renogy Laderegler", "Regulador de carga Renogy"},
{"Renogy DC-DC-Lader", "Cargador DC-DC Renogy"},
{"Renogy Wechselrichter", "Inversor Renogy"},
{"Renogy Smart Shunt", "Renogy Smart Shunt"},
{"Bluetti", "Bluetti"},
{"Allpowers", "Allpowers"},
{"Anker SOLIX", "Anker SOLIX"},
{"Anker SOLIX C300", "Anker SOLIX C300"},
{"Anker SOLIX Gen 2", "Anker SOLIX Gen 2"},
{"Anker SOLIX F3800", "Anker SOLIX F3800"},
{"EcoFlow Delta 2/River 2", "EcoFlow Delta 2/River 2"},
{"EcoFlow River 3/Delta 3", "EcoFlow River 3/Delta 3"},
{"Eco-Worthy", "Eco-Worthy"},
{"ANT", "ANT"},
{"Vatrer", "Vatrer"},
{"JBD", "JBD"},
{"JK-BMS", "JK-BMS"},
{"LiTime", "LiTime"},
{"SuperSense Tankmodul", "Módulo de depósito SuperSense"},
{"Ruuvi", "Ruuvi"},
{"SwitchBot Meter", "SwitchBot Meter"},
{"Simarine STRx", "Simarine STRx"},
{"BTHome", "BTHome"},
{"Dieselheizung", "Calefactor diésel"},
{"Kühlbox", "Nevera portátil"},
{"SuperB", "SuperB"},
{"super b", "super b"},
{"Warte …", "Esperando …"},
{"lesen ", "leer "},
{"schreiben ", "escribir "},
{"ohne-Antw ", "sin-resp "},
{"notify ", "notify "},
{"Super B Epsilon V2", "Super B Epsilon V2"},
{"Super B ", "Super B "},
{" – Schreiben abgelehnt", " – escritura rechazada"},
{" – nichts empfangen", " – no se recibió nada"},
{" – empfangen %u B:", " – recibido %u B:"},
{"Anmeldung abgelehnt – dieser Akku wird noch nicht unterstuetzt", "Inicio de sesión rechazado – esta batería aún no es compatible"},
{" (MAC umgedreht)", " (MAC invertida)"},
{"Passwort abgelehnt – bitte neu eintragen", "Contraseña rechazada – introdúzcala de nuevo"},
{"Das Passwort muss 6 Zeichen haben", "La contraseña debe tener 6 caracteres"},
{"mit-Antw", "con-resp"},
{"JBD, Variante FFF0", "JBD, variante FFF0"},
{"JBD, Variante FFE0", "JBD, variante FFE0"},
{"Dieselheizung FFE0", "Calefactor diésel FFE0"},
{"Dieselheizung FFE0/FFE2", "Calefactor diésel FFE0/FFE2"},
{"Dieselheizung FFF0", "Calefactor diésel FFF0"},
{"Verbindung getrennt", "Conexión cerrada"},
{"Kopplung abgelehnt – braucht der Akku eine PIN?", "Emparejamiento rechazado – ¿necesita la batería un PIN?"},
{"Akku verlangt eine Kopplungs-PIN – bitte eintragen", "La batería pide un PIN de emparejamiento – introdúzcalo"},
{"vom Bluetooth-Stack abgelehnt", "rechazado por la pila Bluetooth"},
{"Unbekannte Protokollversion ", "Versión de protocolo desconocida "},
{"Unverschluesselt, obwohl ein Schluessel eingetragen ist – Paket verworfen", "Sin cifrar aunque hay una clave introducida – paquete descartado"},
{"Verschluesselt – Schluessel aus der Simarine-App (32 Zeichen) als PIN / Passwort eintragen", "Cifrado – introduzca la clave de la app Simarine (32 caracteres) como PIN / contraseña"},
{"Warte auf Geraetedaten …", "Esperando datos del dispositivo …"},
{"Schluessel passt nicht", "La clave no coincide"},
{"Kein gueltiger Fuellstand", "Nivel de llenado no válido"},
{"Fenster offen", "Ventana abierta"},
{"Fenster zu", "Ventana cerrada"},
{"Tür offen", "Puerta abierta"},
{"Tür zu", "Puerta cerrada"},
{"keine Bewegung", "sin movimiento"},
{"Nässe!", "¡Humedad!"},
{"Rauch!", "¡Humo!"},
{"CO!", "¡CO!"},
{"Gas!", "¡Gas!"},
{"Batterie schwach", "Batería baja"},
{"Manipulation", "Manipulación"},
{"Erschütterung", "Vibración"},
{"Taster: kurz", "Pulsador: corto"},
{"Taster: doppelt", "Pulsador: doble"},
{"Taster: dreifach", "Pulsador: triple"},
{"Taster: lang", "Pulsador: largo"},
{"Taster: sehr lang", "Pulsador: muy largo"},
{"Taster: lang doppelt", "Pulsador: largo doble"},
{"Taster: lang dreifach", "Pulsador: largo triple"},
{"Kein BTHome v2", "No es BTHome v2"},
{"Verschluesselt – Schluessel (32 Zeichen) als PIN / Passwort eintragen", "Cifrado – introduzca la clave (32 caracteres) como PIN / contraseña"},
{"Gefunden: %s \"%s\" %d dBm, %s%s%s", "Encontrado: %s \"%s\" %d dBm, %s%s%s"},
{" (Super-B-Dienst)", " (servicio Super B)"},
{" ASCII", " ASCII"},
{" binaer", " binario"},
{"Verbinde …", "Conectando …"},
{"nicht loeschbar", "no se puede borrar"},
{"Verbinde %s …%s", "Conectando %s …%s"},
{" (gekoppelt)", " (emparejado)"},
{"Nicht erreichbar – Akku in Reichweite? App geschlossen?", "No accesible – ¿batería al alcance? ¿App cerrada?"},
{" – PIN falsch?", " – ¿PIN incorrecto?"},
{"Kopplung abgelehnt – PIN pruefen", "Emparejamiento rechazado – compruebe el PIN"},
{"Kopplung fehlgeschlagen", "Error de emparejamiento"},
{"Verbunden, aber keine Werte – siehe Protokoll", "Conectado, pero sin valores – ver registro"},
{"Verbunden, warte auf Werte …", "Conectado, esperando valores …"},
{"Renogy ", "Renogy "},
{", Modell ", ", modelo "},
{"Dieselheizung: %s", "Calefactor diésel: %s"},
{"Bitte an der Kühlbox die Settings-Taste drücken …", "Pulse la tecla Settings de la nevera …"},
{"Kuehlbox: gekoppelt (Bind %u)", "Nevera: emparejada (Bind %u)"},
{"Super B: Anfrage nicht gesendet", "Super B: petición no enviada"},
{"SuperSense: Init nicht bestaetigt", "SuperSense: inicialización no confirmada"},
{"Fuellstand: ", "Nivel: "},
{" Byte ", " byte "},
{"keine Verbindung", "sin conexión"},
{"Akku verlangt vermutlich ein Passwort (wie in der App) – bitte als PIN eintragen", "La batería probablemente pide una contraseña (como en la app) – introdúzcala como PIN"},
{"Bluetti ", "Bluetti "},
{"EcoFlow-Seriennummer fehlt – bitte ueber die Suche neu hinzufuegen", "Falta el número de serie de EcoFlow – añádala de nuevo mediante la búsqueda"},
{"EcoFlow-Benutzer-ID fehlt – im Editor (Power Stations) anmelden", "Falta el ID de usuario de EcoFlow – inicie sesión en el editor (Power Stations)"},
{"~11014642E00201FD35\r", "~11014642E00201FD35\r"},
{"Warte auf Werte … (Broadcast in der Simarine-App an? App getrennt?)", "Esperando valores … (¿difusión activada en la app Simarine? ¿App desconectada?)"},
{"Warte auf Werte …", "Esperando valores …"},
{"Keine Werte – Sensor in Reichweite?", "Sin valores – ¿sensor al alcance?"},
{"Suche gestartet (60 s)", "Búsqueda iniciada (60 s)"},
{"Ungültige Adresse", "Dirección no válida"},
{"Dieses Gerät ist schon eingerichtet", "Este dispositivo ya está configurado"},
{"Kein Platz mehr – es sind schon so viele Bluetooth-Geräte eingerichtet, wie möglich sind", "No queda espacio – ya están configurados todos los dispositivos Bluetooth posibles"},
{"EcoFlow bitte über „Power Stations suchen“ hinzufügen (Seriennummer nötig)", "Añada EcoFlow mediante «Buscar Power Stations» (se necesita el número de serie)"},
{"Eingerichtet: %s \"%s\"", "Configurado: %s \"%s\""},
{"E-Mail und Passwort eingeben", "Introduzca correo y contraseña"},
{"Anmeldung läuft schon", "El inicio de sesión ya está en curso"},
{"Melde an …", "Registrando …"},
{"Zu wenig Speicher für die Anmeldung", "Memoria insuficiente para iniciar sesión"},
{"EcoFlow ist in dieser Firmware nicht eingebaut", "EcoFlow no está incluido en este firmware"},
{"AC", "AC"},
{"DC", "DC"},
{"Stufe", "Nivel"},
{"Soll-°C", "°C obj."},
{"rein ", "entrada "},
{"raus ", "salida "},
{" ppm", " ppm"},
{"Fehler E", "Error E"},
{"an", "encendido"},
{"aus", "apagado"},
{"Stufe ", "Nivel "},
{"Soll ", "Objetivo "},
{"kein Tanksensor angeschlossen", "no hay sensor de depósito conectado"},
{" mV", " mV"},
{" (max)", " (máx)"},
{" (min)", " (mín)"},
{"Zelle ", "Celda "},
{"Wh", "Wh"},
{"Selbsttest", "Autotest"},
{"Zündung", "Encendido"},
{"kühlt ab", "enfriando"},
{"lüftet", "ventilando"},
{"Betrieb", "Funcionamiento"},
{"Solltemperatur", "Temperatura objetivo"},
{"Innenraum", "Interior"},
{"Brennkammer", "Cámara de combustión"},
{"Spannung", "Tensión"},
{"CO", "CO"},
{" rechts", " derecha"},
{" links", " izquierda"},
{"Innen", "Interior"},
{"Soll", "Objetivo"},
{"Max", "Máx"},
{"Temperatur", "Temperatura"},
{"Luftfeuchte", "Humedad"},
{"Luftdruck", "Presión atmosférica"},
{"CO2", "CO2"},
{"Feinstaub PM2,5", "Partículas PM2,5"},
{"Tank 1", "Depósito 1"},
{"Tank 2", "Depósito 2"},
{"Tank 3", "Depósito 3"},
{"Tank 4", "Depósito 4"},
{"Frischwasser", "Agua limpia"},
{"Grauwasser", "Aguas grises"},
{"Schwarzwasser", "Aguas negras"},
{"Kraftstoff", "Combustible"},
{"Inhalt", "Contenido"},
{"Tankart", "Tipo de depósito"},
{"verschluesselt", "cifrado"},
{"Tanks", "Depósitos"},
{"Ladephase", "Fase de carga"},
{"Heute", "Hoy"},
{"Last", "Carga"},
{"Ladestrom", "Corriente de carga"},
{"Eingang", "Entrada"},
{"Leistung", "Potencia"},
{"Ausgang", "Salida"},
{"Hz", "Hz"},
{"Ladezustand", "Estado de carga"},
{"AC-Ausgang", "Salida AC"},
{"DC-Ausgang", "Salida DC"},
{"AC-Eingang", "Entrada AC"},
{"DC-Eingang", "Entrada DC"},
{"Restzeit", "Tiempo restante"},
{"Strom", "Corriente"},
{"Starter", "Arranque"},
{"lädt", "cargando"},
{"Zyklen", "Ciclos"},
{"Gesundheit", "Salud"},
{"Kapazität", "Capacidad"},
{" Ah", " Ah"},
{"Zellen", "Celdas"},
{"0x%lX", "0x%lX"},
{"Alarmcode", "Código de alarma"},
{"entlädt", "descargando"},
{"Ruhe", "reposo"},
{", niedrig", ", bajo"},
{", Laden aus", ", carga desactivada"},
{", Entladen aus", ", descarga desactivada"},
{"in Ordnung", "correcto"},
{"CST816T (ID %02X, FW %u)", "CST816T (ID %02X, FW %u)"},
{"Touch %s %d,%d", "Touch %s %d,%d"},
{"  %d,%d", "  %d,%d"},
{"CST816T (I2C 0x15)", "CST816T (I2C 0x15)"},
{"Verbunden, warte auf Daten …", "Conectado, esperando datos …"},
{"Netz/TCP, errno %d", "Red/TCP, errno %d"},
{"vom GX abgelehnt (%d)", "rechazado por el GX (%d)"},
{"MQTT-Fehler %d", "Error MQTT %d"},
{"Zugang abgelehnt – Passwort prüfen", "Acceso denegado – revisa la contraseña"},
{"GX %s nicht erreichbar – MQTT am GX eingeschaltet?", "GX %s no accesible – ¿MQTT activado en el GX?"},
{"Verbunden, warte auf die Portal-ID des GX …", "Conectado, esperando el ID de portal del GX …"},
{"Cerbo GX ", "Cerbo GX "},
{"Ladegerät", "Cargador"},
{"Wechselrichter", "Inversor"},
{"DC-System", "Sistema CC"},
{"Solarregler", "Regulador solar"},
{"Lichtmaschinenregler", "Regulador de alternador"},
{"DC-DC-Lader", "Cargador DC-DC"},
{"{\"value\": ", "{\"value\": "},
{"Livewell", "Vivero"},
{"Öl", "Aceite"},
{"Benzin", "Gasolina"},
{"Diesel", "Diésel"},
{"Flüssiggas", "GLP"},
{"LNG", "GNL"},
{"Hydrauliköl", "Aceite hidráulico"},
{"Rohwasser", "Agua bruta"},
{"Tank", "Depósito"},
{"Kühlschrank", "Nevera"},
{"Raum", "Habitáculo"},
{"Außen", "Exterior"},
{"Warmwasser", "Agua caliente"},
{"Gefrierfach", "Congelador"},
{"Tür", "Puerta"},
{"Bilgepumpe", "Bomba de achique"},
{"Bilgealarm", "Alarma de sentina"},
{"Einbruchalarm", "Alarma antirrobo"},
{"Rauchmelder", "Detector de humo"},
{"Feueralarm", "Alarma de incendio"},
{"CO2-Alarm", "Alarma de CO2"},
{"Generator", "Generador"},
{"Digitaleingang", "Entrada digital"},
{"GX nicht verbunden", "GX no conectado"},
{"Relais ", "Relé "},
{" Feuchte", " humedad"},
{"keine Trennung seit dem Start", "sin desconexiones desde el arranque"},
{"ohne Fehlermeldung", "sin mensaje de error"},
{"Nur Laden", "Solo cargador"},
{"Nur Wechselrichter", "Solo inversor"},
{"Ein", "Encendido"},
{"Unbekannt", "Desconocido"},
{"Landstrom", "Toma de puerto"},
{"Prüfe ", "Comprobando "},
{"Gefunden: ", "Encontrado: "},
{" (Portal-ID ", " (ID de portal "},
{"WLAN des GX", "WiFi del GX"},
{"Suche ", "Buscando "},
{"Durchsuche das Netz ", "Explorando la red "},
{"Fund", "Hallazgo"},
{"Kein GX gefunden. Am GX: Einstellungen > Dienste > MQTT einschalten.", "No se encontró ningún GX. En el GX: Ajustes > Servicios > activar MQTT."},
{"Kein WLAN – zuerst mit dem Netz des GX verbinden.", "Sin WiFi – conéctese primero a la red del GX."},
{"Suche …", "Buscando …"},
{"Suche konnte nicht starten (Speicher).", "No se pudo iniciar la búsqueda (memoria)."},
{"Zigbee (eingebaut)", "Zigbee (integrado)"},
{"Shelly (Bluetooth)", "Shelly (Bluetooth)"},
{"Zigbee2MQTT", "Zigbee2MQTT"},
{"{\"t\":\"err\",\"e\":\"Zugangscode falsch oder Verbindung am Panel aus\"}", "{\"t\":\"err\",\"e\":\"Código de acceso incorrecto o conexión desactivada en el panel\"}"},
{"offline", "desconectado"},
{"Deckenlicht", "Luz de techo"},
{"Wandlicht", "Luz de pared"},
{"Bettlicht links", "Luz de cama izquierda"},
{"Bettlicht rechts", "Luz de cama derecha"},
{"Licht Dusche", "Luz de ducha"},
{"Licht Waschraum", "Luz de lavabo"},
{"Ambientelicht 1", "Luz ambiente 1"},
{"Ambientelicht 2", "Luz ambiente 2"},
{"Ambientelicht 3", "Luz ambiente 3"},
{"Zusatzlicht links", "Luz adicional izquierda"},
{"Zusatzlicht Mitte", "Luz adicional centro"},
{"Zusatzlicht rechts", "Luz adicional derecha"},
{"Küchenlicht", "Luz de cocina"},
{"Außenlicht", "Luz exterior"},
{"Licht Therme", "Luz caldera"},
{"Fußbodenlicht", "Luz de suelo"},
{"Dimmer 0", "Regulador 0"},
{"Dimmer 1", "Regulador 1"},
{"Dimmer 2", "Regulador 2"},
{"Dimmer 3", "Regulador 3"},
{"Dimmer 4", "Regulador 4"},
{"Licht Klimaanlage", "Luz aire acondicionado"},
{"Fußbodenheizung", "Suelo radiante"},
{"Therme", "Caldera"},
{"Klimaanlage", "Aire acondicionado"},
{"Hauptschalter", "Interruptor principal"},
{"Zündung (D+)", "Encendido (D+)"},
{"Heizung", "Calefacción"},
{"Heizung elektrisch", "Calefacción eléctrica"},
{"Heizung Gas", "Calefacción gas"},
{"Truma Heizung", "Calefacción Truma"},
{"Truma Warmwasser", "Agua caliente Truma"},
{"Klimaanlage (Truma)", "Aire acondicionado (Truma)"},
{"Ultraheat", "Ultraheat"},
{"Innentemperatur", "Temperatura interior"},
{"Außentemperatur", "Temperatura exterior"},
{"Batterietemperatur", "Temperatura de batería"},
{"Heizung Soll", "Calefacción objetivo"},
{"Warmwasser Soll", "Agua caliente objetivo"},
{"Truma Raum Soll", "Truma habitáculo objetivo"},
{"Truma Wasser Soll", "Truma agua objetivo"},
{"Klima Soll", "Clima objetivo"},
{"Batterie Spannung", "Tensión de batería"},
{"Batterie Strom", "Corriente de batería"},
{"Batterie Ladezustand", "Estado de carga de batería"},
{"Batterie Restzeit", "Tiempo restante de batería"},
{"Bordspannung", "Tensión de a bordo"},
{"Ultraheat Leistung", "Potencia Ultraheat"},
{"Kühlschrank Stufe", "Nivel de nevera"},
{"TH_", "TH_"},
{"[hobby] %s", "[hobby] %s"},
{"Kabel: UART%d RX %d TX %d, 115200 Baud", "Cable: UART%d RX %d TX %d, 115200 baudios"},
{"Verbinde mit dem LSG …", "Conectando con la centralita …"},
{"Kabel: Variablenliste %s (%u Namen)", "Cable: lista de variables %s (%u nombres)"},
{"ohne !end", "sin !end"},
{"Keine Antwort vom LSG – Verkabelung (RS232-Wandler, RX/TX) prüfen", "Sin respuesta de la centralita – compruebe el cableado (convertidor RS232, RX/TX)"},
{"Keine Daten mehr vom LSG", "Ya no llegan datos de la centralita"},
{"Kabel -> %s (%s)", "Cable -> %s (%s)"},
{"Kabel: Nummer von %s unbekannt – Befehl verworfen", "Cable: número de %s desconocido – orden descartada"},
{"RX/TX-Pin und UART einstellen", "Configure el pin RX/TX y el UART"},
{"Box getrennt (Grund %d)", "Caja desconectada (motivo %d)"},
{"Keine Box gewählt", "Ninguna caja seleccionada"},
{"Suche Box …", "Buscando caja …"},
{"Hobby getrennt", "Hobby desconectado"},
{"Bordbatterie", "Batería de servicio"},
{"Hobby: nicht gestartet", "Hobby: no iniciado"},
{"Hobby: Bluetooth %s (Box %s) – %s", "Hobby: Bluetooth %s (caja %s) – %s"},
{"Hobby: Kabel %s (UART%d RX %d TX %d) – %s, %u Nummern aus !gvl", "Hobby: cable %s (UART%d RX %d TX %d) – %s, %u números de !gvl"},
{"  %-24s %s", "  %-24s %s"},
{"  $%d = %s (nicht ausgewertet)", "  $%d = %s (no evaluado)"},
{"Box %s: Dienst/Kanal fehlt", "Caja %s: falta servicio/canal"},
{"Box %s: Abo fehlgeschlagen", "Caja %s: suscripción fallida"},
{"Box antwortet nicht wie erwartet", "La caja no responde como se esperaba"},
{"Box nicht erreichbar – in Reichweite? App getrennt?", "Caja no accesible – ¿al alcance? ¿App desconectada?"},
{"Box %s: Verbindung fehlgeschlagen", "Caja %s: conexión fallida"},
{"Box %s verbunden", "Caja %s conectada"},
{"net-BT_ID-", "net-BT_ID-"},
{"net-BT_VARS", "net-BT_VARS"},
{"Box -> %s%s", "Caja -> %s%s"},
{" (fehlgeschlagen)", " (fallido)"},
{"Hobby", "Hobby"},
{"Wasserpumpe", "Bomba de agua"},
{"Batteriestrom", "Corriente de batería"},
{"Starterbatterie", "Batería de arranque"},
{"Batterie Ladestand", "Nivel de carga de batería"},
{"Abwasser", "Aguas residuales"},
{"Solar angeschlossen", "Solar conectado"},
{"SCU-Spannung", "Tensión SCU"},
{"AdBlue", "AdBlue"},
{"Fahrertür", "Puerta del conductor"},
{"Beifahrertür", "Puerta del acompañante"},
{"Solarspannung", "Tensión solar"},
{"Solarstrom", "Corriente solar"},
{"Deckenlicht Wohnen", "Luz de techo salón"},
{"Ambiente Wohnen", "Ambiente salón"},
{"Ambiente Schlafen", "Ambiente dormitorio"},
{"Nachtlicht", "Luz nocturna"},
{"Licht Bad", "Luz baño"},
{"Licht Küche", "Luz cocina"},
{"Lichtgruppe Wohnen", "Grupo de luces salón"},
{"LED-Leiste außen", "Tira LED exterior"},
{"Lichtgruppe Privat", "Grupo de luces privado"},
{"Licht Sitzgruppe", "Luz zona de asientos"},
{"Leselicht Schlafen", "Luz de lectura dormitorio"},
{"Kühlschrank Eco", "Nevera Eco"},
{"Kühlschranktür", "Puerta de la nevera"},
{"Lithium Spannung", "Tensión litio"},
{"Lithium Strom", "Corriente litio"},
{"Lithium Temperatur", "Temperatura litio"},
{"Lithium Ladestand", "Nivel de carga litio"},
{"Netzspannung", "Tensión de red"},
{"EhcI/4kTEgd2MC4zMi4wGNr5ws4GIgIKAA==", "EhcI/4kTEgd2MC4zMi4wGNr5ws4GIgIKAA=="},
{"ErUKCMO2AhIHdjAuMzIuMBja+cLOBiKfChqcCgoKCAEQAVIEY2FuMAoKCAIQAVIEY2FuMAoKCAMQAVIEY2FuMAoKCAQQAVIEY2FuMAoKCAUQAVIEY2FuMAoKCAYQAVIEY2FuMAoKCAcQAVIEY2FuMAoKCAgQAVIEY2FuMAoKCAkQAVIEY2FuMAoKCAoQAVIEY2FuMAoKCAsQAVIEY2FuMAoKCAwQAVIEY2FuMAoKCA0QAVIEY2FuMAoKCA4QAVIEY2FuMAoKCA8QAVIEY2FuMAoKCBAQAVIEY2FuMAoKCBEQAVIEY2FuMAoKCBIQAVIEY2FuMAoKCBMQAVIEY2FuMAoKCBQQAVIEY2FuMAoKCBUQAVIEY2FuMAoKCBYQAVIEY2FuMAoKCBcQAVIEY2FuMAoKCAEQA1IEbGluMQoKCAIQA1IEbGluMQoKCAMQA1IEbGluMQoKCAQQA1IEbGluMQoKCAUQA1IEbGluMQoKCAYQA1IEbGluMQoKCAcQA1IEbGluMQoKCAgQA1IEbGluMQoKCAkQA1IEbGluMQoKCAoQA1IEbGluMQoKCAsQA1IEbGluMQoKCAwQA1IEbGluMQoKCA0QA1IEbGluMQoKCA4QA1IEbGluMQoKCA8QA1IEbGluMQoKCBAQA1IEbGluMQoKCBEQA1IEbGluMQoKCBIQA1IEbGluMQoKCBMQA1IEbGluMQoKCBQQA1IEbGluMQoKCBUQA1IEbGluMQoKCBYQA1IEbGluMQoKCAEQCFIEbGluMgoKCAIQCFIEbGluMgoKCAMQCFIEbGluMgoKCAQQCFIEbGluMgoKCAUQCFIEbGluMgoKCAYQCFIEbGluMgoKCAcQCFIEbGluMgoECAEQCwoECAIQCwoECAEQDAoECAIQDAoECAMQDAoECAEQDwoECAIQDwoECAMQDwoECAEQEAoECAIQEAoECAEQEwoECAIQEwoECAEQFQoECAIQFQoECAEQFgoECAIQFgoECAEQGAoECAIQGAoECAMQGAoECAEQGQoECAIQGQoECAEQGwoECAIQGwoECAMQGwoECAEQHgoECAIQHgoECAMQHgoECAQQHgoECAUQHgoECAYQHgoECAcQHgoECAgQHgoECAkQHgoECAoQHgoECAsQHgoECAwQHgoECA0QHgoECA4QHgoKCAEQIlIEbGluMQoKCAIQIlIEbGluMQoKCAMQIlIEbGluMQoKCAQQIlIEbGluMQoKCAUQIlIEbGluMQoKCAYQIlIEbGluMQoKCAcQIlIEbGluMQoECAEQJQoECAIQJQoECAEQKwoECAIQKwoECAEQLAoECAIQLAoKCAgQLVIEbGluMQoKCAkQLVIEbGluMQoKCAoQLVIEbGluMQoKCAsQLVIEbGluMQoKCAgQMVIEbGluMQoKCAoQMVIEbGluMQoKCAsQMVIEbGluMQoKCAQQOlIEbGluMQoKCAUQOlIEbGluMQoKCAYQOlIEbGluMQoKCAcQOlIEbGluMQoKCAgQOlIEbGluMQoKCAkQOlIEbGluMQoKCAoQOlIEbGluMQoKCAsQOlIEbGluMQoKCAwQOlIEbGluMQoKCA0QOlIEbGluMQoKCA4QOlIEbGluMQoKCAEQY1IEY2FuMgoKCAIQY1IEY2FuMgoKCAMQY1IEY2FuMgoKCAQQY1IEY2FuMgoKCAUQY1IEY2FuMgoKCAYQY1IEY2FuMgoKCAcQY1IEY2FuMgoKCAgQY1IEY2FuMgoKCAkQY1IEY2FuMgoKCAoQY1IEY2FuMg==", "ErUKCMO2AhIHdjAuMzIuMBja+cLOBiKfChqcCgoKCAEQAVIEY2FuMAoKCAIQAVIEY2FuMAoKCAMQAVIEY2FuMAoKCAQQAVIEY2FuMAoKCAUQAVIEY2FuMAoKCAYQAVIEY2FuMAoKCAcQAVIEY2FuMAoKCAgQAVIEY2FuMAoKCAkQAVIEY2FuMAoKCAoQAVIEY2FuMAoKCAsQAVIEY2FuMAoKCAwQAVIEY2FuMAoKCA0QAVIEY2FuMAoKCA4QAVIEY2FuMAoKCA8QAVIEY2FuMAoKCBAQAVIEY2FuMAoKCBEQAVIEY2FuMAoKCBIQAVIEY2FuMAoKCBMQAVIEY2FuMAoKCBQQAVIEY2FuMAoKCBUQAVIEY2FuMAoKCBYQAVIEY2FuMAoKCBcQAVIEY2FuMAoKCAEQA1IEbGluMQoKCAIQA1IEbGluMQoKCAMQA1IEbGluMQoKCAQQA1IEbGluMQoKCAUQA1IEbGluMQoKCAYQA1IEbGluMQoKCAcQA1IEbGluMQoKCAgQA1IEbGluMQoKCAkQA1IEbGluMQoKCAoQA1IEbGluMQoKCAsQA1IEbGluMQoKCAwQA1IEbGluMQoKCA0QA1IEbGluMQoKCA4QA1IEbGluMQoKCA8QA1IEbGluMQoKCBAQA1IEbGluMQoKCBEQA1IEbGluMQoKCBIQA1IEbGluMQoKCBMQA1IEbGluMQoKCBQQA1IEbGluMQoKCBUQA1IEbGluMQoKCBYQA1IEbGluMQoKCAEQCFIEbGluMgoKCAIQCFIEbGluMgoKCAMQCFIEbGluMgoKCAQQCFIEbGluMgoKCAUQCFIEbGluMgoKCAYQCFIEbGluMgoKCAcQCFIEbGluMgoECAEQCwoECAIQCwoECAEQDAoECAIQDAoECAMQDAoECAEQDwoECAIQDwoECAMQDwoECAEQEAoECAIQEAoECAEQEwoECAIQEwoECAEQFQoECAIQFQoECAEQFgoECAIQFgoECAEQGAoECAIQGAoECAMQGAoECAEQGQoECAIQGQoECAEQGwoECAIQGwoECAMQGwoECAEQHgoECAIQHgoECAMQHgoECAQQHgoECAUQHgoECAYQHgoECAcQHgoECAgQHgoECAkQHgoECAoQHgoECAsQHgoECAwQHgoECA0QHgoECA4QHgoKCAEQIlIEbGluMQoKCAIQIlIEbGluMQoKCAMQIlIEbGluMQoKCAQQIlIEbGluMQoKCAUQIlIEbGluMQoKCAYQIlIEbGluMQoKCAcQIlIEbGluMQoECAEQJQoECAIQJQoECAEQKwoECAIQKwoECAEQLAoECAIQLAoKCAgQLVIEbGluMQoKCAkQLVIEbGluMQoKCAoQLVIEbGluMQoKCAsQLVIEbGluMQoKCAgQMVIEbGluMQoKCAoQMVIEbGluMQoKCAsQMVIEbGluMQoKCAQQOlIEbGluMQoKCAUQOlIEbGluMQoKCAYQOlIEbGluMQoKCAcQOlIEbGluMQoKCAgQOlIEbGluMQoKCAkQOlIEbGluMQoKCAoQOlIEbGluMQoKCAsQOlIEbGluMQoKCAwQOlIEbGluMQoKCA0QOlIEbGluMQoKCA4QOlIEbGluMQoKCAEQY1IEY2FuMgoKCAIQY1IEY2FuMgoKCAMQY1IEY2FuMgoKCAQQY1IEY2FuMgoKCAUQY1IEY2FuMgoKCAYQY1IEY2FuMgoKCAcQY1IEY2FuMgoKCAgQY1IEY2FuMgoKCAkQY1IEY2FuMgoKCAoQY1IEY2FuMg=="},
{"EhsIqdQjEgd2MC4zMi4wGNr5ws4GIgZKBAoCCAA=", "EhsIqdQjEgd2MC4zMi4wGNr5ws4GIgZKBAoCCAA="},
{"EhcIn7UFEgd2MC4zMi4wGNv5ws4GKgIaAA==", "EhcIn7UFEgd2MC4zMi4wGNv5ws4GKgIaAA=="},
{"EhcItPYkEgd2MC4zMi4wGNv5ws4GYgIKAA==", "EhcItPYkEgd2MC4zMi4wGNv5ws4GYgIKAA=="},
{"EhcIjI8GEgd2MC4zMi4wGNv5ws4GSgIKAA==", "EhcIjI8GEgd2MC4zMi4wGNv5ws4GSgIKAA=="},
{"EhUIjekiEgd2MC4zMi4wGNz5ws4GegA=", "EhUIjekiEgd2MC4zMi4wGNz5ws4GegA="},
{"Nicht gekoppelt", "No emparejado"},
{"On", "On"},
{"Off", "Off"},
{"Simply Open Camper", "Simply Open Camper"},
{"Melde Panel bei der SCU an – ggf. am Bedienteil bestätigen …", "Registrando el panel en la SCU – confirme en la unidad de control si es necesario …"},
{"Anmeldung nicht gesendet", "Registro no enviado"},
{"SCU lehnt die Anmeldung ab – QR-Code/Token prüfen", "La SCU rechaza el registro – compruebe el código QR/token"},
{"SCU hat die Anmeldung nicht bestätigt", "La SCU no ha confirmado el registro"},
{"TLS-Verbindung …", "Conexión TLS …"},
{"SCU antwortet nicht – CONNECTION gedrückt?", "La SCU no responde – ¿se pulsó CONNECTION?"},
{"Abonniere Werte …", "Suscribiendo …"},
{"Getrennt – suche SCU …", "Desconectado – buscando SCU …"},
{"Verbindungsfehler", "Error de conexión"},
{"Befehl nicht gesendet", "Orden no enviada"},
{"Keine Werte mehr – verbinde neu", "Ya no llegan valores – reconectando"},
{"Kopple …", "Emparejando …"},
{"Verbindung fehlgeschlagen", "Conexión fallida"},
{"Kopplung abgelehnt – an der SCU „CONNECTION“ drücken", "Emparejamiento rechazado – pulse «CONNECTION» en la SCU"},
{"Verschlüsselung fehlgeschlagen – neu koppeln?", "Cifrado fallido – ¿volver a emparejar?"},
{"Verbindung abgebrochen", "Conexión interrumpida"},
{"Kein Hymer-Gerät (Dienst fehlt)", "No es un dispositivo Hymer (falta el servicio)"},
{"Kein Hymer-Gerät", "No es un dispositivo Hymer"},
{"Kein Hymer-Gerät (UART fehlt)", "No es un dispositivo Hymer (falta UART)"},
{"Suche SCU …", "Buscando SCU …"},
{"Hymer getrennt", "Hymer desconectado"},
{"Kopplung läuft – an der SCU „CONNECTION“ drücken", "Emparejando – pulse «CONNECTION» en la SCU"},
{"Hymer: %s", "Hymer: %s"},
{"  gekoppelt: %s  Identitaet %s  wirbt als %s", "  emparejado: %s  identidad %s  anuncia como %s"},
{"  Kopplung laeuft: %s, verbunden: %s, TLS/Werte: %s", "  emparejamiento en curso: %s, conectado: %s, TLS/valores: %s"},
{"  Ziel beim Koppeln: %s, letzter Bonding-Status der SCU: %d", "  destino al emparejar: %s, último estado de vinculación de la SCU: %d"},
{"  Gesehene Kandidaten (2 = sicher Hymer, 1 = nur Nordic UART):", "  Candidatos vistos (2 = seguro Hymer, 1 = solo Nordic UART):"},
{"    (noch keine)", "    (ninguno aún)"},
{"    %s typ %u  %4d dBm  Wertung %u  vor %lus  \"%s\"%s", "    %s tipo %u  %4d dBm  puntuación %u  hace %lus  \"%s\"%s"},
{"  (gesperrt)", "  (bloqueado)"},
{"Hymer", "Hymer"},
{"Basic ZWhnLXByb2QtbW9iaWxlLWFwcC10ZWNobmljYWwtdXNlcjpaez96Ois3bVFhNXZAb2VlNV0lZEVeUSpxeDh9WXIoYWw1eFNUaC05LERdYm48OzhWbzh1PGclc8OcLShOMyV5", "Basic ZWhnLXByb2QtbW9iaWxlLWFwcC10ZWNobmljYWwtdXNlcjpaez96Ois3bVFhNXZAb2VlNV0lZEVeUSpxeDh9WXIoYWw1eFNUaC05LERdYm48OzhWbzh1PGclc8OcLShOMyV5"},
{"Melde mich beim Hymer-Konto an …", "Iniciando sesión en la cuenta Hymer …"},
{"Accept", "Accept"},
{"application/json, text/plain, */*", "application/json, text/plain, */*"},
{"Content-Type", "Content-Type"},
{"User-Agent", "User-Agent"},
{"Hymer-Server nicht erreichbar – ist das WLAN mit Internet verbunden?", "Servidor Hymer no accesible – ¿tiene el WiFi conexión a Internet?"},
{"Anmeldung abgelehnt (%d) – E-Mail, Passwort oder App-Kennung prüfen", "Inicio de sesión rechazado (%d) – compruebe correo, contraseña o ID de app"},
{"Anmeldung fehlgeschlagen (HTTP %d)", "Error de inicio de sesión (HTTP %d)"},
{"Anmeldung: kein Zugangs-Token erhalten", "Inicio de sesión: no se recibió token de acceso"},
{"Prüfe den QR-Code …", "Comprobando el código QR …"},
{"Hole das Bestätigungs-Token …", "Obteniendo el token de confirmación …"},
{"Bestätigungs-Token nicht erhalten (HTTP %d)", "Token de confirmación no recibido (HTTP %d)"},
{"Bestätigungs-Token leer – Antwort des Servers unbekannt", "Token de confirmación vacío – respuesta del servidor desconocida"},
{"Token erhalten. Jetzt an der SCU „CONNECTION“ drücken und koppeln.", "Token recibido. Ahora pulse «CONNECTION» en la SCU y empareje."},
{"Token erhalten, Fahrzeug erkannt. Jetzt an der SCU „CONNECTION“ drücken und koppeln.", "Token recibido, vehículo reconocido. Ahora pulse «CONNECTION» en la SCU y empareje."},
{"Die Anmeldung läuft schon", "El inicio de sesión ya está en curso"},
{"E-Mail und Passwort fehlen", "Faltan correo y contraseña"},
{"Eigene App-Kennung gewählt, aber keine eingetragen", "Se eligió ID de app propio, pero no se introdujo ninguno"},
{"Der Text aus dem QR-Code fehlt", "Falta el texto del código QR"},
{"Starte …", "Iniciando …"},
{"nicht eingebaut", "no incluido"},
{"Kein Speicher für TLS", "Sin memoria para TLS"},
{"TLS: Record kaputt", "TLS: registro dañado"},
{"TLS: Auffüllung falsch", "TLS: relleno incorrecto"},
{"TLS: Prüfsumme falsch", "TLS: suma de comprobación incorrecta"},
{"TLS: kein Zertifikat", "TLS: sin certificado"},
{"TLS: Zertifikat unlesbar", "TLS: certificado ilegible"},
{"TLS: RSA fehlgeschlagen", "TLS: fallo RSA"},
{"master secret", "master secret"},
{"key expansion", "key expansion"},
{"client finished", "client finished"},
{"TLS: Finished unerwartet", "TLS: Finished inesperado"},
{"server finished", "server finished"},
{"TLS: Finished passt nicht", "TLS: Finished no coincide"},
{"TLS: ServerHello kaputt", "TLS: ServerHello dañado"},
{"TLS: Version nicht unterstützt", "TLS: versión no compatible"},
{"TLS: Verschlüsselung nicht unterstützt", "TLS: cifrado no compatible"},
{"TLS: Zertifikat fehlt", "TLS: falta el certificado"},
{"TLS: Zertifikat kaputt", "TLS: certificado dañado"},
{"TLS: Schlüsseltausch nicht unterstützt", "TLS: intercambio de claves no compatible"},
{"TLS: SCU meldet Fehler %d", "TLS: la SCU informa del error %d"},
{"TLS: Nachricht zu groß", "TLS: mensaje demasiado grande"},
{"TLS: Datenstrom kaputt", "TLS: flujo de datos dañado"},
{"Satellit ", "Satélite "},
{" (MPU-6050)", " (MPU-6050)"},
{"Ruuvi ", "Ruuvi "},
{"Wasserwaage ist ausgeschaltet.", "El nivel está desactivado."},
{"Der Sensor liefert gerade keinen Wert.", "El sensor no envía ningún valor ahora."},
{"Sensor wurde gerade gewechselt.", "El sensor se acaba de cambiar."},
{"Abgebrochen.", "Cancelado."},
{"Jetzt mit beiden Vorderrädern auf die Keile fahren (oder die Front anders anheben), dann „Weiter“.", "Ahora suba con las dos ruedas delanteras a las cuñas (o levante la parte delantera de otra forma) y pulse «Siguiente»."},
{"Jetzt das Stützrad ein gutes Stück hochkurbeln (Deichsel hoch), dann „Weiter“.", "Ahora suba bastante la rueda jockey (lanza arriba) y pulse «Siguiente»."},
{"Kaum Neigung gemessen – die Front bitte etwas mehr anheben und noch einmal „Weiter“.", "Apenas se mide inclinación: levante un poco más la parte delantera y pulse otra vez «Siguiente»."},
{"Längs passt jetzt. Optional: nur mit den rechten Rädern auf Keile fahren, dann „Weiter“ – oder „Fertig“.", "El eje longitudinal ya está bien. Opcional: suba solo las ruedas derechas a las cuñas y pulse «Siguiente», o «Listo»."},
{"Längs passt jetzt. Optional: die rechte Seite anheben (Hubstütze/Keil), dann „Weiter“ – oder „Fertig“.", "El eje longitudinal ya está bien. Opcional: levante el lado derecho (pata/cuña) y pulse «Siguiente», o «Listo»."},
{"Kaum Neigung zur Seite gemessen – die rechte Seite bitte etwas mehr anheben.", "Apenas se mide inclinación lateral: levante un poco más el lado derecho."},
{"Fertig – die Einbaulage ist eingestellt. Jetzt wieder gerade hinstellen und bei Bedarf den Nullpunkt setzen.", "Listo: la posición de montaje está ajustada. Vuelva a nivelar el vehículo y, si hace falta, fije el punto cero."},
{"Fertig – die Einbaulage ist eingestellt.", "Listo: la posición de montaje está ajustada."},
{"Bitte den Assistenten neu starten.", "Vuelva a iniciar el asistente."},
{"Wasserwaage", "Nivel"},
{"Kein Sensor gewählt – in der Weboberfläche einstellen.", "Ningún sensor elegido: configúrelo en la interfaz web."},
{"Sensor liefert keine Neigung.", "El sensor no envía inclinación."},
{"Ausgerichtet", "Nivelado"},
{"Rechts ", "Lado derecho "},
{"Links ", "Lado izquierdo "},
{" anheben", " más arriba"},
{"Stützrad ", "Rueda jockey "},
{" hoch", " arriba"},
{" runter", " abajo"},
{"Vorne rechts", "Delantera derecha"},
{"Vorne links", "Delantera izquierda"},
{"Hinten rechts", "Trasera derecha"},
{"Hinten links", "Trasera izquierda"},
{" – Keile zu klein", " – cuñas demasiado bajas"},
{" auffahren", " sobre las cuñas"},
{" · Cerbo ", " · Cerbo "},
{" · Hobby ", " · Hobby "},
{" · Votronic ", " · Votronic "},
{" · Hymer ", " · Hymer "},
{"11 kg (Europa)", "11 kg (Europa)"},
{"6 kg (Europa)", "6 kg (Europa)"},
{"14 kg (Europa)", "14 kg (Europa)"},
{"20 lb (USA)", "20 lb (EE. UU.)"},
{"30 lb (USA)", "30 lb (EE. UU.)"},
{"40 lb (USA)", "40 lb (EE. UU.)"},
{"Pro Check", "Pro Check"},
{"Pro-200", "Pro-200"},
{"Pro Check H2O", "Pro Check H2O"},
{"Lippert BottleCheck", "Lippert BottleCheck"},
{"Pro Plus", "Pro Plus"},
{"Pro Plus (Mobilfunk)", "Pro Plus (móvil)"},
{"TD40/TD200 (Mobilfunk)", "TD40/TD200 (móvil)"},
{"Pro Check Universal", "Pro Check Universal"},
{"Pro-200B", "Pro-200B"},
{"Check Standard", "Check Standard"},
{"Check XL", "Check XL"},
{"Check eTrailer", "Check eTrailer"},
{"Senso4s Basic", "Senso4s Basic"},
{"Senso4s Plus", "Senso4s Plus"},
{"Mopeka", "Mopeka"},
{"Warte auf Sensor … (misst alle 15 Minuten)", "Esperando al sensor … (mide cada 15 minutos)"},
{"Kein Empfang – außer Reichweite?", "Sin recepción – ¿fuera de alcance?"},
{"Nicht bereit – Nullabgleich in der Senso4s-App", "No está listo – puesta a cero en la app Senso4s"},
{"Einstellfehler – Flaschengewicht/Inhalt in der Senso4s-App prüfen", "Error de ajuste – compruebe peso/contenido de la botella en la app Senso4s"},
{"Batterien leer", "Pilas agotadas"},
{"Warnung:", "Aviso:"},
{" Temperatur", " temperatura"},
{" Neigung", " inclinación"},
{" Bewegung", " movimiento"},
{"Warte auf Sensor …", "Esperando al sensor …"},
{"Kein Echo – Sensor richtig angebracht?", "Sin eco – ¿sensor bien colocado?"},
{"Ungültige Bluetooth-Adresse", "Dirección Bluetooth no válida"},
{"Dieser Sensor ist schon eingerichtet", "Este sensor ya está configurado"},
{"Es sind höchstens vier Mopeka-Sensoren möglich", "Se admiten como máximo cuatro sensores Mopeka"},
{"Gasflasche", "Bombona de gas"},
{"Höhe muss zwischen 0 und 3000 mm liegen", "La altura debe estar entre 0 y 3000 mm"},
{"Leer und voll liegen zu dicht beieinander", "Vacío y lleno están demasiado juntos"},
{"Ungültiger Inhalt", "Capacidad no válida"},
{"Sensor nicht gefunden", "Sensor no encontrado"},
{"MQTT-Gerät", "Dispositivo MQTT"},
{"OFF", "OFF"},
{"Nicht verbunden.", "No conectado."},
{"Tank %d", "Depósito %d"},
{"Temperatur %d", "Temperatura %d"},
{"Analog %d", "Analógico %d"},
{"Neigung längs", "Inclinación longitudinal"},
{"Neigung quer", "Inclinación transversal"},
{"Eingang %d", "Entrada %d"},
{"Schalter %d", "Interruptor %d"},
{"Sensor", "Sensor"},
{"Satellit", "Satélite"},
{"UDP", "UDP"},
{", UDP", ", UDP"},
{"Bluetooth", "Bluetooth"},
{", Bluetooth", ", Bluetooth"},
{"Schalter nicht gefunden.", "Interruptor no encontrado."},
{"Satellit unbekannt.", "Satélite desconocido."},
{"Der Satellit ist gerade nicht erreichbar.", "El satélite no está accesible en este momento."},
{"Senden fehlgeschlagen.", "Error al enviar."},
{"GX", "GX"},
{"Hobby ist gerade nicht verbunden (Hauptschalter nur über das Kabel).", "Hobby no está conectado ahora (interruptor principal solo por cable)."},
{"Der GX ist nicht verbunden oder das Relais steht nicht auf „manuell“.", "El GX no está conectado o el relé no está en «manual»."},
{"Hymer ist gerade nicht verbunden.", "Hymer no está conectado ahora."},
{" (HA)", " (HA)"},
{" (MQTT)", " (MQTT)"},
{"Victron GX (MQTT)", "Victron GX (MQTT)"},
{"Hymer Connect (Bluetooth)", "Hymer Connect (Bluetooth)"},
{"Hobby (Bluetooth/CI-BUS)", "Hobby (Bluetooth/CI-BUS)"},
{"WLAN ist am Panel aus – Satelliten lassen sich nur mit WLAN einrichten.", "El WiFi del panel está apagado – los satélites solo se pueden configurar con WiFi."},
{"Am Panel ist noch kein Heimnetz eingerichtet.", "En el panel aún no hay WiFi de camping configurado."},
{"Es wird gerade schon ein Satellit eingerichtet.", "Ya se está configurando un satélite."},
{"Der Satellit ist nicht mehr im Einrichtungsmodus – am Satelliten erneut BOOT 3 s halten.", "El satélite ya no está en modo de configuración – mantenga BOOT 3 s de nuevo en el satélite."},
{"Verbinde mit dem Satelliten …", "Conectando con el satélite …"},
{"Verbindung zum Satelliten fehlgeschlagen.", "Error al conectar con el satélite."},
{"Der Satellit hat eine ältere Firmware – bitte zuerst aktualisieren.", "El satélite tiene un firmware antiguo – actualícelo primero."},
{"Schlüssel des Satelliten ungültig.", "Clave del satélite no válida."},
{"Schlüsseltausch fehlgeschlagen.", "Error en el intercambio de claves."},
{"Übertrage WLAN-Daten (verschlüsselt) für ", "Transfiriendo datos WiFi (cifrados) para "},
{"Übertragen fehlgeschlagen.", "Error en la transferencia."},
{"Satellit verbindet sich mit dem WLAN …", "El satélite se está conectando al WiFi …"},
{"Eingerichtet.", "Configurado."},
{"Eingerichtet – IP ", "Configurado – IP "},
{"Satellit meldet: ", "El satélite informa: "},
{"Keine Rückmeldung vom Satelliten (WLAN erreichbar?).", "Sin respuesta del satélite (¿WiFi accesible?)."},
{"SOC-SAT-PAIR-ENC", "SOC-SAT-PAIR-ENC"},
{"SOC-SAT-PAIR-MAC", "SOC-SAT-PAIR-MAC"},
{"keine SD-Karte am Gerät", "no hay tarjeta SD en el dispositivo"},
{"SPI-Bus nicht verfügbar", "Bus SPI no disponible"},
{"Gen2+", "Gen2+"},
{"Gen1", "Gen1"},
{"Shelly", "Shelly"},
{"kein Bluetooth-RPC (Gen1 oder in der Shelly-App ausgeschaltet)", "sin RPC Bluetooth (Gen1 o desactivado en la app Shelly)"},
{"RPC-Kanäle fehlen", "Faltan canales RPC"},
{"Senden fehlgeschlagen", "Error de envío"},
{"Antwort zu groß", "Respuesta demasiado grande"},
{"keine Antwort", "sin respuesta"},
{"Antwort unlesbar", "Respuesta ilegible"},
{"Fehler ", "Fallo"},
{"Shelly verlangt ein Passwort", "Shelly pide una contraseña"},
{"Passwort falsch", "Contraseña incorrecta"},
{"Anmeldung unlesbar", "Inicio de sesión ilegible"},
{"\",\"algorithm\":\"SHA-256\"}", "\",\"algorithm\":\"SHA-256\"}"},
{"schon eingerichtet", "ya configurado"},
{"Kein Platz mehr – es sind schon 8 Shellys eingerichtet.", "No queda espacio – ya hay 8 Shellys configurados."},
{"Warte auf erste Verbindung …", "Esperando la primera conexión …"},
{"Shelly.GetDeviceInfo", "Shelly.GetDeviceInfo"},
{"Light.", "Light."},
{"Switch.", "Switch."},
{"Toggle", "Toggle"},
{"Set", "Set"},
{"Shelly.GetStatus", "Shelly.GetStatus"},
{"nicht erreichbar – in Reichweite? Bluetooth am Shelly an?", "no accesible – ¿al alcance? ¿Bluetooth activado en el Shelly?"},
{"Kein Empfang – Sensor schlaeft (Rad steht) oder ausser Reichweite", "Sin recepción – el sensor duerme (rueda parada) o fuera de alcance"},
{"Reifendruck nicht gestartet", "Presión de neumáticos no iniciada"},
{"Es sind höchstens sechs Reifensensoren möglich", "Como máximo se permiten seis sensores de neumáticos"},
{"vorne links", "delantera izquierda"},
{"vorne rechts", "delantera derecha"},
{"hinten links", "trasera izquierda"},
{"hinten rechts", "trasera derecha"},
{"Warte auf erste Messung …", "Esperando la primera medición …"},
{"Verbindung fehlgeschlagen – ist die App verbunden?", "Conexión fallida – ¿está conectada la app?"},
{"Unbekanntes Gerät (Dienst fehlt)", "Dispositivo desconocido (falta el servicio)"},
{"Passwort nicht lesbar", "Contraseña ilegible"},
{"Messung läuft …", "Midiendo …"},
{"Unplausibler Messwert", "Medición no plausible"},
{"Kein Messwert erhalten", "No se recibió ninguna medición"},
{"Apple", "Apple"},
{"Microsoft", "Microsoft"},
{"Samsung", "Samsung"},
{"Google", "Google"},
{"Victron", "Victron"},
{"Nordic", "Nordic"},
{"Garmin", "Garmin"},
{"Huami", "Huami"},
{"===== Bluetooth in Reichweite (%lu s, aktive Suche) =====", "===== Bluetooth al alcance (%lu s, búsqueda activa) ====="},
{" – Liste voll", " – lista llena"},
{"Nach Hersteller:", "Por fabricante:"},
{" %s %d,", " %s %d,"},
{" 0x%04X %d,", " 0x%04X %d,"},
{"Staerkste Sender:", "Emisores más fuertes:"},
{"0x%04X", "0x%04X"},
{"  %s %4d dBm %5lu Pakete  %-9s %s", "  %s %4d dBm %5lu paquetes  %-9s %s"},
{"Kein Speicher fuer die Zaehlung", "Sin memoria para el recuento"},
{"SOC-Panel", "SOC-Panel"},
{"Nicht gefunden – außer Reichweite?", "No encontrado – ¿fuera de alcance?"},
{"Es sind höchstens vier Gasflaschen möglich", "Se admiten como máximo cuatro bombonas de gas"},
{"Gasflasche ", "Bombona de gas"},
{"CP Plus hat den Befehl abgelehnt (Code %u)", "El CP Plus rechazó la orden (código %u)"},
{"Keine Rückmeldung vom CP Plus", "Sin respuesta del CP Plus"},
{"Truma CP Plus", "Truma CP Plus"},
{"Hoch", "Alto"},
{"Boost", "Boost"},
{"Keine Verbindung zum CP Plus (LIN)", "Sin conexión con el CP Plus (LIN)"},
{"Warte auf Anmeldung – am CP Plus „PR SET“ > Init ausführen", "Esperando registro – ejecute «PR SET» > Init en el CP Plus"},
{"Warte auf Status …", "Esperando estado …"},
{"Störung, Code %d", "Avería, código %d"},
{"Lese Werte …", "Leyendo valores …"},
{"Anmeldung am Bedienteil fehlgeschlagen", "Falló el registro en el panel de control"},
{"Getrennt", "Desconectado"},
{"Kopplung abgelehnt – am iNet X „Gerät hinzufügen“ öffnen", "Emparejamiento rechazado – abra «Añadir dispositivo» en el iNet X"},
{"Abonnieren abgelehnt – neu koppeln?", "Suscripción rechazada – ¿volver a emparejar?"},
{"Suche Bedienteil …", "Buscando el panel de control …"},
{"Truma iNet X", "Truma iNet X"},
{"Komfort", "Confort"},
{"Schnell", "Rápido"},
{"Kopplung läuft – am iNet X „Gerät hinzufügen“ wählen", "Emparejando – elija «Añadir dispositivo» en el iNet X"},
{"Warte auf Daten …", "Esperando datos …"},
{"Schlüssel passt nicht", "La clave no coincide"},
{"Gerätetyp 0x%02X wird nicht unterstützt", "El tipo de dispositivo 0x%02X no es compatible"},
{"Der Schlüssel muss 32 Zeichen lang sein (0–9, a–f)", "La clave debe tener 32 caracteres (0–9, a–f)"},
{"Es sind höchstens sechs Victron-Geräte möglich", "Se admiten como máximo seis dispositivos Victron"},
{"Windgenerator", "Generador eólico"},
{"Wellengenerator", "Generador de eje"},
{"Lichtmaschine", "Alternador"},
{"Brennstoffzelle", "Pila de combustible"},
{"Wassergenerator", "Hidrogenerador"},
{"DC/DC-Ladegerät", "Cargador DC/DC"},
{"AC-Ladegerät", "Cargador AC"},
{"Verbraucher", "Consumidor"},
{"Elektroantrieb", "Propulsión eléctrica"},
{"Batteriemonitor", "Monitor de batería"},
{"Ladebooster", "Cargador CC-CC"},
{"Power Station", "Power Station"},
{"BatteryProtect", "BatteryProtect"},
{"Lithium-Akku", "Batería de litio"},
{"Victron-Gerät", "Dispositivo Victron"},
{"Sparbetrieb", "Bajo consumo"},
{"Bulk", "Bulk"},
{"Absorption", "Absorción"},
{"Erhaltung", "Flotación"},
{"Lagerung", "Almacenamiento"},
{"Ausgleichsladung", "Ecualización"},
{"Durchleitung", "Paso directo"},
{"Power Assist", "Power Assist"},
{"Netzteil", "Fuente de alimentación"},
{"Startet", "Arrancando"},
{"Wiederholte Absorption", "Absorción repetida"},
{"Auto-Ausgleich", "Ecualización automática"},
{"BatterySafe", "BatterySafe"},
{"Externe Steuerung", "Control externo"},
{"[victron-ctl] %s", "[victron-ctl] %s"},
{"Geraet verlangt PIN – gebe sie ein (%s)", "El aparato pide el PIN – introduciéndolo (%s)"},
{"getrennt (Grund %d)", "desconectado (motivo %d)"},
{"Wird geschaltet …", "Conmutando …"},
{"Wird eingestellt …", "Ajustando …"},
{"Victron-Steuerung: %u Auftraege offen", "Control Victron: %u tareas pendientes"},
{"  %s Typ %u Modus %d Strom %.1f A – %s", "  %s tipo %u modo %d corriente %.1f A – %s"},
{"Kopplung abgelehnt – PIN aus VictronConnect prüfen", "Emparejamiento rechazado – revise el PIN de VictronConnect"},
{"Gerät antwortet nicht wie erwartet", "El aparato no responde como se esperaba"},
{"Nicht erreichbar – VictronConnect getrennt? In Reichweite?", "No accesible – ¿VictronConnect desconectado? ¿Al alcance?"},
{"Gerät hat den Schalter nicht bestätigt", "El aparato no ha confirmado el interruptor"},
{"Gerät hat den Ladestrom nicht bestätigt", "El aparato no ha confirmado la corriente de carga"},
{"Gerät liefert keine Werte – PIN/Firmware prüfen", "El aparato no entrega valores – revise PIN/firmware"},
{"Votronic Batterie", "Votronic batería"},
{"Votronic Solar", "Votronic solar"},
{"Votronic Ladegerät", "Votronic cargador"},
{"Votronic Ladebooster", "Votronic cargador DC-DC"},
{"[votronic] %s", "[votronic] %s"},
{"U3 (Erhaltung)", "U3 (flotación)"},
{"I (Hauptladung)", "I (carga principal)"},
{"Blei-Säure", "Plomo-ácido"},
{"Blei-Gel", "Plomo-gel"},
{"AGM 14,4 V", "AGM 14,4 V"},
{"AGM 14,7–14,8 V", "AGM 14,7–14,8 V"},
{"LiFePO4 13,9 V", "LiFePO4 13,9 V"},
{"LiFePO4 14,2 V", "LiFePO4 14,2 V"},
{"LiFePO4 14,4 V", "LiFePO4 14,4 V"},
{"LiFePO4 14,6 V", "LiFePO4 14,6 V"},
{"LiFePO4 14,8 V", "LiFePO4 14,8 V"},
{"lädt Batterie 1", "carga batería 1"},
{"lädt Batterie 2", "carga batería 2"},
{"Netzleistung begrenzt", "potencia de red limitada"},
{"AES aktiv", "AES activo"},
{"Votronic", "Votronic"},
{"keine Daten mehr", "sin datos"},
{"Kabel: UART%d RX %d, 1000 Baud", "Cable: UART%d RX %d, 1000 baudios"},
{"Keine Daten mehr – Kabel prüfen", "Ya no llegan datos – revise el cable"},
{"Empfange Daten, aber keine gültigen Rahmen – RX-Pin/Pegel prüfen", "Llegan datos, pero ninguna trama válida – revise el pin RX/nivel"},
{"RX-Pin und UART einstellen", "Ajuste el pin RX y el UART"},
{"S-BC getrennt (Grund %d)", "S-BC desconectado (motivo %d)"},
{"Kopplung abgelehnt – PIN prüfen, Taste am S-BC kurz drücken", "Emparejamiento rechazado – revise el PIN, pulse brevemente la tecla del S-BC"},
{"S-BC verlangt PIN – gebe sie ein (%s)", "El S-BC pide el PIN – introduciéndolo (%s)"},
{"Kopplung %s (authentifiziert %d, gespeichert %d)", "Emparejamiento %s (autenticado %d, guardado %d)"},
{"Kein S-BC gewählt", "Ningún S-BC elegido"},
{"Suche S-BC …", "Buscando S-BC …"},
{"Restkapazität", "Capacidad restante"},
{"Ah", "Ah"},
{"Nennkapazität", "Capacidad nominal"},
{"PV-Leistung", "Potencia FV"},
{"PV-Spannung", "Tensión FV"},
{"PV-Strom", "Corriente FV"},
{"Batteriespannung", "Tensión de batería"},
{"Regler", "Regulador"},
{"Reglertemperatur", "Temperatura del regulador"},
{"Geladen (seit Zurücksetzen)", "Cargado (desde el reinicio)"},
{"Energie (seit Zurücksetzen)", "Energía (desde el reinicio)"},
{"Lademodus", "Modo de carga"},
{"Batterie 2", "Batería 2"},
{"Auslastung", "Carga"},
{"%s, vor %lu s", "%s, hace %lu s"},
{"Kabel", "Cable"},
{"Empfang", "Recepción"},
{"Votronic: nicht gestartet", "Votronic: no iniciado"},
{"Votronic: Bluetooth %s (S-BC %s) – %s", "Votronic: Bluetooth %s (S-BC %s) – %s"},
{"Votronic: Kabel %s (UART%d RX %d) – %s, %lu Rahmen, %lu verworfen, letzter Typ %02X", "Votronic: cable %s (UART%d RX %d) – %s, %lu tramas, %lu descartadas, último tipo %02X"},
{"  %-22s %-28s %s", "  %-22s %-28s %s"},
{"S-BC %s: Kopplung fehlgeschlagen, Fehler %d", "S-BC %s: error de emparejamiento %d"},
{"S-BC %s: kein Batteriecomputer angeschlossen?", "S-BC %s: ¿no hay ordenador de batería conectado?"},
{"S-BC %s: kein Solarregler angeschlossen?", "S-BC %s: ¿no hay regulador solar conectado?"},
{"S-BC %s: Dienst fehlt", "S-BC %s: falta el servicio"},
{"S-BC nicht erreichbar – in Reichweite? App getrennt?", "S-BC no accesible – ¿al alcance? ¿App desconectada?"},
{"S-BC antwortet nicht wie erwartet", "El S-BC no responde como se esperaba"},
{"S-BC %s: Verbindung fehlgeschlagen", "S-BC %s: conexión fallida"},
{"S-BC %s verbunden", "S-BC %s conectado"},
{"WLED ", "WLED "},
{"CampAmp  ***  ", "CampAmp  ***  "},
{"Lang drücken auf die Kachel Musik öffnet dieses Fenster", "Mantenga pulsado el mosaico Música para abrir esta ventana"},
{"Ton ist ausgeschaltet – im Editor unter Einstellungen → Ton & Musik einschalten.", "El sonido está desactivado: actívelo en el editor en Ajustes → Ton & Musik."},
{"C A M P A M P", "C A M P A M P"},
{"kHz", "kHz"},
{"Lautstärke", "Volumen"},
{"Zufall", "Aleatorio"},
{"Wiederholen", "Repetir"},
{"Liste", "Lista"},
{"CampAmp", "CampAmp"},
{"Simple Open Camper", "Simple Open Camper"},
{"Zeitpunkt unbekannt", "Hora desconocida"},
{"gerade eben", "ahora mismo"},
{"vor %ld Min.", "hace %ld min"},
{"vor %ld Std.", "hace %ld h"},
{"vor %ld %s", "hace %ld %s"},
{"Tag", "día"},
{"Tagen", "días"},
{"Truma LevelControl", "Truma LevelControl"},
{"Mopeka ", "Mopeka "},
{"Messung beim Satelliten angefordert.", "Medición solicitada al satélite."},
{"Messen geht nur, wenn der Satellit per MQTT verbunden ist.", "La medición solo funciona si el satélite está conectado por MQTT."},
{"Messung angefordert. Der Sensor meldet sich nur alle paar Minuten – das kann etwas dauern.", "Medición solicitada. El sensor solo informa cada pocos minutos – puede tardar un poco."},
{"Der Name gilt nur für dieses Panel. Leer lassen für den Namen vom Satelliten.", "El nombre solo se aplica a este panel. Déjalo vacío para usar el nombre del satélite."},
{"Tank umbenennen", "Renombrar depósito"},
{"Gasflasche umbenennen", "Renombrar bombona"},
{"Zum Beispiel „Frischwasser“.", "Por ejemplo «Agua limpia»."},
{"Zum Beispiel „Flasche links“ oder „Reserve“.", "Por ejemplo «Bombona izquierda» o «Reserva»."},
{"Sensor entfernen?", "¿Quitar sensor?"},
{"Das Panel wertet diesen Sensor dann nicht mehr aus. Die Kachel bleibt leer, bis du sie im Editor entfernst.", "El panel dejará de leer este sensor. El mosaico queda vacío hasta que lo quite en el editor."},
{"Füllhöhe bei leer (mm)", "Altura con depósito vacío (mm)"},
{"Sensor misst von oben: Abstand zur Oberfläche, wenn der Tank leer ist – also etwa die Tankhöhe.", "El sensor mide desde arriba: distancia a la superficie con el depósito vacío – aproximadamente su altura."},
{"Messwert, wenn die Flasche leer ist. Bei Gasflaschen meist 38 mm.", "Valor con la bombona vacía. En bombonas de gas normalmente 38 mm."},
{"Füllhöhe bei voll (mm)", "Altura con depósito lleno (mm)"},
{"Abstand zur Oberfläche, wenn der Tank voll ist.", "Distancia a la superficie con el depósito lleno."},
{"Messwert bei voller Flasche (bei Gas: 80 % Füllung).", "Valor con la bombona llena (gas: 80 % de llenado)."},
{"Gasmenge bei voll (kg)", "Cantidad de gas lleno (kg)"},
{"Inhalt bei voll (Liter)", "Capacidad lleno (litros)"},
{"0 = keine Menge anzeigen, nur Prozent.", "0 = no mostrar cantidad, solo porcentaje."},
{"Gespeichert.", "Guardado."},
{"Flasche", "Bombona"},
{"Eigene Werte …", "Valores propios …"},
{"Dieser Sensor ist nicht mehr eingerichtet.", "Este sensor ya no está configurado."},
{"Gasmenge", "Cantidad de gas"},
{"Akku des Sensors", "Batería del sensor"},
{"Temperatur am Sensor", "Temperatura en el sensor"},
{"Messqualität", "Calidad de medición"},
{"Letzter Empfang", "Última recepción"},
{"Letzte Messung", "Última medición"},
{"Füllhöhe", "Altura de llenado"},
{"Jetzt messen", "Medir ahora"},
{"Heiß", "Caliente"},
{"Heizung aus", "Calefacción apagada"},
{"  ·  Boiler ", "  ·  Calentador"},
{"Noch kein Status vom Bedienteil – bitte kurz warten.", "Aún no hay estado del panel de control – espere un momento."},
{"Modus", "Modo"},
{"Boiler", "Calentador"},
{"Eco 40°", "Eco 40°"},
{"Heiß 60°", "Caliente 60°"},
{"Gas", "Gas"},
{"Elektro", "Eléctrico"},
{"1 kW", "1 kW"},
{"2 kW", "2 kW"},
{"3 kW", "3 kW"},
{"Energie", "Energía"},
{"Mix 900 W", "Mixto 900 W"},
{"Mix 1800 W", "Mixto 1800 W"},
{"Elektro 900 W", "Eléctrico 900 W"},
{"Elektro 1800 W", "Eléctrico 1800 W"},
{"Elektro aus", "Eléctrico apagado"},
{"Innen ", "Interior"},
{"   ·   Außen ", "   ·   Exterior"},
{"   ·   Wasser ", "   ·   Agua"},
{"   ·   Glykol ", "   ·   Glicol"},
{"   ·   %.1f V", "   ·   %.1f V"},
{"Diese Heizung ist in der Firmware nicht eingeschaltet.", "Esta calefacción no está activada en el firmware."},
{"Sensor nicht eingerichtet", "Sensor sin configurar"},
{"misst …", "midiendo …"},
{"nicht eingerichtet", "sin configurar"},
{"in der Firmware ausgeschaltet", "desactivado en el firmware"},
{"Sonden %d/%d", "Sondas %d/%d"},
{"Sonden unplausibel", "Sondas incoherentes"},
{"Der Satellit meldet diesen Anschluss gerade nicht.", "El satélite no informa de esta conexión en este momento."},
{"Noch keine Geräte – zuerst Victron, Cerbo GX, Gas oder Akkus einrichten.", "Aún no hay dispositivos – configure primero Victron, Cerbo GX, gas o baterías."},
{"Verbinde das Panel mit deinem WLAN (dort, wo auch der Cerbo GX ist). Victron-Geräte, Gasflaschen und Akkus per Bluetooth laufen auch ohne WLAN.", "Conecte el panel a su WiFi (donde también está el Cerbo GX). Los dispositivos Victron, las botellas de gas y las baterías por Bluetooth funcionan también sin WiFi."},
{"Verbinde das Panel mit deinem Heimnetz – oder lass es im Router-Modus ein eigenes WLAN für deinen Zigbee-Hub öffnen.", "Conecte el panel a su Wi-Fi de casa – o deje que abra su propio Wi-Fi para su hub Zigbee en modo router."},
{"MQTT ist eingeschaltet, aber es ist noch kein Broker eingerichtet. Unter Einstellungen → MQTT die Adresse eintragen, den eingebauten Broker einschalten oder MQTT ausschalten, wenn du es nicht brauchst.", "MQTT está activado, pero aún no hay ningún broker configurado. En Ajustes → MQTT introduzca la dirección, active el broker integrado o desactive MQTT si no lo necesita."},
{"Richte Victron-Geräte, den Cerbo GX, Gasflaschen oder Akkus ein – sobald sie Werte liefern, erscheinen ihre Kacheln von selbst. Anordnen geht im Browser-Editor.", "Configure dispositivos Victron, el Cerbo GX, botellas de gas o baterías – en cuanto den valores, sus mosaicos aparecen solos. La disposición se hace en el editor del navegador."},
{"Akkus", "Baterías"},
{"Füllstand", "Nivel"},
{"Sensor-Batterie", "Batería del sensor"},
{"%d von 3", "%d de 3"},
{"Verbindung", "Conexión"},
{"WLAN: ", "WiFi: "},
{"Passwort: ", "Contraseña: "},
{"Einrichten im Browser:", "Configurar en el navegador:"},
{"Tailscale: ", "Tailscale: "},
{"MQTT verbunden", "MQTT conectado"},
{"MQTT nicht verbunden", "MQTT no conectado"},
{"MQTT aus", "MQTT apagado"},
{"  ·  raus ", "  ·  salida "},
{"Ladestrom (max.)", "Corriente de carga (máx.)"},
{"Netzstrom-Begrenzung", "Límite de corriente de red"},
{"Einschalten", "Encender"},
{"Ausschalten", "Apagar"},
{"E%d", "E%d"},
{"Fehler – nur Ausschalten", "Error – solo apagar"},
{"Soll rechts (antippen: links)", "Objetivo derecha (tocar: izquierda)"},
{"Soll links (antippen: rechts)", "Objetivo izquierda (tocar: derecha)"},
{"innen ", "dentro "},
{"jetzt ", "ahora "},
{"Die Heizung meldet einen Fehler – nur Ausschalten ist möglich.", "La calefacción informa de un error – solo se puede apagar."},
{"Das ging nicht.", "No funcionó."},
{"Geste %s, Datenseiten %d, Seite %d", "Gesto %s, páginas de datos %d, página %d"},
{"Nur Anzeige.", "Solo visualización."},
{"Das Panel hängt im WLAN – z. B. dort, wo auch der Cerbo GX ist.", "El panel está en el WiFi – p. ej. donde también está el Cerbo GX."},
{"Das Panel öffnet ein eigenes WLAN – Editor per Handy, kein Heimnetz nötig.", "El panel abre su propio WiFi – editor desde el móvil, sin red doméstica."},
{"Eigenes WLAN plus Heimnetz mit Internet-Weiterleitung.", "WiFi propio más WiFi de camping con reenvío a Internet."},
{"Kein WLAN: mehr Speicher, Bluetooth läuft ungestört. Kein Cerbo, kein Editor.", "Sin WiFi: más memoria, el Bluetooth funciona sin interferencias. Sin Cerbo, sin editor."},
{"Unter diesem Namen findest du das Panel im WLAN. Änderung gilt nach einem Neustart.", "Con este nombre encontrará el panel en el WiFi. El cambio se aplica tras un reinicio."},
{"8 bis 63 Zeichen. Änderung gilt nach einem Neustart.", "De 8 a 63 caracteres. El cambio se aplica tras un reinicio."},
{"Funkkanal des Panel-WLANs (1–13).", "Canal de radio del WiFi del panel (1–13)."},
{"Mit dem Handy dieses WLAN wählen – der Editor ist dann unter http://192.168.4.1/ erreichbar.", "Elija este WiFi con el móvil – el editor estará en http://192.168.4.1/."},
{"Wie in Zigbee2MQTT unter mqtt.base_topic – meistens zigbee2mqtt.", "Como en Zigbee2MQTT en mqtt.base_topic – normalmente zigbee2mqtt."},
{"Eingebauter Broker an (Port 1883).", "Broker integrado activado (puerto 1883)."},
{"Eingebauter Broker aus.", "Broker integrado desactivado."},
{"Geräte aus MQTT-Discovery werden gesucht.", "Buscando dispositivos de MQTT Discovery."},
{"MQTT-Discovery ist aus.", "MQTT Discovery está desactivado."},
{"ESPHome, Tasmota & Co.", "ESPHome, Tasmota y otros"},
{"Geräte aus MQTT-Discovery anzeigen", "Mostrar dispositivos de MQTT Discovery"},
{"Geräte, die sich am Broker per Home-Assistant-Discovery melden (ESPHome mit „mqtt:“, Tasmota …), erscheinen wie Satelliten in der Geräteliste – eigene Gruppe je Gerät.", "Los dispositivos que se anuncian en el broker con Home Assistant Discovery (ESPHome con «mqtt:», Tasmota …) aparecen como satélites en la lista de dispositivos – un grupo por dispositivo."},
{" Gefunden: %u Werte von %u Geräten.", " Encontrados: %u valores de %u dispositivos."},
{"Shelly (MQTT)", "Shelly (MQTT)"},
{"Shelly-Schalter und -Dimmer über einen MQTT-Broker. In der Shelly-App bzw. Weboberfläche MQTT einschalten und denselben Broker eintragen – die Shellys erscheinen dann als Geräte.", "Interruptores y reguladores Shelly mediante un broker MQTT. Active MQTT en la app o interfaz web de Shelly e introduzca el mismo broker – los Shellys aparecen entonces como dispositivos."},
{"Derselbe Broker, den auch Zigbee2MQTT benutzt – beim SMHUB Nano der eingebaute Mosquitto. Dort unter MQTT „Allow External“ einschalten, damit das Panel sich verbinden darf.", "El mismo bróker que usa Zigbee2MQTT – en el SMHUB Nano el Mosquitto integrado. Active allí «Allow External» en MQTT para que el panel pueda conectarse."},
{"Eingebauter Broker (dieses Panel)", "Broker integrado (este panel)"},
{"Shellys mit diesem Panel verbinden: Server %s, Port 1883%s.", "Conecte los Shellys a este panel: servidor %s, puerto 1883%s."},
{", Benutzer und Passwort wie im Editor", ", usuario y contraseña como en el editor"},
{"Geräte mit diesem Panel verbinden: Server %s, Port 1883%s.", "Conecte los dispositivos a este panel: servidor %s, puerto 1883%s."},
{"MQTT ist aus: keine Shellys. Victron, Cerbo GX, Gas und Akkus laufen weiter.", "MQTT está apagado: sin Shellys. Victron, Cerbo GX, gas y baterías siguen funcionando."},
{"MQTT ist aus: keine Zigbee-Geräte, kein Cerbo über den Broker. Bluetooth-Geräte und Satelliten per UDP/Bluetooth laufen weiter. Spart Speicher und Funkzeit.", "MQTT está apagado: sin dispositivos Zigbee, sin Cerbo por el broker. Los dispositivos Bluetooth y los satélites por UDP/Bluetooth siguen funcionando. Ahorra memoria y tiempo de radio."},
{"Name in Zigbee2MQTT: ", "Nombre en Zigbee2MQTT:"},
{"Shelly ", "Shelly "},
{"). Der Name gilt nur für dieses Panel.", "). El nombre solo vale para este panel."},
{"Shelly per Bluetooth ", "Shelly por Bluetooth "},
{"WLED „", "WLED «"},
{"Noch keine Geräte mit Werten.", "Aún no hay dispositivos con valores."},
{"Noch keine Geräte von Zigbee2MQTT empfangen.", "Aún no se han recibido dispositivos de Zigbee2MQTT."},
{"Fehlende Geräte wurden ergänzt.", "Se añadieron los dispositivos que faltaban."},
{"Alles neu anordnen?", "¿Reordenar todo?"},
{"Alle Kacheln werden neu verteilt. Eigene Positionen und Größen gehen dabei verloren, Namen bleiben erhalten.", "Todos los mosaicos se redistribuyen. Se pierden las posiciones y tamaños propios, los nombres se mantienen."},
{"Neu anordnen", "Reordenar"},
{"Kacheln wurden neu verteilt.", "Mosaicos redistribuidos."},
{"Tippe auf ein Gerät, um seinen Namen zu ändern. Anordnen, Icons und Größen gehen bequemer im Browser-Editor.", "Toque un dispositivo para cambiar su nombre. Ordenar, iconos y tamaños es más cómodo en el editor del navegador."},
{"Fehlende ergänzen", "Añadir los que faltan"},
{"Alles neu anordnen", "Reordenar todo"},
{"Noch keine Shellys gefunden.", "Aún no se han encontrado Shellys."},
{"Shellys: unter „Shelly (MQTT)“ einschalten.", "Shellys: activar en «Shelly (MQTT)»."},
{"Dieser Sensor ist schon eingerichtet.", "Este sensor ya está configurado."},
{"Name der Gasflasche", "Nombre de la bombona"},
{"Bluetooth-Adresse ", "Dirección Bluetooth"},
{". Zum Beispiel „Flasche links“ oder „Reserve“.", ". Por ejemplo «Bombona izquierda» o «Reserva»."},
{"Eingerichtet. Die erste Messung folgt, sobald sich der Sensor meldet.", "Configurado. La primera medición llega en cuanto el sensor informe."},
{"Es sind schon vier Gasflaschen eingerichtet.", "Ya hay cuatro bombonas configuradas."},
{"Suche läuft. Der Sensor sendet nur alle paar Minuten – bitte etwas Geduld.", "Buscando. El sensor solo emite cada pocos minutos – tenga paciencia."},
{"Messung angefordert.", "Medición solicitada."},
{"Name des Tanks", "Nombre del depósito"},
{". Den Flaschentyp wählst du danach in der Detailansicht.", ". El tipo de bombona se elige después en la vista de detalle."},
{"Tank ", "Depósito"},
{"Eingerichtet. Antippen, um den Flaschentyp zu wählen (vorgegeben: 11 kg).", "Configurado. Toque para elegir el tipo de bombona (por defecto: 11 kg)."},
{"Es sind schon vier Mopeka-Sensoren eingerichtet.", "Ya hay cuatro sensores Mopeka configurados."},
{"Suche läuft. Am Sensor kurz die Sync-Taste drücken, dann ist er leicht zu erkennen.", "Buscando. Pulse brevemente el botón de sincronización del sensor para reconocerlo fácilmente."},
{"Pro Check, Pro Plus, Pro Universal, H2O, TD40 und die älteren Standard-Sensoren. Sie senden ihre Werte laufend – das Panel hört nur mit, die Mopeka-App bleibt nutzbar.", "Pro Check, Pro Plus, Pro Universal, H2O, TD40 y los antiguos sensores Standard. Envían sus valores continuamente – el panel solo escucha, la app de Mopeka sigue funcionando."},
{"Noch kein Mopeka-Sensor eingerichtet.", "Aún no hay ningún sensor Mopeka configurado."},
{"Suche läuft …", "Buscando …"},
{"Mopeka suchen", "Buscar Mopeka"},
{"Gefundene Mopeka-Sensoren (Suche läuft …)", "Sensores Mopeka encontrados (buscando …)"},
{"Gefundene Mopeka-Sensoren", "Sensores Mopeka encontrados"},
{"Noch nichts gefunden. Sync-Taste am Sensor drücken.", "Nada encontrado todavía. Pulse el botón de sincronización del sensor."},
{"Taste gedrückt, ", "botón pulsado,"},
{"eingerichtet, ", "configurado,"},
{"Jetzt am Bedienteil im Fahrzeug „CONNECTION“ drücken – du hast 3 Minuten.", "Pulse ahora «CONNECTION» en la unidad de control del vehículo – tiene 3 minutos."},
{"Kopplung lösen?", "¿Desemparejar?"},
{"Das Panel trennt sich von der Hymer-SCU. Zum erneuten Verbinden musst du neu koppeln.", "El panel se desconecta de la SCU de Hymer. Para volver a conectar hay que emparejar de nuevo."},
{"Lösen", "Desemparejar"},
{"Jetzt am iNet X „Gerät hinzufügen“ öffnen – du hast 3 Minuten.", "Abra ahora «Añadir dispositivo» en el iNet X – tiene 3 minutos."},
{"Das Panel trennt sich vom iNet X. Zum erneuten Verbinden musst du neu koppeln.", "El panel se desconecta del iNet X. Para volver a conectar hay que emparejar de nuevo."},
{"Die Uhrzeit geht beim nächsten Abruf ans CP Plus.", "La hora se envía al CP Plus en su próxima consulta."},
{"Das Panel kennt die Uhrzeit noch nicht.", "El panel aún no conoce la hora."},
{"Truma CP Plus (LIN-Bus)", "Truma CP Plus (bus LIN)"},
{" (LIN-Bus)", " (bus LIN)"},
{"Truma iNet X (Bluetooth)", "Truma iNet X (Bluetooth)"},
{"Uhr ans CP Plus", "Hora al CP Plus"},
{"Kopplung läuft …", "Emparejando …"},
{"iNet X neu koppeln", "Volver a emparejar iNet X"},
{"iNet X koppeln", "Emparejar iNet X"},
{"Kopplung lösen", "Desemparejar"},
{"CP Plus: Nach dem Anschließen am CP Plus einmal „PR SET“ > Init ausführen, damit es das Panel als iNet Box anmeldet. ", "CP Plus: tras conectarlo, ejecute una vez «PR SET» > Init en el CP Plus para que registre el panel como iNet Box."},
{"Alde: LIN-Leitung an die gelbe RJ12-Buchse (Pin 4, Masse Pin 2). Modell, Pins und Baudrate stehen in platformio.ini unter [alde]. ", "Alde: cable LIN a la toma RJ12 amarilla (pin 4, masa pin 2). Modelo, pines y baudios se ajustan en platformio.ini en [alde]."},
{"iNet X: Erst hier „Koppeln“ tippen, dann am Bedienteil „Gerät hinzufügen“ öffnen. Das iNet X merkt sich höchstens vier Geräte.", "iNet X: toque primero aquí «Emparejar» y luego abra «Añadir dispositivo» en el panel de control. El iNet X recuerda como máximo cuatro dispositivos."},
{"%s · %u Gerät(e) · %s", "%s · %u dispositivo(s) · %s"},
{"online", "en línea"},
{"Weboberfläche: http://", "Interfaz web: http://"},
{"Per Bluetooth verbunden (ohne IP). Seine Weboberfläche: WLAN „SOC-Satellite-…“, dann 4.3.2.1.", "Conectado por Bluetooth (sin IP). Su interfaz web: WiFi «SOC-Satellite-…», luego 4.3.2.1."},
{"Keine IP gemeldet – Weboberfläche über sein eigenes WLAN „SOC-Satellite-…“.", "No se ha comunicado IP – interfaz web por su propio WiFi «SOC-Satellite-…»."},
{"Entfernen nimmt ihn aus der Liste, seine Kacheln bleiben leer. Sendet er weiter, taucht er wieder auf – dann am Satelliten die Sendewege abschalten oder ein anderes Bluetooth-Passwort setzen.", "Quitar lo elimina de la lista, sus mosaicos quedan vacíos. Si sigue enviando, vuelve a aparecer – entonces desactive en el satélite las vías de envío o ponga otra contraseña Bluetooth."},
{"%s · %u Kachel(n)%s%s", "%s · %u mosaico(s)%s%s"},
{"Noch keine IP gemeldet.", "Aún no se ha comunicado IP."},
{"Welche Kacheln es zeigt: im Editor dieses Panels (Reiter Zusatzdisplays) oder in seiner eigenen Weboberfläche. Entfernen nimmt es aus der Liste – solange es läuft, meldet es sich wieder an.", "Qué mosaicos muestra: en el editor de este panel (pestaña Pantallas adicionales) o en su propia interfaz web. Quitar lo elimina de la lista – mientras funcione, se vuelve a registrar."},
{"Bluetooth-Passwort der Satelliten", "Contraseña Bluetooth de los satélites"},
{"Gilt für alle Satelliten. Am Satelliten dasselbe Passwort in seiner Weboberfläche eintragen – nur dann nimmt das Panel ihn per Bluetooth auf.", "Vale para todos los satélites. Introduce la misma contraseña en la interfaz web del satélite – solo así el panel lo acepta por Bluetooth."},
{"Passwort gespeichert.", "Contraseña guardada."},
{"Satelliten brauchen WLAN – am Panel ist „WLAN aus“ eingestellt.", "Los satélites necesitan WiFi – en el panel está ajustado «WiFi apagado»."},
{"Suche läuft – noch %u:%02u. Am Satelliten die BOOT-Taste 3 s halten (oder 3× schnell aus/ein).", "Búsqueda en curso – quedan %u:%02u. En el satélite mantenga la tecla BOOT 3 s (o apague/encienda 3× rápido)."},
{"Satelliten", "Satélites"},
{"Eigene ESP32 mit Sensoren und Relais im Fahrzeug. Sie senden per UDP im WLAN direkt ans Panel (oder über einen MQTT-Broker) – ihre Geräte erscheinen hier und im Editor wie eigene.", "ESP32 propios con sensores y relés en el vehículo. Envían por UDP en el WiFi directamente al panel (o mediante un broker MQTT) – sus dispositivos aparecen aquí y en el editor como propios."},
{"Satelliten-Passwort", "Contraseña de satélites"},
{"Noch kein Satellit gehört.", "Aún no se ha detectado ningún satélite."},
{"Zusatzdisplays", "Pantallas adicionales"},
{"Neuen Satelliten hinzufügen", "Añadir nuevo satélite"},
{"%d dBm · antippen zum Einrichten", "%d dBm · tocar para configurar"},
{"Suche", "Buscar"},
{"Am Panel ist „WLAN aus“ eingestellt – Satelliten brauchen WLAN.", "En el panel está ajustado «WiFi apagado» – los satélites necesitan WiFi."},
{"Der Sensor erlaubt nur eine Verbindung gleichzeitig: Ist gerade die Truma-App oder der Victron GX verbunden, misst das Panel beim nächsten Durchgang.", "El sensor solo admite una conexión a la vez: si la app Truma o el Victron GX están conectados, el panel mide en la siguiente pasada."},
{"Der Sensor erlaubt nur eine Verbindung gleichzeitig: Ist gerade die Truma-App, Home Assistant oder der Victron GX verbunden, misst das Panel beim nächsten Durchgang.", "El sensor solo permite una conexión a la vez: si la app de Truma, Home Assistant o el Victron GX están conectados, el panel mide en la siguiente ronda."},
{"Noch keine Gasflasche eingerichtet.", "Aún no hay ninguna bombona configurada."},
{"Truma suchen", "Buscar Truma"},
{"Alle jetzt messen", "Medir todo ahora"},
{"Gefundene Sensoren (Suche läuft …)", "Sensores encontrados (buscando …)"},
{"Gefundene Sensoren", "Sensores encontrados"},
{"Noch nichts gefunden. Der Sensor muss in Reichweite sein.", "Nada encontrado todavía. El sensor debe estar al alcance."},
{"LevelControl ", "LevelControl "},
{"Messen", "Medición"},
{"Abfrage alle", "Consultar cada"},
{"15 Minuten", "15 minutos"},
{"60 Minuten", "60 minutos"},
{"Häufigeres Messen kostet die Batterie des Sensors mehr.", "Medir con más frecuencia gasta más la batería del sensor."},
{"Hymer Connect", "Hymer Connect"},
{"Licht, Batterie, Tanks und Schalter direkt von der SCU im Fahrzeug (Hymer, Bürstner, Dethleffs, Eriba, LMC …) – per Bluetooth, ohne Cloud.", "Luz, batería, depósitos e interruptores directamente de la SCU del vehículo (Hymer, Bürstner, Dethleffs, Eriba, LMC …) – por Bluetooth, sin nube."},
{"SCU im Fahrzeug suchen und verbinden", "Buscar y conectar la SCU del vehículo"},
{"SCU (Bluetooth)", "SCU (Bluetooth)"},
{"Neu koppeln", "Emparejar de nuevo"},
{"Hymer koppeln", "Emparejar Hymer"},
{"Erst hier „Hymer koppeln“ tippen, dann am Bedienteil im Fahrzeug „CONNECTION“ drücken (3 Minuten Zeit). Die Werte stehen danach im Editor wie die eines Satelliten namens „Hymer“ und lassen sich aufs Panel ziehen.", "Primero toque aquí «Emparejar Hymer», luego pulse «CONNECTION» en la unidad de control del vehículo (3 minutos). Los valores aparecerán en el editor como los de un satélite llamado «Hymer» y se pueden arrastrar al panel."},
{"Gefundene Geräte", "Dispositivos encontrados"},
{"Suche läuft … Die SCU muss in Reichweite und eingeschaltet sein.", "Búsqueda en curso … La SCU debe estar al alcance y encendida."},
{" · Hymer", " · Hymer"},
{"Gerät antippen, dann am Bedienteil „CONNECTION“ drücken.", "Toque el dispositivo y luego pulse «CONNECTION» en la unidad de control."},
{"Schalter und Lichter: Zeile antippen zum Umschalten.", "Interruptores y luces: toque la línea para conmutar."},
{"Box gewählt – verbinde …", "Caja elegida – conectando …"},
{"Andere Box wählen", "Elegir otra caja"},
{"Die gemerkte HobbyConnect-Box vergessen und neu suchen?", "¿Olvidar la caja HobbyConnect guardada y buscar de nuevo?"},
{"Vergessen", "Olvidar"},
{"RX-Pin (GPIO)", "Pin RX (GPIO)"},
{"TX-Pin (GPIO)", "Pin TX (GPIO)"},
{"GPIO, an dem die Sendeleitung des RS232-Wandlers (TXD) hängt; leer = keiner", "GPIO al que está conectada la línea de emisión del convertidor RS232 (TXD); vacío = ninguno"},
{"GPIO zur Empfangsleitung des RS232-Wandlers (RXD); leer = keiner", "GPIO de la línea de recepción del convertidor RS232 (RXD); vacío = ninguno"},
{"Gerade nicht schaltbar (nicht verbunden; Hauptschalter nur über das Kabel).", "No se puede conmutar ahora (no conectado; interruptor principal solo por cable)."},
{"Noch keine Werte – erst verbinden.", "Aún no hay valores – conecte primero."},
{"Kacheln angelegt (vorhandene bleiben).", "Mosaicos creados (los existentes se mantienen)."},
{"Wohnwagen und Reisemobile von Hobby: Licht, Bordbatterie, Wasser, Heizung, Kühlschrank und Klima – per Bluetooth über die HobbyConnect-Box oder per Kabel direkt am Steuergerät (LSG, CI-BUS).", "Caravanas y autocaravanas Hobby: luz, batería de servicio, agua, calefacción, nevera y clima – por Bluetooth mediante la caja HobbyConnect o por cable directamente en la centralita (LSG, CI-BUS)."},
{"HobbyConnect-Box", "Caja HobbyConnect"},
{"Box im Fahrzeug per Bluetooth verbinden", "Conectar la caja del vehículo por Bluetooth"},
{"Box (Bluetooth)", "Caja (Bluetooth)"},
{"Adresse", "Dirección"},
{"Suche läuft … Die Box muss eingeschaltet und in Reichweite sein; die Hobby-App auf dem Handy vorher trennen.", "Búsqueda en curso … La caja debe estar encendida y al alcance; desconecte antes la app Hobby del móvil."},
{"HobbyConnect", "HobbyConnect"},
{"CI-BUS am LSG (Kabel)", "CI-BUS en la centralita (cable)"},
{"Ersetzt die Box: RS232-Wandler an einer seriellen Schnittstelle", "Sustituye la caja: convertidor RS232 en una interfaz serie"},
{"UART%d", "UART%d"},
{"Schnittstelle", "Interfaz"},
{"GPIO ", "GPIO "},
{"RX-Pin", "Pin RX"},
{"TX-Pin", "Pin TX"},
{"Das LSG spricht RS232 (±12 V): nur über einen RS232-TTL-Wandler (z. B. MAX3232, 3,3 V) anschließen, 115200 Baud. Waveshare 7\": UART-Stiftleiste (GPIO 15/16). Die Nummern der Werte holt das Panel selbst vom LSG.", "La centralita habla RS232 (±12 V): conéctela solo mediante un convertidor RS232-TTL (p. ej. MAX3232, 3,3 V), 115200 baudios. Waveshare 7\": regleta UART (GPIO 15/16). Los números de los valores los obtiene el panel de la centralita."},
{"Achtung: UART%d benutzt das Zigbee-Modul – bitte eine andere wählen.", "Atención: UART%d lo usa el módulo Zigbee – elija otro."},
{"Kacheln anlegen", "Crear mosaicos"},
{"Schalter und Lichter: Zeile antippen. Im Editor stehen die Werte in der Geräteliste unter „Hobby“, die Bordbatterie als Batteriewächter.", "Interruptores y luces: toque la línea. En el editor los valores están en la lista de dispositivos bajo «Hobby», la batería de servicio como monitor de batería."},
{"S-BC gewählt – verbinde und kopple …", "S-BC elegido – conectando y emparejando …"},
{"Anderen S-BC wählen", "Elegir otro S-BC"},
{"Den gemerkten Bluetooth Connector vergessen und neu suchen?", "¿Olvidar el Bluetooth Connector guardado y buscar de nuevo?"},
{"Adresse des S-BC", "Dirección del S-BC"},
{"Bluetooth-Adresse, z. B. aa:bb:cc:dd:ee:ff – wenn die Suche den S-BC nicht findet", "Dirección Bluetooth, p. ej. aa:bb:cc:dd:ee:ff – si la búsqueda no encuentra el S-BC"},
{"Adresse im Format aa:bb:cc:dd:ee:ff eingeben.", "Introduzca la dirección en el formato aa:bb:cc:dd:ee:ff."},
{"Kopplungs-PIN", "PIN de emparejamiento"},
{"PIN des S-BC (ab Werk 173928); leer = Standard", "PIN del S-BC (de fábrica 173928); vacío = estándar"},
{"GPIO, an dem die Sendeleitung (TXD, RJ11 Pin 1) des Votronic-Geräts hängt; leer = keiner", "GPIO al que va la línea de envío (TXD, RJ11 pin 1) del aparato Votronic; vacío = ninguno"},
{"Batteriecomputer und Smart Shunt, Solarregler (SR/MPP), Ladegeräte (VBCS, VAC) und Ladebooster (VCC) von Votronic – per Bluetooth über den Bluetooth Connector S-BC oder per Kabel an der Display-Buchse eines Geräts. Nur Anzeige, das Panel stellt an den Geräten nichts ein. Noch nicht an echten Geräten getestet.", "Ordenador de batería y Smart Shunt, reguladores solares (SR/MPP), cargadores (VBCS, VAC) y cargadores DC-DC (VCC) de Votronic – por Bluetooth mediante el Bluetooth Connector S-BC o por cable en la toma de display de un aparato. Solo lectura, el panel no ajusta nada en los aparatos. Aún no probado con aparatos reales."},
{"Bluetooth Connector S-BC", "Bluetooth Connector S-BC"},
{"Batteriecomputer und Solarregler per Bluetooth", "Ordenador de batería y regulador solar por Bluetooth"},
{"von Hand eingeben", "introducir a mano"},
{"Suche läuft … Der S-BC muss Strom haben und in Reichweite sein; die Votronic-App auf dem Handy vorher trennen.", "Búsqueda en curso … El S-BC debe tener corriente y estar al alcance; desconecte antes la app Votronic del móvil."},
{"Erstes Koppeln: am S-BC die Taste kurz drücken, dann verbindet sich das Panel – leuchten beide LEDs, hat es geklappt. Die PIN ist ab Werk 173928.", "Primer emparejamiento: pulse brevemente la tecla del S-BC, luego el panel se conecta – si se encienden ambos LED, ha funcionado. El PIN de fábrica es 173928."},
{"Display-Link (Kabel)", "Display-Link (cable)"},
{"Display-Buchse eines Votronic-Geräts an einer seriellen Schnittstelle", "Toma de display de un aparato Votronic en una interfaz serie"},
{"Westernstecker RJ11 (6-polig): Pin 1 TXD an den RX-Pin, Pin 6 GND an GND. Pin 3 frei lassen, Pin 2 (VBAT+) nicht zur Versorgung nutzen. 1000 Baud, nur Empfang. Pegel vorher messen – über 3,3 V einen Spannungsteiler davor.", "Conector RJ11 (6 polos): pin 1 TXD al pin RX, pin 6 GND a GND. Deje libre el pin 3, no use el pin 2 (VBAT+) para alimentar. 1000 baudios, solo recepción. Mida antes el nivel – por encima de 3,3 V ponga un divisor de tensión."},
{"Achtung: diese Schnittstelle benutzt schon Hobby (CI-BUS).", "Atención: esta interfaz ya la usa Hobby (CI-BUS)."},
{"Im Editor stehen die Geräte in der Geräteliste wie Victron-Geräte (Batteriewächter, Solarregler …).", "En el editor los aparatos aparecen en la lista de dispositivos como los de Victron (monitor de batería, regulador solar …)."},
{"Zigbee-Geräte (Lampen, Steckdosen, Sensoren) direkt am Panel – über das Funkmodul ESP32-H2 im Steckplatz auf der Rückseite, ohne Zigbee2MQTT und ohne Broker.", "Dispositivos Zigbee (lámparas, enchufes, sensores) directamente en el panel – mediante el módulo de radio ESP32-H2 en la ranura trasera, sin Zigbee2MQTT y sin broker."},
{"Füllstand per Bluetooth. Wähle, welche Geräte das Panel auswerten soll – was aus ist, wird nicht gesucht und belastet Funk und WLAN nicht.", "Nivel de llenado por Bluetooth. Elija qué dispositivos debe evaluar el panel – lo que está apagado no se busca y no carga la radio ni el WiFi."},
{"Gas und Heizung", "Gas y calefacción"},
{"Füllstand und Heizung per Bluetooth. Wähle, welche Geräte das Panel auswerten soll – was aus ist, wird nicht gesucht und belastet Funk und WLAN nicht.", "Niveles y calefacción por Bluetooth. Elija qué dispositivos debe leer el panel – los desactivados no se buscan y no cargan la radio ni el Wi-Fi."},
{"Gasflaschen, bis zu vier", "Bombonas de gas, hasta cuatro"},
{"Gas- und Tanksensoren, bis zu vier", "Sensores de gas y depósito, hasta cuatro"},
{"Heizung, Boiler und Klima über das Bedienteil", "Calefacción, calentador y climatización mediante el panel de control"},
{"Kachel anlegen?", "¿Crear mosaico?"},
{"Soll „", "¿Debe «"},
{"“ als Kachel auf den Hauptbildschirm?", "» ir como mosaico a la pantalla principal?"},
{"Kachel anlegen", "Crear mosaico"},
{"Kachel angelegt. Position und Größe änderst du im Editor.", "Mosaico creado. La posición y el tamaño se cambian en el editor."},
{"Dieses Gerät ist schon eingerichtet.", "Este dispositivo ya está configurado."},
{"Schlüssel für ", "Clave para"},
{"32 Zeichen aus VictronConnect: Einstellungen > Produktinfo > Instant Readout > Details anzeigen.", "32 caracteres de VictronConnect: Ajustes > Información del producto > Instant Readout > Mostrar detalles."},
{"Eingerichtet. Die Werte erscheinen in wenigen Sekunden.", "Configurado. Los valores aparecen en pocos segundos."},
{"Es sind schon sechs Victron-Geräte eingerichtet.", "Ya hay seis dispositivos Victron configurados."},
{"Suche läuft. Victron-Geräte erscheinen meist nach wenigen Sekunden.", "Buscando. Los dispositivos Victron suelen aparecer en pocos segundos."},
{"Super B verlangt beim Koppeln eine PIN – sie steht auf dem Akku bzw. in der Anleitung.", "Super B pide un PIN al emparejar – está en la batería o en el manual."},
{"Nur nötig, wenn der Akku beim Koppeln eine PIN verlangt (steht auf dem Akku bzw. in der Anleitung). Meist leer lassen. Später änderbar: Akku antippen > PIN.", "Solo necesario si la batería pide un PIN al emparejar (está en la batería o en el manual). Normalmente déjelo vacío. Se puede cambiar después: tocar la batería > PIN."},
{"Eingerichtet – das Panel verbindet sich gleich.", "Configurado – el panel se conecta en seguida."},
{"Eingerichtet – das Panel koppelt gleich mit PIN.", "Configurado – el panel se empareja en seguida con PIN."},
{"Name der Power Station", "Nombre de la Power Station"},
{"Name des Sensors", "Nombre del sensor"},
{"Name des Akkus", "Nombre de la batería"},
{"Zum Beispiel „Kühlschrank“ oder „Frischwasser“.", "Por ejemplo «Nevera» o «Agua limpia»."},
{"Zum Beispiel „Standheizung“. Die App des Herstellers vorher schließen – das Gerät spricht nur mit einem Gerät.", "Por ejemplo «Calefactor estacionario». Cierre antes la app del fabricante – el dispositivo solo habla con un aparato."},
{"Zum Beispiel „Bordbatterie“. Die App des Herstellers vorher schließen – der Akku spricht nur mit einem Gerät.", "Por ejemplo «Batería de servicio». Cierre antes la app del fabricante – la batería solo habla con un aparato."},
{"Kein Platz mehr – es sind schon so viele Bluetooth-Geräte eingerichtet, wie möglich sind.", "No queda espacio – ya están configurados todos los dispositivos Bluetooth posibles."},
{"Suche läuft (1 Minute). Die App des Herstellers vorher schließen.", "Búsqueda en curso (1 minuto). Cierre antes la app del fabricante."},
{"EcoFlow-Benutzer-ID", "ID de usuario de EcoFlow"},
{"Die Benutzer-ID des EcoFlow-Kontos, an das die Power Station gebunden ist. Bequemer: im Editor unter „Power Stations“ mit E-Mail und Passwort anmelden – dann wird sie automatisch eingetragen. Leer = löschen.", "El ID de usuario de la cuenta EcoFlow a la que está vinculada la Power Station. Más cómodo: inicie sesión en el editor en «Power Stations» con correo y contraseña – se introduce automáticamente. Vacío = borrar."},
{"Benutzer-ID gelöscht.", "ID de usuario borrado."},
{"Benutzer-ID gespeichert.", "ID de usuario guardado."},
{"Power Stations", "Power Stations"},
{"Bluetti, Allpowers, Anker SOLIX und EcoFlow per Bluetooth – ungetestet. Die App des Herstellers vorher schließen; Anker: beim ersten Verbinden ggf. die Taste an der Power Station drücken. Antippen zeigt alle Werte; dort lassen sich AC- und DC-Ausgang ein- und ausschalten.", "Bluetti, Allpowers, Anker SOLIX y EcoFlow por Bluetooth – sin probar. Cierre antes la app del fabricante; Anker: al conectar por primera vez quizá haya que pulsar la tecla de la Power Station. Tocar muestra todos los valores; allí se pueden encender y apagar las salidas AC y DC."},
{"Sensoren", "Sensores"},
{"Bluetooth-Sensoren – ungetestet: Ruuvi, SwitchBot (Meter, Meter Plus, Outdoor), BTHome (Shelly BLU, Xiaomi mit pvvx-Firmware …), Simarine STRx und SuperSense-Tankmodul. Sie senden nur, das Panel hört zu. Verschlüsselte BTHome- und Simarine-Sensoren brauchen den Schlüssel (32 Zeichen) als PIN.", "Sensores Bluetooth – sin probar: Ruuvi, SwitchBot (Meter, Meter Plus, Outdoor), BTHome (Shelly BLU, Xiaomi con firmware pvvx …), Simarine STRx y módulo de depósito SuperSense. Solo emiten, el panel escucha. Los sensores BTHome y Simarine cifrados necesitan la clave (32 caracteres) como PIN."},
{"Dieselheizung und Kühlbox", "Calefactor diésel y nevera portátil"},
{"Akkus (BMS)", "Baterías (BMS)"},
{"Akkus mit eigenem Bluetooth-BMS. Die App des Herstellers vorher schließen – der Akku spricht nur mit einem Gerät. Das Panel liest nur Werte und schaltet am Akku nichts.", "Baterías con BMS Bluetooth propio. Cierre antes la app del fabricante – la batería solo habla con un aparato. El panel solo lee valores y no conmuta nada en la batería."},
{"China-Dieselheizungen (Vevor, Hcalory, HeaterCC/AirHeater) und Kompressor-Kühlboxen (Alpicool, IceCube/Plug-in Festivals, Bodega, Brass Monkey) – ungetestet. Bedienen im Fenster der Kachel.", "Calefactores diésel chinos (Vevor, Hcalory, HeaterCC/AirHeater) y neveras de compresor (Alpicool, IceCube/Plug-in Festivals, Bodega, Brass Monkey) – sin probar. Manejo en la ventana del mosaico."},
{"Akkus auswerten", "Evaluar baterías"},
{"Bluetooth-Geräte auswerten", "Evaluar dispositivos Bluetooth"},
{"Super B, Power Quarry, Daly, JBD, JK, LiTime, Renogy (auch Laderegler, DC-DC-Lader, Wechselrichter, Shunt), Eco-Worthy, ANT, Vatrer – nur lesen", "Super B, Power Quarry, Daly, JBD, JK, LiTime, Renogy (también reguladores de carga, cargadores DC-DC, inversores, shunt), Eco-Worthy, ANT, Vatrer – solo lectura"},
{"Ein Schalter für Akkus, Power Stations, Sensoren, Heizung und Kühlbox", "Un interruptor para baterías, Power Stations, sensores, calefacción y nevera"},
{"Noch keine Power Station eingerichtet.", "Aún no hay ninguna Power Station configurada."},
{"Noch kein Sensor eingerichtet.", "Aún no hay ningún sensor configurado."},
{"Noch keine Heizung oder Kühlbox eingerichtet.", "Aún no hay calefactor ni nevera configurados."},
{"Noch kein Akku eingerichtet.", "Aún no hay ninguna batería configurada."},
{"gespeichert ", "guardado "},
{"nicht eingetragen", "no introducido"},
{"Power Stations suchen", "Buscar Power Stations"},
{"Sensoren suchen", "Buscar sensores"},
{"Heizung/Kühlbox suchen", "Buscar calefacción/nevera"},
{"Akkus suchen", "Buscar baterías"},
{"Gefunden (Suche läuft …)", "Encontrado (búsqueda en curso …)"},
{"Gefunden", "Encontrado"},
{"Noch nichts gefunden. Power Station eingeschaltet, Bluetooth an, in der Nähe?", "Aún no se ha encontrado nada. ¿Power Station encendida, Bluetooth activado, cerca?"},
{"Noch nichts gefunden. Sensor in der Nähe? Manche senden nur alle paar Sekunden.", "Aún no se ha encontrado nada. ¿Sensor cerca? Algunos solo emiten cada pocos segundos."},
{"Noch nichts gefunden. Gerät eingeschaltet und in der Nähe? App des Herstellers geschlossen?", "Aún no se ha encontrado nada. ¿Dispositivo encendido y cerca? ¿App del fabricante cerrada?"},
{"Noch nichts gefunden. Akku eingeschaltet und in der Nähe?", "Aún no se ha encontrado nada. ¿Batería encendida y cerca?"},
{"Suche den Cerbo GX im Netz … (bis etwa 20 Sekunden)", "Buscando el Cerbo GX en la red … (hasta unos 20 segundos)"},
{"Suche läuft schon.", "La búsqueda ya está en curso."},
{"Adresse des Cerbo GX", "Dirección del Cerbo GX"},
{"IP-Adresse oder Name, z. B. 192.168.1.50. Leer = Cerbo GX aus. Am GX: Einstellungen > Dienste > MQTT einschalten.", "Dirección IP o nombre, p. ej. 192.168.1.50. Vacío = Cerbo GX desactivado. En el GX: Ajustes > Servicios > activar MQTT."},
{"Cerbo GX ausgeschaltet.", "Cerbo GX desactivado."},
{"Gespeichert, verbinde …", "Guardado, conectando …"},
{"Passwort des Cerbo GX", "Contraseña del Cerbo GX"},
{"Nur nötig, wenn am GX ein Passwort für das lokale Netz gesetzt ist. Leer = kein Passwort.", "Solo es necesario si el GX tiene una contraseña para la red local. Vacío = sin contraseña."},
{"Gespeichert, verbinde neu …", "Guardado, reconectando …"},
{"Cerbo GX (MQTT)", "Cerbo GX (MQTT)"},
{"im Netz suchen und eintragen", "buscar en la red e introducir"},
{"Automatisch suchen", "Buscar automáticamente"},
{"Solar, Netz, Ladegerät, Batterie und DC-System vom Cerbo GX (Venus OS). Am GX unter Einstellungen > Dienste > MQTT einschalten, dann „Automatisch suchen“ oder die IP-Adresse von Hand eintragen. Die Kacheln setzt du danach im Editor.", "Solar, red, cargador, batería y sistema DC del Cerbo GX (Venus OS). En el GX active Ajustes > Servicios > MQTT, luego «Buscar automáticamente» o introduzca la IP a mano. Los mosaicos se colocan después en el editor."},
{"SmartSolar, SmartShunt, BMV und Orion per Bluetooth („Instant Readout“). Das Panel hört nur mit – VictronConnect und ein GX bleiben ungestört. Pro Gerät brauchst du den Schlüssel aus VictronConnect: Einstellungen > Produktinfo > Instant Readout > Details anzeigen.", "SmartSolar, SmartShunt, BMV y Orion por Bluetooth («Instant Readout»). El panel solo escucha – VictronConnect y un GX no se ven afectados. Para cada dispositivo necesita la clave de VictronConnect: Ajustes > Información del producto > Instant Readout > Mostrar detalles."},
{"Bluetooth (Instant Readout)", "Bluetooth (Instant Readout)"},
{"Victron auswerten", "Leer Victron"},
{"Aus = das Panel sucht und lauscht nicht nach Victron-Geräten", "Apagado = el panel no busca ni escucha dispositivos Victron"},
{"Noch kein Victron-Gerät eingerichtet.", "Aún no hay ningún dispositivo Victron configurado."},
{"Geräte suchen", "Buscar dispositivos"},
{"Gefundene Geräte (Suche läuft …)", "Dispositivos encontrados (buscando …)"},
{"Noch nichts gefunden. Ist Bluetooth am Gerät eingeschaltet?", "Nada encontrado todavía. ¿Está activado el Bluetooth en el dispositivo?"},
{"Suche läuft (2 Minuten). Bluetooth muss am Shelly an sein (Shelly-App > Einstellungen > Bluetooth).", "Búsqueda en curso (2 minutos). El Bluetooth debe estar activado en el Shelly (app Shelly > Ajustes > Bluetooth)."},
{"Noch keine Kanäle – die erste Verbindung zum Shelly steht noch aus.", "Aún no hay canales – falta la primera conexión con el Shelly."},
{"Kacheln angelegt.", "Mosaicos creados."},
{"Passwort des Shelly", "Contraseña del Shelly"},
{"Nur nötig, wenn am Shelly ein Passwort gesetzt ist (Shelly-App > Einstellungen > Authentifizierung). Meist leer lassen. Später änderbar: Shelly antippen.", "Solo necesario si el Shelly tiene contraseña (app Shelly > Ajustes > Autenticación). Normalmente déjelo vacío. Se puede cambiar después: tocar el Shelly."},
{"Eingerichtet – das Panel verbindet sich gleich. Danach „Kacheln anlegen“.", "Configurado – el panel se conecta en seguida. Después «Crear mosaicos»."},
{"Dieser Shelly ist schon eingerichtet.", "Este Shelly ya está configurado."},
{"Name des Shelly", "Nombre del Shelly"},
{"Zum Beispiel „Außenlicht“ oder „Wasserpumpe“.", "Por ejemplo «Luz exterior» o «Bomba de agua»."},
{"Shelly umbenennen", "Renombrar Shelly"},
{"Diesen Shelly entfernen", "Eliminar este Shelly"},
{"Entfernt.", "Eliminado."},
{"Wie in der Shelly-App unter Authentifizierung. Leer = kein Passwort.", "Como en la app Shelly en Autenticación. Vacío = sin contraseña."},
{"Gespeichert – das Panel meldet sich gleich neu an.", "Guardado – el panel vuelve a iniciar sesión en seguida."},
{"noch nicht verbunden", "aún no conectado"},
{" %.0f W", " %.0f W"},
{"keine Kanäle", "sin canales"},
{"Shelly per Bluetooth (Beta)", "Shelly por Bluetooth (Beta)"},
{"Shelly Gen2, Gen3 und Gen4 (Plus, Pro, Mini …) ohne WLAN schalten – das Panel verbindet sich kurz per Bluetooth (Stand alle 30 s, Schalten sofort, dauert 1–2 s). Gen1 hat kein Bluetooth: dafür Shelly über MQTT.", "Conmutar Shelly Gen2, Gen3 y Gen4 (Plus, Pro, Mini …) sin WiFi – el panel se conecta brevemente por Bluetooth (estado cada 30 s, conmutación inmediata, tarda 1–2 s). Gen1 no tiene Bluetooth: para ellos, Shelly por MQTT."},
{"Shellys per Bluetooth", "Shellys por Bluetooth"},
{"Shellys suchen", "Buscar Shellys"},
{"Eingerichtet", "Configurado"},
{"gesetzt – antippen zum Ändern", "establecida – tocar para cambiar"},
{"VERLANGT – antippen zum Eintragen", "REQUERIDA – tocar para introducir"},
{"Gefundene Shellys (Suche läuft)", "Shellys encontrados (búsqueda en curso)"},
{"Gefundene Shellys", "Shellys encontrados"},
{"Noch keiner gefunden … Shelly in der Nähe und Bluetooth an?", "Aún no se ha encontrado ninguno … ¿Shelly cerca y Bluetooth activado?"},
{" · schon eingerichtet", " · ya configurado"},
{"Sichert Layout, Namen, alle Einstellungen, Gasflaschen, Victron-Geräte, Logo und Hintergründe auf die microSD-Karte. Achtung: WLAN- und MQTT-Passwörter stehen dort lesbar.", "Guarda el diseño, los nombres, todos los ajustes, las bombonas, los dispositivos Victron, el logo y los fondos en la tarjeta microSD. Atención: las contraseñas de Wi-Fi y MQTT quedan legibles allí."},
{"Automatisch schalten: wenn etwas passiert (Taster, Bewegungsmelder, Gerät, Uhrzeit), und falls eine Bedingung stimmt, dann Aktionen ausführen. Angelegt und bearbeitet werden Regeln im Web-Editor (Einstellungen > Regeln) mit Bausteinen.", "Conmutar automáticamente: cuando ocurre algo (pulsador, detector de movimiento, dispositivo, hora) y se cumple una condición, se ejecutan acciones. Las reglas se crean y editan con bloques en el editor web (Ajustes > Reglas)."},
{"Fahrzeug", "Vehículo"},
{"Shelly (BT)", "Shelly (BT)"},
{"über 10 Tage", "más de 10 días"},
{"  ·  heute ", "  ·  hoy"},
{"Batteriefühler", "Sensor de batería"},
{"  ·  Eingang ", "  ·  entrada"},
{"  ·  max. ", "  ·  máx. "},
{"  ·  AC ein", "  ·  AC encendido"},
{"  ·  AC aus", "  ·  AC apagado"},
{"  ·  Zellen ", "  ·  Celdas "},
{"Fehler – Heizung prüfen", "Error – compruebe la calefacción"},
{"Antippen: abspielen", "Toque: reproducir"},
{"  ·  Lautstärke ", "  ·  volumen "},
{"  ·  längs ", "  ·  longitudinal "},
{", quer ", ", lateral "},
{"Eingang ", "Entrada "},
{"  ·  Ausgang ", "  ·  Salida "},
{"kein Empfang", "sin recepción"},
{"Ausgang an", "Salida encendida"},
{"Ausgang aus", "Salida apagada"},
{", rein ", ", entrada "},
{", raus ", ", salida "},
{"Der GX nimmt die Begrenzung gerade nicht an.", "El GX no acepta ahora el límite."},
{"Gerade nicht möglich – bitte gleich noch einmal.", "Ahora no es posible – inténtelo de nuevo enseguida."},
{"Der GX nimmt den Schalter gerade nicht an.", "El GX no acepta ahora el interruptor."},
{"Wird geschaltet – die Power Station meldet den neuen Zustand gleich.", "Conmutando – la Power Station informará en seguida del nuevo estado."},
{"Dieses Gerät lässt sich nicht schalten.", "Este dispositivo no se puede conmutar."},
{"Soll rechts", "Consigna derecha"},
{"Soll links", "Consigna izquierda"},
{"Deichsel", "Lanza"},
{"Front", "Frente"},
{"rechts", "derecha"},
{"links", "izquierda"},
{"Heck", "Trasera"},
{" cm", " cm"},
{"Stützrad", "Rueda jockey"},
{"Der Name gilt nur für dieses Panel. Leer lassen für den Standardnamen.", "El nombre solo se aplica a este panel. Déjalo vacío para el nombre predeterminado."},
{"Victron-Gerät umbenennen", "Renombrar dispositivo Victron"},
{"Zum Beispiel „Solar Dach“ oder „Bordbatterie“.", "Por ejemplo «Solar techo» o «Batería de servicio»."},
{"Schlüssel ändern", "Cambiar clave"},
{"Schlüssel gespeichert.", "Clave guardada."},
{"PIN zum Schalten", "PIN para conmutar"},
{"Die PIN aus VictronConnect (ab Werk 000000, bei neueren Geräten steht sie auf dem Aufkleber). Nur zum Schalten nötig.", "El PIN de VictronConnect (de fábrica 000000; en aparatos más nuevos está en la etiqueta). Solo necesario para conmutar."},
{"PIN gespeichert.", "PIN guardado."},
{"Das Panel wertet dieses Gerät dann nicht mehr aus. Die Kachel bleibt leer, bis du sie im Editor entfernst.", "El panel deja de evaluar este dispositivo. El mosaico queda vacío hasta que lo elimine en el editor."},
{"Ertrag heute", "Rendimiento hoy"},
{"Laststrom", "Corriente de carga externa"},
{"Verbraucht", "Consumido"},
{"Restlaufzeit", "Tiempo restante"},
{"Zusatzeingang", "Entrada auxiliar"},
{"Eingang Spannung", "Tensión de entrada"},
{"Eingang Strom", "Corriente de entrada"},
{"Ausgang Spannung", "Tensión de salida"},
{"Ausgang Strom", "Corriente de salida"},
{"Strombegrenzung", "Límite de corriente"},
{"Netzstrom (230 V)", "Corriente de red (230 V)"},
{"Eingang gesamt", "Entrada total"},
{"Ausgang gesamt", "Salida total"},
{"AC-Eingang (Netz)", "Entrada AC (red)"},
{"DC-Eingang (Solar/Auto)", "Entrada DC (solar/vehículo)"},
{"Balancer", "Balanceador"},
{"Titel", "Título"},
{"Nummer", "Número"},
{"Als Nächstes", "Siguiente paso"},
{"Längs (Front/Heck)", "Longitudinal (delante/detrás)"},
{"Quer (links/rechts)", "Lateral (izq./der.)"},
{"noch nichts empfangen", "todavía no se ha recibido nada"},
{"vor %d s", "hace %d s"},
{"Cerbo GX verbunden", "Cerbo GX conectado"},
{", Signal ", ", señal"},
{"Starterbatterie ", "Batería de arranque"},
{"Mittelpunkt ", "Punto medio"},
{"nicht belegt", "sin usar"},
{"  ·  ein", "  ·  encendido"},
{"  ·  aus", "  ·  apagado"},
{"gleicht aus", "equilibrando"},
{"ja", "sí"},
{"nein", "no"},
{" von ", " de "},
{"  ·  Front tiefer", "  ·  frente más bajo"},
{"  ·  Heck tiefer", "  ·  trasera más baja"},
{"  ·  links tiefer", "  ·  izquierda más baja"},
{"  ·  rechts tiefer", "  ·  derecha más baja"},
{"|Empfang", "|Recepción"},
{"Gerät meldet Fehler ", "El dispositivo informa del fallo"},
{" – Details in VictronConnect.", " – detalles en VictronConnect."},
{"Dieses Victron-Gerät ist nicht mehr eingerichtet.", "Este dispositivo Victron ya no está configurado."},
{"PIN", "PIN"},
{"Ungueltiges JSON", "JSON no válido"},
{"Set-Cookie", "Set-Cookie"},
{"; Path=/; HttpOnly; SameSite=Strict", "; Path=/; HttpOnly; SameSite=Strict"},
{"Zu viele Versuche - bitte 30 Sekunden warten.", "Demasiados intentos - espere 30 segundos."},
{"Passwort falsch.", "Contraseña incorrecta."},
{"Das neue Passwort braucht 8 bis 63 Zeichen.", "La nueva contraseña necesita de 8 a 63 caracteres."},
{"Bitte ein anderes als das Standardpasswort nehmen.", "Elija una contraseña distinta de la predeterminada."},
{"Das WLAN-Passwort braucht 8 bis 63 Zeichen.", "La contraseña WiFi necesita de 8 a 63 caracteres."},
{"Location", "Location"},
{"Cache-Control", "Cache-Control"},
{"text/plain; charset=utf-8", "text/plain; charset=utf-8"},
{"Datei unbekannt", "Archivo desconocido"},
{"Datei nicht gefunden", "Archivo no encontrado"},
{"Content-Disposition", "Content-Disposition"},
{"attachment; filename=\"", "attachment; filename=\""},
{"Datei lässt sich nicht löschen (die aktuelle bleibt, solange der Debug-Log läuft).", "No se puede borrar el archivo (el actual se mantiene mientras el registro de depuración esté activo)."},
{"Nicht gefunden", "No encontrado"},
{"Cookie", "Cookie"},
{"SOC-Panel-%04X", "SOC-Panel-%04X"},
{"Dieses Gerät hat noch die alte Speicheraufteilung – einmal per USB neu aufspielen.", "Este dispositivo aún tiene la distribución de memoria antigua – vuelva a flashearlo una vez por USB."},
{"Kein Updater vorhanden – einmal per USB aufspielen (Umgebung …-updater).", "No hay actualizador – flashéelo una vez por USB (entorno …-updater)."},
{"Der Updater lässt sich nicht starten.", "No se puede iniciar el actualizador."},
{" (Kanal ", " (canal"},
{"). Das Umbenennen in Zigbee2MQTT betrifft das ganze Gerät.", "). El cambio de nombre en Zigbee2MQTT afecta a todo el dispositivo."},
{"Auch in Zigbee2MQTT umbenennen", "Renombrar también en Zigbee2MQTT"},
{"Umbenennung an Zigbee2MQTT gesendet.", "Cambio de nombre enviado a Zigbee2MQTT."},
{"MQTT-Broker eintragen", "Introducir bróker MQTT"},
{"Das Panel spricht direkt mit Zigbee2MQTT. Dafür braucht es die Adresse deines MQTT-Brokers.", "El panel habla directamente con Zigbee2MQTT. Para ello necesita la dirección de su bróker MQTT."},
{"Satellit offline", "Satélite desconectado"},
{"Simply-Open-Camper-%04X", "Simply-Open-Camper-%04X"},
{"Dieses Gerät ist in Zigbee2MQTT nicht vorhanden.", "Este dispositivo no existe en Zigbee2MQTT."},
{"nicht in Zigbee2MQTT", "no está en Zigbee2MQTT"},
{"Tippen zum Schalten", "Toca para conmutar"},
{"Satellit meldet sich nicht", "El satélite no responde"},
{"Dieses Gerät ist in Zigbee2MQTT nicht (mehr) vorhanden.", "Este dispositivo ya no existe en Zigbee2MQTT."},
{"Der Satellit hat keine IP-Adresse gemeldet – Einrichten über sein eigenes WLAN „SOC-Satellite-…“.", "El satélite no ha comunicado ninguna IP – configúralo a través de su propia red “SOC-Satellite-…”."},
{"Einrichten im Browser: http://%s/", "Configurar en el navegador: http://%s/"},
{"Eigene ESP32 mit Bluetooth-Sensoren (Truma LevelControl, Mopeka, Victron). Sie senden per MQTT, UDP oder Bluetooth – ihre Geräte erscheinen hier und im Editor wie eigene.", "ESP32 propios con sensores Bluetooth (Truma LevelControl, Mopeka, Victron). Envían por MQTT, UDP o Bluetooth – sus dispositivos aparecen aquí y en el editor como propios."},
{"Satelliten per Bluetooth", "Satélites por Bluetooth"},
{"Werte direkt per Funk empfangen, ohne WLAN", "Recibir valores directamente por radio, sin Wi-Fi"},
{"Bluetooth-Passwort", "Contraseña Bluetooth"},
{"Solar, Netz, Ladegerät, Batterie und DC-System vom Cerbo GX (Venus OS). Am GX unter Einstellungen > Dienste > MQTT einschalten und hier die IP-Adresse eintragen. Die Kacheln setzt du danach im Editor.", "Solar, red, cargador, batería y sistema CC del Cerbo GX (Venus OS). En el GX activa Ajustes > Servicios > MQTT e introduce aquí su dirección IP. Después coloca los mosaicos en el editor."},
{"Das Panel wertet dieses Victron-Gerät dann nicht mehr aus. Die Kachel bleibt leer, bis du sie im Editor entfernst.", "El panel dejará de leer este dispositivo Victron. El mosaico queda vacío hasta que lo quite en el editor."},
{"TD40/TD200", "TD40/TD200"},
{"Gas/Heizung", "Gas/Calefacción"},
{"vor ", "hace"},
// clang-format on
