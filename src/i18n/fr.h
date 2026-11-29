// Uebersetzung der Panel-Oberflaeche: fr
// Links der deutsche Originaltext (nicht aendern), rechts die Uebersetzung. "" = noch nicht uebersetzt,
// dann bleibt der Text deutsch. Pflege mit: python tools/i18n_update.py fr
// Platzhalter wie %d, %s, %u und Sonderzeichen (\xE2\x80\xAF) in der Uebersetzung beibehalten.
// clang-format off
{"Ton lässt sich nicht starten (Speicher/I2S).", "Impossible de démarrer le son (mémoire/I2S)."},  // src/audio.cpp:524
{"Keine SD-Karte", "Pas de carte SD"},  // src/audio.cpp:532
{"Keine MP3-Dateien im Ordner /music der SD-Karte", "Aucun fichier MP3 dans le dossier /music de la carte SD"},  // src/audio.cpp:536
{"Datei lässt sich nicht öffnen", "Impossible d'ouvrir le fichier"},  // src/audio.cpp:544
{"Home Assistant", "Home Assistant"},  // src/audio.cpp:664
{"Stream lässt sich nicht öffnen", ""},  // src/audio.cpp:671
{"ELECROW CrowPanel Advanced 7\" (V1.0)", "ELECROW CrowPanel Advanced 7\" (V1.0)"},  // src/board_p4_boards.cpp:24
{"ELECROW CrowPanel Advanced 7\" (V1.1)", "ELECROW CrowPanel Advanced 7\" (V1.1)"},  // src/board_p4_boards.cpp:25
{"ELECROW CrowPanel Advanced 7\" (V1.2)", "ELECROW CrowPanel Advanced 7\" (V1.2)"},  // src/board_p4_boards.cpp:26
{"kein Touch erkannt", "aucun écran tactile détecté"},  // src/board_p4_hw.cpp:31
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
{"Ausgeschaltet", "Désactivé"},  // src/esph.cpp:153
{"CrowPanel Advanced 7\" (ESP32-P4)", ""},  // src/esph.cpp:228
{"Elecrow", ""},  // src/esph.cpp:232
{"Lautsprecher", ""},  // src/esph.cpp:243
{"Verbunden", "Connecté"},  // src/esph.cpp:474
{"Home Assistant konnte den Sprachassistenten nicht starten", ""},  // src/esph.cpp:525
{"Wartet auf Home Assistant", ""},  // src/esph.cpp:572
{"Verbindung zu Home Assistant getrennt", ""},  // src/esph.cpp:578
{"Wartet auf WLAN", ""},  // src/esph.cpp:671
{"Port 6053 lässt sich nicht öffnen", ""},  // src/esph.cpp:699
{"Home Assistant will verschlüsseln – bitte ohne Schlüssel einrichten", ""},  // src/esph.cpp:742
{"Nicht eingerichtet", "Non configuré"},  // src/ha.cpp:69
{"Token abgelehnt – in Home Assistant ein neues Token erzeugen", ""},  // src/ha.cpp:304
{"Adresse ungültig", ""},  // src/ha.cpp:479
{"Verbinde mit %s …", "Connexion à %s …"},  // src/ha.cpp:492
{"Getrennt, verbinde neu …", "Déconnecté, reconnexion …"},  // src/ha.cpp:577
{"%s:%d nicht erreichbar", ""},  // src/ha.cpp:579
{"Warte auf WLAN …", "En attente du Wi-Fi …"},  // src/ha.cpp:626
{"nicht erreichbar", "injoignable"},  // src/ha.cpp:689
{"Alarm", "Alarme"},  // src/ha.cpp:696
{"OK", "OK"},  // src/ha.cpp:696
{"Update da", ""},  // src/ha.cpp:700
{"An", "Marche"},  // src/ha.cpp:701
{"Aus", "Arrêt"},  // src/ha.cpp:701
{"offen", "ouvert"},  // src/ha.cpp:704
{"zu", "fermé"},  // src/ha.cpp:705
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
{"Pause", "Pause"},  // src/ha.cpp:729
{"bereit", ""},  // src/ha.cpp:730
{"Standby", "Veille"},  // src/ha.cpp:731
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
{"Fehler", "Erreur"},  // src/ha.cpp:753
{"läuft", "en marche"},  // src/ha.cpp:766
{"Licht", ""},  // src/ha.cpp:978
{"Schalter", "Interrupteur"},  // src/ha.cpp:978
{"kW", ""},  // src/ha.cpp:1039
{"Energie: %s%s", ""},  // src/ha.cpp:1046
{"Einstellungen geladen", ""},  // src/ha.cpp:1046
{"noch keine Antwort", ""},  // src/ha.cpp:1046
{" (Fehler)", ""},  // src/ha.cpp:1047
{"Netz", "Réseau"},  // src/ha.cpp:1049
{"Solar", "Solaire"},  // src/ha.cpp:1049
{"Batterie", "Batterie"},  // src/ha.cpp:1049
{"Haus", ""},  // src/ha.cpp:1049
{"  %s %c %s = %s %s", ""},  // src/ha.cpp:1055
{"(kein Wert)", ""},  // src/ha.cpp:1056
{"  Ladestand %s = %s", ""},  // src/ha.cpp:1061
{"  roh: %s", ""},  // src/ha.cpp:1065
{"Home Assistant ist nicht verbunden.", "Home Assistant n'est pas connecté."},  // src/ha.cpp:1075
{"In Home Assistant sind unter Einstellungen > Dashboards > Energie keine Leistungssensoren eingetragen.", ""},  // src/ha.cpp:1080
{"Energiefluss", ""},  // src/ha.cpp:1137
{"Ziel ", "Consigne"},  // src/ha.cpp:1183
{"Tippen zum Starten", "Touchez pour démarrer"},  // src/ha.cpp:1211
{"ausgeschaltet", ""},  // src/ha.cpp:1213
{"Akku ", ""},  // src/ha.cpp:1228
{"Kamera", ""},  // src/ha.cpp:1257
{"eigenes Zigbee-Gerät", ""},  // src/ha.cpp:1265
{"nicht in Home Assistant", ""},  // src/ha.cpp:1265
{"Home Assistant nicht verbunden", ""},  // src/ha.cpp:1265
{"Betriebsart", ""},  // src/ha.cpp:1347
{"Stopp", ""},  // src/ha.cpp:1361
{"Öffnen", ""},  // src/ha.cpp:1370
{"Zurück", "Retour"},  // src/ha.cpp:1372
{"Weiter", ""},  // src/ha.cpp:1374
{"Quelle", "Source"},  // src/ha.cpp:1378
{"Voreinstellung", ""},  // src/ha.cpp:1394
{"Auswahl", ""},  // src/ha.cpp:1408
{"Anlagen mit Code lassen sich hier nicht schalten.", ""},  // src/ha.cpp:1430
{"Auslösen", ""},  // src/ha.cpp:1435
{"Abbrechen", "Annuler"},  // src/ha.cpp:1440
{"Zurücksetzen", "Réinitialiser"},  // src/ha.cpp:1444
{"Art", "Type"},  // src/ha.cpp:1456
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
{" · Zigbee-Modul ", " · Module Zigbee "},  // src/main.cpp:94
{" · Panel-WLAN ", " · Wi-Fi du panneau "},  // src/main.cpp:98
{" Teilnehmer", " participants"},  // src/main.cpp:98
{" · Sockets ", ""},  // src/main.cpp:101
{" (TCP ", ""},  // src/main.cpp:101
{", UDP ", ""},  // src/main.cpp:102
{"Sockets fast voll (", ""},  // src/main.cpp:116
{"nach 10 s", "après 10 s"},  // src/main.cpp:212
{"nach 60 s", "après 60 s"},  // src/main.cpp:213
{"Internet", "Internet"},  // src/net.cpp:109
{"Uhrenchip", "Puce RTC"},  // src/net.cpp:129
{"WLAN ausgeschaltet", "Wi-Fi désactivé"},  // src/net.cpp:131
{"Panel-WLAN %s aktiv", "Wi-Fi du panneau %s actif"},  // src/net.cpp:153
{"Heimnetz nicht eingerichtet", "Wi-Fi domestique non configuré"},  // src/net.cpp:165
{"Panel-WLAN %s aktiv, %d %s verbunden", "Wi-Fi du panneau %s actif, %d %s connectés"},  // src/net.cpp:255
{"Gerät", "appareil"},  // src/net.cpp:256
{"Geräte", "appareils"},  // src/net.cpp:256
{"Verbunden mit %s", "Connecté à %s"},  // src/net.cpp:263
{"Verbindung verloren, verbinde neu …", "Connexion perdue, reconnexion …"},  // src/net.cpp:268
{"Passwort falsch?", "Mot de passe incorrect ?"},  // src/net.cpp:274
{"Netz %s nicht gefunden", "Réseau %s introuvable"},  // src/net.cpp:276
{"Browser", "Navigateur"},  // src/net.cpp:443
{"von Hand", "manuellement"},  // src/net.cpp:452
{"kein Akku", "pas de batterie"},  // src/power.cpp:59
{"USB, lädt", "USB, en charge"},  // src/power.cpp:60
{"USB, Akku voll", "USB, batterie pleine"},  // src/power.cpp:61
{"Akkubetrieb", "sur batterie"},  // src/power.cpp:62
{"wird ermittelt …", "détection …"},  // src/power.cpp:63
{"Gerät fehlt: ", "Appareil manquant : "},  // src/rules.cpp:296
{"Gerät lässt sich nicht schalten", "L'appareil ne peut pas être commuté"},  // src/rules.cpp:303
{"Gerät ist nicht dimmbar", "L'appareil n'est pas variable"},  // src/rules.cpp:320
{"Regel fehlt: ", "Règle manquante : "},  // src/rules.cpp:331
{"Regel „%s“ an", "Règle « %s » activée"},  // src/rules.cpp:336
{"Regel „%s“ aus", "Règle « %s » désactivée"},  // src/rules.cpp:336
{"  Fehler: ", "  Erreur : "},  // src/rules.cpp:348
{"  Regel \"", "  Règle \""},  // src/rules.cpp:354
{"\": ausgeschaltet", "\" : désactivée"},  // src/rules.cpp:354
{"\": Bedingung nicht erfuellt", "\" : condition non remplie"},  // src/rules.cpp:358
{"\" ausgeloest", "\" déclenchée"},  // src/rules.cpp:361
{"Zigbee ", "Zigbee "},  // src/rules.cpp:373
{"Regeln zu gross (max. 64 KB)", "Règles trop grandes (max. 64 Ko)"},  // src/rules.cpp:521
{"Speichern fehlgeschlagen (Dateisystem)", "Échec de l'enregistrement (système de fichiers)"},  // src/rules.cpp:529
{"Fehler: ", "Erreur : "},  // src/rules.cpp:564
{"wartet noch %d:%02d", "attend encore %d:%02d"},  // src/rules.cpp:568
{"noch nicht ausgelöst", "pas encore déclenchée"},  // src/rules.cpp:571
{"zuletzt vor %d s", "dernière fois il y a %d s"},  // src/rules.cpp:574
{"zuletzt vor %d min", "dernière fois il y a %d min"},  // src/rules.cpp:575
{"zuletzt vor %d h", "dernière fois il y a %d h"},  // src/rules.cpp:576
{"Regeln: %u", "Règles : %u"},  // src/rules.cpp:581
{"  [%u] %s", "  [%u] %s"},  // src/rules.cpp:585
{"Letzte Ereignisse:", "Derniers événements :"},  // src/rules.cpp:587
{"Regeln sind in dieser Firmware nicht eingebaut", "Les règles ne sont pas incluses dans ce firmware"},  // src/rules.cpp:609
{"nicht geprüft", "non vérifié"},  // src/sdcard.cpp:20
{"kein Kartenleser", "pas de lecteur de carte"},  // src/sdcard.cpp:29
{"Karte nicht lesbar (FAT32 oder exFAT nötig)", "Carte illisible (FAT32 ou exFAT requis)"},  // src/sdcard.cpp:47
{"keine Karte eingesteckt", "aucune carte insérée"},  // src/sdcard.cpp:47
{"open-simple-HA-%04X", ""},  // src/settings.cpp:81
{"wartet auf WLAN", "attente du Wi-Fi"},  // src/tailscale.cpp:63
{"verbindet …", "connexion …"},  // src/tailscale.cpp:64
{"meldet sich an …", "connexion au compte …"},  // src/tailscale.cpp:65
{"verbindet neu …", "reconnexion …"},  // src/tailscale.cpp:67
{"Anmeldung abgelehnt – Auth-Key abgelaufen oder Gerät nicht freigegeben", "Connexion refusée – clé d'authentification expirée ou appareil non approuvé"},  // src/tailscale.cpp:69
{"wartet auf Anmeldung (Link öffnen)", "attente de la connexion (ouvrir le lien)"},  // src/tailscale.cpp:70
{"startet …", "démarrage …"},  // src/tailscale.cpp:192
{"Tailscale ", "Tailscale "},  // src/tailscale.cpp:232
{" Geräte)", " appareils)"},  // src/tailscale.cpp:232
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
{"Noch keine Geräteliste empfangen", "Aucune liste d'appareils reçue pour l'instant"},  // src/z2m.cpp:75
{"Geräteliste empfangen (%u KB), wird ausgewertet …", "Liste d'appareils reçue (%u Ko), traitement …"},  // src/z2m.cpp:210
{"Zugang abgelehnt – Benutzer/Passwort prüfen", "Accès refusé – vérifier utilisateur/mot de passe"},  // src/z2m.cpp:332
{"Verbindung vom Broker abgelehnt", "Connexion refusée par le broker"},  // src/z2m.cpp:333
{"Broker %s:%u nicht erreichbar", "Broker %s:%u injoignable"},  // src/z2m.cpp:335
{"zu groß", "trop grande"},  // src/z2m.cpp:346
{"zu wenig Speicher", "mémoire insuffisante"},  // src/z2m.cpp:352
{"Geräteliste %s (%u KB, frei %u KB)", "Liste d'appareils %s (%u Ko, libre %u Ko)"},  // src/z2m.cpp:361
{"MQTT ausgeschaltet", "MQTT désactivé"},  // src/z2m.cpp:403
{"MQTT-Client konnte nicht starten", "Le client MQTT n'a pas pu démarrer"},  // src/z2m.cpp:447
{"%u Geräte mit Lampe/Schalter aus dem Zwischenspeicher – im Editor neu laden", "%u appareils avec lampe/interrupteur depuis le cache – recharger dans l'éditeur"},  // src/z2m.cpp:580
{"Geräteliste nicht lesbar (%s, %u KB)", "Liste d'appareils illisible (%s, %u Ko)"},  // src/z2m.cpp:619
{", einige ohne Gerätedefinition", ", certains sans définition d'appareil"},  // src/z2m.cpp:714
{"Geräteliste wird geholt …", "Récupération de la liste des appareils …"},  // src/z2m.cpp:771
{"Warte, bis sich der Hub mit dem Panel-WLAN verbindet …", "En attente de la connexion du hub au Wi-Fi du panneau …"},  // src/z2m.cpp:799
{"Suche MQTT-Broker im Panel-WLAN …", "Recherche du broker MQTT dans le Wi-Fi du panneau …"},  // src/z2m.cpp:802
{"Kein Broker im Panel-WLAN gefunden – läuft Mosquitto auf dem Hub?", "Aucun broker trouvé dans le Wi-Fi du panneau – Mosquitto tourne-t-il sur le hub ?"},  // src/z2m.cpp:809
{"Keine Geräteliste unter „%s/bridge/devices“ – Basis-Topic prüfen", "Pas de liste d'appareils sous « %s/bridge/devices » – vérifier le topic de base"},  // src/z2m.cpp:821
{"Keine Verbindung zu MQTT", "Pas de connexion à MQTT"},  // src/z2m.cpp:1099
{"Name darf nicht leer sein", "Le nom ne doit pas être vide"},  // src/z2m.cpp:1103
{"Die Zeichen # und + sind nicht erlaubt", "Les caractères # et + ne sont pas autorisés"},  // src/z2m.cpp:1104
{"Name darf nicht auf /Zahl enden", "Le nom ne doit pas se terminer par /nombre"},  // src/z2m.cpp:1108
{"Gerät nicht gefunden", "Appareil introuvable"},  // src/z2m.cpp:1115
{"Modul gestartet", "Module démarré"},  // src/zb_direct.cpp:138
{"Geraet angemeldet: ", "Appareil inscrit : "},  // src/zb_direct.cpp:177
{" (bekannt)", " (connu)"},  // src/zb_direct.cpp:177
{" – wird abgefragt", " – interrogation"},  // src/zb_direct.cpp:177
{"Geraet abgemeldet: ", "Appareil désinscrit : "},  // src/zb_direct.cpp:187
{"Nicht gesetzt: ", "Non défini : "},  // src/zb_direct.cpp:248
{"Treiber: ", "Pilote : "},  // src/zb_direct.cpp:269
{"Kein Treiber gefunden", "Aucun pilote trouvé"},  // src/zb_direct.cpp:273
{"Anlernen offen (", "Appairage ouvert ("},  // src/zb_direct.cpp:278
{"Anlernen geschlossen", "Appairage fermé"},  // src/zb_direct.cpp:278
{" % rF", " % HR"},  // src/zb_direct.cpp:555
{" kWh", " kWh"},  // src/zb_direct.cpp:556
{" lx", " lx"},  // src/zb_direct.cpp:557
{"kurz", "court"},  // src/zb_direct.cpp:567
{"doppelt", "double"},  // src/zb_direct.cpp:567
{"lang", "long"},  // src/zb_direct.cpp:567
{"Taste ", "Bouton "},  // src/zb_direct.cpp:568
{"Bewegung", "Mouvement"},  // src/zb_direct.cpp:583
{"ruhig", "calme"},  // src/zb_direct.cpp:583
{"Wasser!", "Eau !"},  // src/zb_direct.cpp:584
{"trocken", "sec"},  // src/zb_direct.cpp:584
{"Werte", "Valeurs"},  // src/zb_direct.cpp:630
{"Netz wird neu gebildet", "Le réseau est reformé"},  // src/zb_direct.cpp:706
{"Zigbee: Anlernen %d s angefordert", "Zigbee : appairage %d s demandé"},  // src/zb_direct.cpp:1011
{"Zigbee: Anlernen schliessen", "Zigbee : fermer l'appairage"},  // src/zb_direct.cpp:1011
{"Zigbee: Zustaende angefordert", "Zigbee : états demandés"},  // src/zb_direct.cpp:1016
{"Zigbee: \"%s\" ans Modul gesendet (Ergebnis mit \"zb\" unter log)", ""},  // src/zb_direct.cpp:1022
{"Zigbee: Mitschrift Schalten %s", "Zigbee : trace des commutations %s"},  // src/zb_direct.cpp:1041
{"Zigbee: Diagnose im Modul %s (Ausgabe mit \"zb\" unter log)", "Zigbee : diagnostic dans le module %s (sortie avec \"zb\" dans log)"},  // src/zb_direct.cpp:1049
{"raw ", "raw "},  // src/zb_direct.cpp:1052
{"Zigbee: gesendet %s", "Zigbee : envoyé %s"},  // src/zb_direct.cpp:1054
{"WLAN verbinden …", ""},  // src/ui/ui_boot.cpp:36
{"Mit Home Assistant verbinden …", ""},  // src/ui/ui_boot.cpp:36
{"Geräte und Entitäten laden …", ""},  // src/ui/ui_boot.cpp:36
{"Oberfläche starten …", ""},  // src/ui/ui_boot.cpp:37
{"Oberfläche", ""},  // src/ui/ui_boot.cpp:38
{"HA", "HA"},  // src/ui/ui_boot.cpp:170
{"Firmware %s", ""},  // src/ui/ui_boot.cpp:221
{"Nicht erreichbar", "Injoignable"},  // src/ui/ui_detail.cpp:174
{"  ·  Kanal ", "  ·  Canal"},  // src/ui/ui_detail.cpp:261
{"Helligkeit", "Luminosité"},  // src/ui/ui_detail.cpp:300
{"Farbtemperatur", "Température de couleur"},  // src/ui/ui_detail.cpp:305
{"Sättigung", "Saturation"},  // src/ui/ui_detail.cpp:315
{"Schaltbares Gerät ohne weitere Einstellungen.", "Appareil commutable sans autres réglages."},  // src/ui/ui_detail.cpp:349
{"Diese Lampe lässt sich nur ein- und ausschalten.", "Cette lampe peut seulement être allumée et éteinte."},  // src/ui/ui_detail.cpp:350
{"Energiefluss wird geladen …", ""},  // src/ui/ui_energy.cpp:187
{"Ausführen", ""},  // src/ui/ui_ha.cpp:77
{"Bild wird geholt …", ""},  // src/ui/ui_ha.cpp:308
{"Tippen zum Schließen", ""},  // src/ui/ui_ha.cpp:318
{"Kamera: Vollbild %s, Bilder gezeigt %u, letztes Bild nach %u ms", ""},  // src/ui/ui_ha.cpp:500
{"ABC", "ABC"},  // src/ui/ui_input.cpp:11
{"Übernehmen", "Appliquer"},  // src/ui/ui_input.cpp:145
{"Zigbee-Modul nicht verbunden", "Module Zigbee non connecté"},  // src/ui/ui_main.cpp:21
{"nicht verfügbar", "non disponible"},  // src/ui/ui_main.cpp:23
{"Unbekanntes Gerät", "Appareil inconnu"},  // src/ui/ui_main.cpp:88
{"Keine Verbindung zum MQTT-Broker.", "Pas de connexion au broker MQTT."},  // src/ui/ui_main.cpp:295
{"Noch keine Verbindung zum MQTT-Broker.", "Pas encore de connexion au broker MQTT."},  // src/ui/ui_main.cpp:530
{"Geräte wurden verteilt. Feinschliff im Browser-Editor.", "Les appareils ont été répartis. Peaufinez dans l'éditeur du navigateur."},  // src/ui/ui_main.cpp:534
{"Willkommen", "Bienvenue"},  // src/ui/ui_main.cpp:557
{"Verbinde das Display hier mit deinem WLAN – oder wähle am Handy das WLAN „%s“ (Passwort %s): dort öffnet sich die Einrichtung von selbst, sonst http://4.3.2.1/ aufrufen.", ""},  // src/ui/ui_main.cpp:559
{"Home Assistant einrichten", ""},  // src/ui/ui_main.cpp:566
{"Öffne im Browser http://%s/ und trage unter Einstellungen → Home Assistant die Adresse und ein langlebiges Zugangs-Token ein (in Home Assistant: Profil → Sicherheit).", ""},  // src/ui/ui_main.cpp:568
{"Kein MQTT-Broker eingerichtet", "Aucun broker MQTT configuré"},  // src/ui/ui_main.cpp:575
{"MQTT ist eingeschaltet, aber es ist noch kein Broker eingerichtet. Unter Einstellungen → MQTT die Adresse eintragen oder MQTT ausschalten, wenn du es nicht brauchst.", "MQTT est activé, mais aucun broker n'est encore configuré. Dans Paramètres → MQTT, saisissez l'adresse ou désactivez MQTT si vous n'en avez pas besoin."},  // src/ui/ui_main.cpp:576
{"Panel-WLAN ist bereit", "Le Wi-Fi du panneau est prêt"},  // src/ui/ui_main.cpp:581
{"Verbinde den SMHUB Nano im WLAN-Menü mit „%s“, Passwort %s. Das Panel findet den MQTT-Broker darauf von selbst. Stand: %s", "Connectez le SMHUB Nano dans son menu Wi-Fi à « %s », mot de passe %s. Le panneau y trouve le broker MQTT tout seul. État : %s"},  // src/ui/ui_main.cpp:583
{"Noch keine Geräte auf dem Panel", "Pas encore d'appareils sur le panneau"},  // src/ui/ui_main.cpp:590
{"Ordne sie im Browser an: http://%s/ – oder lass alle Lampen und Schalter automatisch verteilen.", "Disposez-les dans le navigateur : http://%s/ – ou laissez répartir automatiquement toutes les lampes et tous les interrupteurs."},  // src/ui/ui_main.cpp:591
{"Diese Seite ist leer", "Cette page est vide"},  // src/ui/ui_main.cpp:597
{"Zieh im Editor unter http://%s/ Geräte auf diese Seite.", "Faites glisser des appareils sur cette page dans l'éditeur sous http://%s/."},  // src/ui/ui_main.cpp:598
{"Netzwerk einrichten", "Configurer le réseau"},  // src/ui/ui_main.cpp:614
{"Status", "État"},  // src/ui/ui_main.cpp:615
{"MQTT einrichten", "Configurer MQTT"},  // src/ui/ui_main.cpp:616
{"Adresse anzeigen", "Afficher l'adresse"},  // src/ui/ui_main.cpp:617
{"Automatisch anordnen", "Disposer automatiquement"},  // src/ui/ui_main.cpp:619
{"Zustand", "État"},  // src/ui/ui_main.cpp:663
{"Modell", "Modèle"},  // src/ui/ui_main.cpp:666
{"Kein WLAN: %s  –  antippen, um ein Netz zu wählen", "Pas de Wi-Fi : %s  –  toucher pour choisir un réseau"},  // src/ui/ui_main.cpp:739
{"Nur am Display bedienbar.", ""},  // src/ui/ui_main.cpp:873
{"Gerät nicht gefunden.", "Appareil introuvable."},  // src/ui/ui_main.cpp:878
{"Kein Schalter.", "Pas un interrupteur."},  // src/ui/ui_main.cpp:891
{"Neues Zigbee-Gerät – Kachel angelegt.", "Nouvel appareil Zigbee – tuile créée."},  // src/ui/ui_main.cpp:1096
{"Neue Zigbee-Geräte – Kacheln angelegt.", "Nouveaux appareils Zigbee – tuiles créées."},  // src/ui/ui_main.cpp:1096
{"Das ist ein Zigbee-Gerät dieses Displays – bitte seine Zigbee-Kachel verwenden.", ""},  // src/ui/ui_main.cpp:1156
{"Diese Entität gibt es in Home Assistant nicht (mehr).", ""},  // src/ui/ui_main.cpp:1157
{"Dieses Gerät ist gerade nicht verfügbar.", "Cet appareil n'est pas disponible actuellement."},  // src/ui/ui_main.cpp:1160
{"Sonntag", "Dimanche"},  // src/ui/ui_saver.cpp:33
{"Montag", "Lundi"},  // src/ui/ui_saver.cpp:33
{"Dienstag", "Mardi"},  // src/ui/ui_saver.cpp:33
{"Mittwoch", "Mercredi"},  // src/ui/ui_saver.cpp:33
{"Donnerstag", "Jeudi"},  // src/ui/ui_saver.cpp:33
{"Freitag", "Vendredi"},  // src/ui/ui_saver.cpp:33
{"Samstag", "Samedi"},  // src/ui/ui_saver.cpp:33
{"Januar", "Janvier"},  // src/ui/ui_saver.cpp:34
{"Februar", "Février"},  // src/ui/ui_saver.cpp:34
{"März", "Mars"},  // src/ui/ui_saver.cpp:34
{"April", "Avril"},  // src/ui/ui_saver.cpp:34
{"Mai", "Mai"},  // src/ui/ui_saver.cpp:34
{"Juni", "Juin"},  // src/ui/ui_saver.cpp:34
{"Juli", "Juillet"},  // src/ui/ui_saver.cpp:34
{"August", "Août"},  // src/ui/ui_saver.cpp:35
{"September", "Septembre"},  // src/ui/ui_saver.cpp:35
{"Oktober", "Octobre"},  // src/ui/ui_saver.cpp:35
{"November", "Novembre"},  // src/ui/ui_saver.cpp:35
{"Dezember", "Décembre"},  // src/ui/ui_saver.cpp:35
{"Ecke getroffen! (%lu)", "Coin touché ! (%lu)"},  // src/ui/ui_saver.cpp:154
{"Los!", "C'est parti !"},  // src/ui/ui_saver.cpp:340
{"Links gewinnt!", "La gauche gagne !"},  // src/ui/ui_saver.cpp:402
{"Rechts gewinnt!", "La droite gagne !"},  // src/ui/ui_saver.cpp:402
{"Verbinde mit ", "Se connecter à"},  // src/ui/ui_settings.cpp:112
{"Passwort für ", "Mot de passe pour"},  // src/ui/ui_settings.cpp:117
{"WLAN-Passwort eingeben. Mit dem Auge-Symbol wird es sichtbar.", "Saisissez le mot de passe Wi-Fi. L'icône en forme d'œil le rend visible."},  // src/ui/ui_settings.cpp:118
{"Die Suche hat nicht geklappt. Bitte noch einmal auf „Netzwerke suchen“ tippen.", "La recherche a échoué. Touchez à nouveau « Rechercher des réseaux »."},  // src/ui/ui_settings.cpp:138
{"Keine Netze gefunden. Das Panel unterstützt nur 2,4 GHz.", "Aucun réseau trouvé. Le panneau ne prend en charge que le 2,4 GHz."},  // src/ui/ui_settings.cpp:139
{"Suche nach Netzen …", "Recherche de réseaux …"},  // src/ui/ui_settings.cpp:167
{"Netzname (SSID)", "Nom du réseau (SSID)"},  // src/ui/ui_settings.cpp:173
{"Name des verborgenen Netzes, genau wie im Router eingetragen.", "Nom du réseau masqué, exactement comme dans le routeur."},  // src/ui/ui_settings.cpp:174
{"Panel startet neu …", "Le panneau redémarre …"},  // src/ui/ui_settings.cpp:189
{"Netzwerk", "Réseau"},  // src/ui/ui_settings.cpp:193
{"Router", "Routeur"},  // src/ui/ui_settings.cpp:193
{"Kombi", "Combiné"},  // src/ui/ui_settings.cpp:193
{"WLAN aus", "Wi-Fi désactivé"},  // src/ui/ui_settings.cpp:193
{"Panel und Hub hängen beide im Heimnetz.", "Le panneau et le hub sont tous deux sur le Wi-Fi domestique."},  // src/ui/ui_settings.cpp:194
{"Panel öffnet ein eigenes WLAN für den Hub. Kein Heimnetz nötig.", "Le panneau ouvre son propre Wi-Fi pour le hub. Aucun réseau domestique nécessaire."},  // src/ui/ui_settings.cpp:195
{"Eigenes WLAN für den Hub plus Heimnetz mit Internet-Weiterleitung.", "Wi-Fi propre pour le hub plus Wi-Fi domestique avec accès à internet."},  // src/ui/ui_settings.cpp:196
{"Kein WLAN: mehr Speicher, Bluetooth läuft ungestört. Kein MQTT, kein Editor.", "Sans Wi-Fi : plus de mémoire, le Bluetooth fonctionne sans perturbation. Pas de MQTT, pas d'éditeur."},  // src/ui/ui_settings.cpp:197
{"Das Panel wechselt in den %s-Modus und startet dafür neu.", "Le panneau passe en mode %s et redémarre."},  // src/ui/ui_settings.cpp:205
{"Betriebsart wechseln?", "Changer de mode de fonctionnement ?"},  // src/ui/ui_settings.cpp:206
{"Wechseln und neu starten", "Changer et redémarrer"},  // src/ui/ui_settings.cpp:206
{"Name des Panel-WLANs", "Nom du Wi-Fi du panneau"},  // src/ui/ui_settings.cpp:218
{"Unter diesem Namen findet der Hub das Panel. Änderung gilt nach einem Neustart.", "Le hub trouve le panneau sous ce nom. Prend effet après un redémarrage."},  // src/ui/ui_settings.cpp:219
{"Passwort des Panel-WLANs", "Mot de passe du Wi-Fi du panneau"},  // src/ui/ui_settings.cpp:223
{"8 bis 63 Zeichen. Änderung gilt nach einem Neustart – der Hub muss dann neu verbunden werden.", "8 à 63 caractères. Prend effet après un redémarrage – le hub doit alors se reconnecter."},  // src/ui/ui_settings.cpp:224
{"Funkkanal (1–13)", "Canal radio (1–13)"},  // src/ui/ui_settings.cpp:228
{"Möglichst weit weg vom Zigbee-Kanal: bei Zigbee 11 eignet sich WLAN 13, bei Zigbee 25 WLAN 1.", "Le plus loin possible du canal Zigbee : avec Zigbee 11, prenez le Wi-Fi 13, avec Zigbee 25 le Wi-Fi 1."},  // src/ui/ui_settings.cpp:229
{"Das Passwort braucht mindestens 8 Zeichen.", "Le mot de passe doit comporter au moins 8 caractères."},  // src/ui/ui_settings.cpp:243
{"Bitte einen Kanal zwischen 1 und 13 wählen.", "Choisissez un canal entre 1 et 13."},  // src/ui/ui_settings.cpp:250
{"Zugangspasswort zurücksetzen?", "Réinitialiser le mot de passe d'accès ?"},  // src/ui/ui_settings.cpp:271
{"Das Passwort für Editor und Weboberfläche ist danach wieder „panelsat“. Beim nächsten Öffnen im Browser muss ein neues festgelegt werden. Angemeldete Browser werden abgemeldet.", "Le mot de passe de l'éditeur et de l'interface web redevient « panelsat ». À la prochaine ouverture dans le navigateur, il faut en définir un nouveau. Les navigateurs connectés sont déconnectés."},  // src/ui/ui_settings.cpp:272
{"Zurückgesetzt – im Browser ein neues Passwort festlegen.", "Réinitialisé – définissez un nouveau mot de passe dans le navigateur."},  // src/ui/ui_settings.cpp:276
{"Aus (WLAN ausgeschaltet)", "Désactivé (Wi-Fi désactivé)"},  // src/ui/ui_settings.cpp:286
{"Aus – zum Bearbeiten freigeben", "Désactivé – activer pour modifier"},  // src/ui/ui_settings.cpp:287
{"Läuft", "En marche"},  // src/ui/ui_settings.cpp:289
{"Läuft, aus in %lu min ohne Zugriff", "En marche, arrêt dans %lu min sans accès"},  // src/ui/ui_settings.cpp:291
{"Webinterface (Editor)", "Interface web (éditeur)"},  // src/ui/ui_settings.cpp:298
{"Webinterface", "Interface web"},  // src/ui/ui_settings.cpp:299
{"Immer an", "Toujours active"},  // src/ui/ui_settings.cpp:299
{"Nur bei Bedarf", "Seulement à la demande"},  // src/ui/ui_settings.cpp:299
{"Zugangspasswort", "Mot de passe d'accès"},  // src/ui/ui_settings.cpp:303
{"festgelegt – antippen zum Zurücksetzen", "défini – toucher pour réinitialiser"},  // src/ui/ui_settings.cpp:303
{"noch nicht festgelegt (beim ersten Öffnen im Browser)", "pas encore défini (à la première ouverture dans le navigateur)"},  // src/ui/ui_settings.cpp:303
{"Webinterface beenden", "Fermer l'interface web"},  // src/ui/ui_settings.cpp:307
{"Webinterface freigeben", "Activer l'interface web"},  // src/ui/ui_settings.cpp:307
{"„Nur bei Bedarf“ spart internen Speicher: Der Editor ist erst nach „freigeben“ erreichbar und schaltet sich nach 15 Minuten ohne Zugriff wieder ab.", "« Seulement à la demande » économise la mémoire interne : l'éditeur n'est accessible qu'après « activer » et s'arrête après 15 minutes sans accès."},  // src/ui/ui_settings.cpp:311
{"Tailscale (Beta)", "Tailscale (bêta)"},  // src/ui/ui_settings.cpp:318
{"Adresse im Tailnet", "Adresse dans le tailnet"},  // src/ui/ui_settings.cpp:320
{"Neue Betriebsart ist gespeichert und gilt nach dem Neustart.", "Le nouveau mode est enregistré et prend effet après le redémarrage."},  // src/ui/ui_settings.cpp:357
{"Panel-WLAN", "Wi-Fi du panneau"},  // src/ui/ui_settings.cpp:361
{" (folgt dem Heimnetz)", " (suit le Wi-Fi domestique)"},  // src/ui/ui_settings.cpp:365
{"Name", "Nom"},  // src/ui/ui_settings.cpp:366
{"Passwort", "Mot de passe"},  // src/ui/ui_settings.cpp:367
{"Kanal", "Canal"},  // src/ui/ui_settings.cpp:368
{"Am SMHUB Nano unter Einstellungen > WLAN dieses Netz wählen (2,4 GHz). Der Editor ist dann unter http://192.168.4.1/ erreichbar, wenn dein Handy ebenfalls verbunden ist.", "Sur le SMHUB Nano, choisissez ce réseau dans Paramètres > Wi-Fi (2,4 GHz). L'éditeur est alors accessible sous http://192.168.4.1/ si votre téléphone est aussi connecté."},  // src/ui/ui_settings.cpp:370
{"Heimnetz", "Wi-Fi domestique"},  // src/ui/ui_settings.cpp:377
{"Netzwerke suchen", "Rechercher des réseaux"},  // src/ui/ui_settings.cpp:387
{"Verborgenes Netz", "Réseau masqué"},  // src/ui/ui_settings.cpp:388
{"nicht gesetzt", "non défini"},  // src/ui/ui_settings.cpp:403
{"IP-Adresse oder Hostname des Brokers, z. B. 192.168.1.10 oder homeassistant.local", "Adresse IP ou nom d'hôte du broker, p. ex. 192.168.1.10 ou homeassistant.local"},  // src/ui/ui_settings.cpp:417
{"Standard ist 1883.", "Par défaut 1883."},  // src/ui/ui_settings.cpp:421
{"Leer lassen, wenn der Broker ohne Anmeldung arbeitet.", "Laisser vide si le broker fonctionne sans identification."},  // src/ui/ui_settings.cpp:427
{"Unter diesem Topic meldet das Display seine Geräte an Home Assistant. Vorgabe: open-simple-ha.", ""},  // src/ui/ui_settings.cpp:436
{"Gespeichert – verbinde mit dem Broker …", "Enregistré – connexion au broker …"},  // src/ui/ui_settings.cpp:465
{"MQTT-Broker", "Broker MQTT"},  // src/ui/ui_settings.cpp:486
{"Der Broker von Home Assistant (Add-on „Mosquitto broker“). Darüber meldet das Display seine Zigbee-Geräte, die Display-Helligkeit und den Ton an Home Assistant. Kacheln aus Home Assistant brauchen kein MQTT.", ""},  // src/ui/ui_settings.cpp:486
{"MQTT verwenden", "Utiliser MQTT"},  // src/ui/ui_settings.cpp:494
{"MQTT ist aus: Home Assistant sieht die Zigbee-Geräte des Displays nicht. Kacheln aus Home Assistant laufen weiter.", ""},  // src/ui/ui_settings.cpp:505
{"Broker im Panel-WLAN automatisch finden", "Trouver automatiquement le broker dans le Wi-Fi du panneau"},  // src/ui/ui_settings.cpp:516
{"Speichern und verbinden", "Enregistrer et connecter"},  // src/ui/ui_settings.cpp:532
{"Display aus", "Écran éteint"},  // src/ui/ui_settings.cpp:558
{"Gerätename im Netzwerk", "Nom de l'appareil sur le réseau"},  // src/ui/ui_settings.cpp:585
{"Erreichbar als <name>.local. Erlaubt sind a–z, 0–9 und Bindestrich. Gilt nach einem Neustart.", "Accessible sous <name>.local. Autorisés : a–z, 0–9 et trait d'union. Prend effet après un redémarrage."},  // src/ui/ui_settings.cpp:586
{"Wird nach dem nächsten Neustart übernommen.", "Pris en compte au prochain redémarrage."},  // src/ui/ui_settings.cpp:600
{"Das Dashboard bleibt gedimmt sichtbar. Ein LCD kann bei dauerhaft gleichem Bild einen Abdruck behalten.", "Le tableau de bord reste visible, atténué. Un écran LCD peut garder une empreinte si l'image ne change jamais."},  // src/ui/ui_settings.cpp:629
{"Bild schwarz, Beleuchtung aus. Schont das Display am meisten.", "Image noire, rétroéclairage éteint. Le plus doux pour l'écran."},  // src/ui/ui_settings.cpp:630
{"Uhrzeit und Datum, gedimmt. Die Uhr springt jede Minute an eine neue Stelle.", "Heure et date, atténuées. L'horloge change de place chaque minute."},  // src/ui/ui_settings.cpp:631
{"Ein Abzeichen mit Uhrzeit hüpft über den Bildschirm und wechselt an jedem Rand die Farbe. Ein eigenes Logo lädst du im Browser-Editor hoch.", "Un badge avec l'heure rebondit sur l'écran et change de couleur à chaque bord. Votre propre logo se charge dans l'éditeur du navigateur."},  // src/ui/ui_settings.cpp:632
{"Zwei Schläger spielen von selbst Ball gegeneinander, oben steht der Punktestand.", "Deux raquettes jouent seules à la balle, le score est affiché en haut."},  // src/ui/ui_settings.cpp:634
{"nicht gestellt", "non réglée"},  // src/ui/ui_settings.cpp:675
{"Diesen Tag gibt es in dem Monat nicht.", "Ce jour n'existe pas dans ce mois."},  // src/ui/ui_settings.cpp:722
{"Uhrzeit gestellt.", "Heure réglée."},  // src/ui/ui_settings.cpp:727
{"Datum und Uhrzeit", "Date et heure"},  // src/ui/ui_settings.cpp:755
{"Jan.", "janv."},  // src/ui/ui_settings.cpp:773
{"Feb.", "févr."},  // src/ui/ui_settings.cpp:773
{"Aug.", "août"},  // src/ui/ui_settings.cpp:773
{"Sep.", "sept."},  // src/ui/ui_settings.cpp:773
{"Okt.", "oct."},  // src/ui/ui_settings.cpp:773
{"Nov.", "nov."},  // src/ui/ui_settings.cpp:773
{"Dez.", "déc."},  // src/ui/ui_settings.cpp:773
{"Anzeige", "Affichage"},  // src/ui/ui_settings.cpp:801
{"Ruhezustand", "Veille"},  // src/ui/ui_settings.cpp:807
{"Starten nach", "Démarrer après"},  // src/ui/ui_settings.cpp:811
{"Nie", "Jamais"},  // src/ui/ui_settings.cpp:811
{"30 Sekunden", "30 secondes"},  // src/ui/ui_settings.cpp:811
{"1 Minute", "1 minute"},  // src/ui/ui_settings.cpp:811
{"2 Minuten", "2 minutes"},  // src/ui/ui_settings.cpp:811
{"5 Minuten", "5 minutes"},  // src/ui/ui_settings.cpp:811
{"10 Minuten", "10 minutes"},  // src/ui/ui_settings.cpp:811
{"30 Minuten", "30 minutes"},  // src/ui/ui_settings.cpp:811
{"Abdunkeln", "Atténuer"},  // src/ui/ui_settings.cpp:815
{"Schwarz", "Noir"},  // src/ui/ui_settings.cpp:815
{"Dunkle Uhr", "Horloge sombre"},  // src/ui/ui_settings.cpp:815
{"Hüpfendes Logo", "Logo rebondissant"},  // src/ui/ui_settings.cpp:815
{"Ball-Duell", "Duel de balle"},  // src/ui/ui_settings.cpp:815
{"Helligkeit im Ruhezustand", "Luminosité en veille"},  // src/ui/ui_settings.cpp:821
{"Helligkeit von Uhr und Logo", "Luminosité de l'horloge et du logo"},  // src/ui/ui_settings.cpp:821
{"Eigenes Logo beim Abprallen umfärben", "Recolorer son propre logo au rebond"},  // src/ui/ui_settings.cpp:829
{"Vorschau", "Aperçu"},  // src/ui/ui_settings.cpp:839
{"Uhrzeit", "Heure"},  // src/ui/ui_settings.cpp:841
{"Mit Internet stellt sich die Uhr selbst. Ohne Internet hier von Hand stellen – der Uhrenchip der Platine behält die Zeit auch ohne Strom.", "Avec internet, l'horloge se règle toute seule. Sans internet, réglez-la ici à la main – la puce RTC de la carte garde l'heure même sans courant."},  // src/ui/ui_settings.cpp:846
{"Mit Internet stellt sich die Uhr selbst, ebenso beim Öffnen des Editors im Browser. Ohne beides hier von Hand stellen. Ohne Uhrenchip geht die Zeit nach einem Stromausfall verloren.", "Avec internet, l'horloge se règle toute seule, de même à l'ouverture de l'éditeur dans le navigateur. Sans l'un ni l'autre, réglez-la ici à la main. Sans puce RTC, l'heure est perdue après une coupure de courant."},  // src/ui/ui_settings.cpp:848
{"Kopfleiste", ""},  // src/ui/ui_settings.cpp:854
{"Nur das Einstellungs-Symbol zeigen", ""},  // src/ui/ui_settings.cpp:855
{"Ohne Seitenreiter, Uhr und Statussymbole – Kacheln und Hintergrundbild reichen dann bis ganz nach oben. Zwischen den Seiten wechselst du durch Wischen; unten zeigen Punkte, auf welcher Seite du bist.", ""},  // src/ui/ui_settings.cpp:856
{"Netzwerkname", "Nom réseau"},  // src/ui/ui_settings.cpp:859
{"Gerät umbenennen", "Renommer l'appareil"},  // src/ui/ui_settings.cpp:870
{"Name in Home Assistant: ", ""},  // src/ui/ui_settings.cpp:871
{". Der Name gilt nur für dieses Panel.", ". Le nom ne vaut que pour ce panneau."},  // src/ui/ui_settings.cpp:871
{"Zigbee-Gerät ", "Appareil Zigbee "},  // src/ui/ui_settings.cpp:876
{"Name gespeichert.", "Nom enregistré."},  // src/ui/ui_settings.cpp:888
{"nicht gestartet", "non démarré"},  // src/ui/ui_settings.cpp:902
{"nicht gefunden – Modul gesteckt und aufgespielt?", "introuvable – module inséré et flashé ?"},  // src/ui/ui_settings.cpp:903
{"verbunden", "connecté"},  // src/ui/ui_settings.cpp:904
{" · Firmware ", " · Firmware "},  // src/ui/ui_settings.cpp:904
{"wird gebildet …", "formation …"},  // src/ui/ui_settings.cpp:908
{"PAN 0x%04X · %s %d", "PAN 0x%04X · %s %d"},  // src/ui/ui_settings.cpp:910
{"geschlossen", "fermé"},  // src/ui/ui_settings.cpp:914
{"offen, noch %d s", "ouvert, encore %d s"},  // src/ui/ui_settings.cpp:916
{"Noch keine Meldungen.", "Pas encore de messages."},  // src/ui/ui_settings.cpp:924
{"wird abgefragt …", "interrogation …"},  // src/ui/ui_settings.cpp:927
{"noch keine Werte", "pas encore de valeurs"},  // src/ui/ui_settings.cpp:928
{"Ausgeschaltet – wirkt nach dem nächsten Neustart des Panels.", "Désactivé – effectif après le prochain redémarrage du panneau."},  // src/ui/ui_settings.cpp:937
{"Anlernen beendet.", "Appairage terminé."},  // src/ui/ui_settings.cpp:943
{"Anlernen 3 Minuten offen – jetzt das Gerät in den Kopplungsmodus bringen.", "Appairage ouvert 3 minutes – mettez maintenant l'appareil en mode appairage."},  // src/ui/ui_settings.cpp:946
{"' && json.back() == '", "' && json.back() == '"},  // src/ui/ui_settings.cpp:968
{"Änderungen verwerfen?", "Abandonner les modifications ?"},  // src/ui/ui_settings.cpp:999
{"Die geänderten Einstellungen wurden noch nicht gespeichert.", "Les paramètres modifiés n'ont pas encore été enregistrés."},  // src/ui/ui_settings.cpp:999
{"Verwerfen", "Abandonner"},  // src/ui/ui_settings.cpp:999
{"Zigbee-Modul nicht verbunden.", "Module Zigbee non connecté."},  // src/ui/ui_settings.cpp:1015
{"Gesendet – das Gerät übernimmt die Einstellungen.", "Envoyé – l'appareil applique les paramètres."},  // src/ui/ui_settings.cpp:1019
{"Name des Geräts", "Nom de l'appareil"},  // src/ui/ui_settings.cpp:1033
{"z. B. „Bewegung Flur“ oder „Taster Bett“. Leer lassen = Modellname.", "p. ex. « Mouvement couloir » ou « Bouton lit ». Vide = nom du modèle."},  // src/ui/ui_settings.cpp:1034
{"Das Gerät ", "L'appareil "},  // src/ui/ui_settings.cpp:1045
{" wird abgemeldet und vergessen. Zum erneuten Verwenden neu anlernen.", " est désinscrit et oublié. Pour le réutiliser, appairez-le à nouveau."},  // src/ui/ui_settings.cpp:1045
{"Gerät entfernen?", "Retirer l'appareil ?"},  // src/ui/ui_settings.cpp:1046
{"Entfernen", "Retirer"},  // src/ui/ui_settings.cpp:1046
{"Gerät entfernt.", "Appareil supprimé."},  // src/ui/ui_settings.cpp:1049
{"Wert von %g bis %g%s%s", "Valeur de %g à %g%s%s"},  // src/ui/ui_settings.cpp:1067
{"Wert außerhalb des erlaubten Bereichs.", "Valeur hors de la plage autorisée."},  // src/ui/ui_settings.cpp:1078
{"Zurück zur Liste", "Retour à la liste"},  // src/ui/ui_settings.cpp:1116
{"Umbenennen", "Renommer"},  // src/ui/ui_settings.cpp:1121
{"Aktuelle Werte", "Valeurs actuelles"},  // src/ui/ui_settings.cpp:1123
{"Noch keine Werte – das Gerät meldet sich bei der nächsten Änderung.", "Pas encore de valeurs – l'appareil se signalera au prochain changement."},  // src/ui/ui_settings.cpp:1126
{"Einstellungen", "Paramètres"},  // src/ui/ui_settings.cpp:1132
{"Werden vom Funkmodul geladen …", "Chargement depuis le module radio …"},  // src/ui/ui_settings.cpp:1135
{"Dieses Gerät hat keine Einstellungen.", "Cet appareil n'a pas de paramètres."},  // src/ui/ui_settings.cpp:1137
{"Mit * markiert: geändert, noch nicht gespeichert.", "Marqué d'un * : modifié, pas encore enregistré."},  // src/ui/ui_settings.cpp:1159
{"Speichern", "Enregistrer"},  // src/ui/ui_settings.cpp:1164
{"Gerät entfernen", "Supprimer l'appareil"},  // src/ui/ui_settings.cpp:1166
{"Zigbee-Netz neu bilden?", "Reformer le réseau Zigbee ?"},  // src/ui/ui_settings.cpp:1169
{"Alle Geräte verlieren die Verbindung und müssen neu angelernt werden. Nur bei Störungen nötig.", "Tous les appareils perdent la connexion et doivent être appairés à nouveau. Seulement nécessaire en cas de dysfonctionnement."},  // src/ui/ui_settings.cpp:1170
{"Neu bilden", "Reformer"},  // src/ui/ui_settings.cpp:1170
{"Netz wird neu gebildet …", "Reformation du réseau …"},  // src/ui/ui_settings.cpp:1173
{"Zigbee-Kanal wechseln?", ""},  // src/ui/ui_settings.cpp:1191
{"Das Modul fordert alle Geräte auf, mit umzuziehen. Geräte am Netz folgen meist sofort, Batteriegeräte erst beim nächsten Aufwachen – manche müssen neu angelernt werden.", ""},  // src/ui/ui_settings.cpp:1192
{"Wechseln", ""},  // src/ui/ui_settings.cpp:1194
{"Kanalwechsel angefordert – dauert etwa 15 Sekunden.", ""},  // src/ui/ui_settings.cpp:1196
{"Kanalmessung läuft – Ergebnis gleich unter „Meldungen des Moduls“.", ""},  // src/ui/ui_settings.cpp:1210
{"Empfang wird abgefragt – Ergebnis unter „Meldungen des Moduls“.", ""},  // src/ui/ui_settings.cpp:1214
{"Geräte werden neu eingerichtet.", ""},  // src/ui/ui_settings.cpp:1218
{"Zigbee-Modul neu starten?", ""},  // src/ui/ui_settings.cpp:1221
{"Netz und Geräte bleiben erhalten. Das Modul ist nach etwa 10 Sekunden wieder da.", ""},  // src/ui/ui_settings.cpp:1221
{"Neu starten", "Redémarrer"},  // src/ui/ui_settings.cpp:1222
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
{"Zigbee-Modul", "Module Zigbee"},  // src/ui/ui_settings.cpp:1279
{"Funkmodul im Steckplatz verwenden", "Utiliser le module radio de l'emplacement"},  // src/ui/ui_settings.cpp:1280
{"Funkmodul", "Module radio"},  // src/ui/ui_settings.cpp:1290
{"Modul", "Module"},  // src/ui/ui_settings.cpp:1292
{"Zigbee-Netz", "Réseau Zigbee"},  // src/ui/ui_settings.cpp:1293
{"Anlernen", "Appairer"},  // src/ui/ui_settings.cpp:1294
{"Anlernen beenden", "Terminer l'appairage"},  // src/ui/ui_settings.cpp:1297
{"Gerät anlernen", "Appairer un appareil"},  // src/ui/ui_settings.cpp:1297
{"„Gerät anlernen“ öffnet das Netz für 3 Minuten. Dann das Gerät in den Kopplungsmodus bringen (meist Taste lange drücken oder Lampe mehrmals aus- und einschalten). Das Modul fragt neue Geräte selbst ab und richtet die Meldungen ein.", "« Appairer un appareil » ouvre le réseau pendant 3 minutes. Mettez ensuite l'appareil en mode appairage (généralement appui long sur la touche ou éteindre/allumer la lampe plusieurs fois). Le module interroge lui-même les nouveaux appareils et configure les notifications."},  // src/ui/ui_settings.cpp:1300
{"Noch keine Geräte angelernt.", "Aucun appareil appairé pour l'instant."},  // src/ui/ui_settings.cpp:1312
{"Ohne Funkmodul keine Geräte.", "Sans module radio, pas d'appareils."},  // src/ui/ui_settings.cpp:1312
{"Gerät antippen: Werte, Einstellungen, Name, Entfernen.", "Touchez un appareil : valeurs, paramètres, nom, suppression."},  // src/ui/ui_settings.cpp:1323
{"Meldungen des Moduls", "Messages du module"},  // src/ui/ui_settings.cpp:1328
{"Netz neu bilden", "Reformer le réseau"},  // src/ui/ui_settings.cpp:1334
{"Firmware", "Firmware"},  // src/ui/ui_settings.cpp:1375
{"IP-Adresse", "Adresse IP"},  // src/ui/ui_settings.cpp:1375
{"WLAN-Signal", "Signal Wi-Fi"},  // src/ui/ui_settings.cpp:1375
{"Geräteliste", "Liste des appareils"},  // src/ui/ui_settings.cpp:1375
{"Touch", "Tactile"},  // src/ui/ui_settings.cpp:1376
{"Akku", "Batterie"},  // src/ui/ui_settings.cpp:1376
{"Freier Speicher", "Mémoire libre"},  // src/ui/ui_settings.cpp:1376
{"Laufzeit", "Durée de fonctionnement"},  // src/ui/ui_settings.cpp:1376
{"Aus – zum Einschalten antippen. Ab Werk aus.", "Désactivé – toucher pour activer. Désactivé par défaut."},  // src/ui/ui_settings.cpp:1383
{"Schreibt auf die SD-Karte: ", "Écrit sur la carte SD : "},  // src/ui/ui_settings.cpp:1384
{"An – SD-Karte wird eingebunden …", "Activé – montage de la carte SD …"},  // src/ui/ui_settings.cpp:1385
{"An – keine SD-Karte, nur die letzten 64 KB im Arbeitsspeicher (im Editor unter Info ansehen).", "Activé – pas de carte SD, seulement les derniers 64 Ko en mémoire vive (à consulter dans l'éditeur sous Info)."},  // src/ui/ui_settings.cpp:1386
{"Debug-Log läuft – alle Meldungen werden mitgeschrieben.", "Journal de débogage actif – tous les messages sont enregistrés."},  // src/ui/ui_settings.cpp:1392
{"Debug-Log ist aus.", "Le journal de débogage est désactivé."},  // src/ui/ui_settings.cpp:1392
{"aus (einschalten im Editor unter Netzwerk)", "désactivé (activer dans l'éditeur sous Réseau)"},  // src/ui/ui_settings.cpp:1401
{"nicht bereit", ""},  // src/ui/ui_settings.cpp:1410
{" – passend wäre ", ""},  // src/ui/ui_settings.cpp:1411
{" (passend)", ""},  // src/ui/ui_settings.cpp:1411
{" – Update läuft …", ""},  // src/ui/ui_settings.cpp:1412
{"oder http://%s.local/", "ou http://%s.local/"},  // src/ui/ui_settings.cpp:1422
{"nicht verbunden", "non connecté"},  // src/ui/ui_settings.cpp:1426
{" (Bridge offline)", " (Bridge offline)"},  // src/ui/ui_settings.cpp:1430
{"Zustände werden neu abgefragt.", "Les états sont redemandés."},  // src/ui/ui_settings.cpp:1451
{"Panel neu starten?", "Redémarrer le panneau ?"},  // src/ui/ui_settings.cpp:1455
{"Das dauert etwa zehn Sekunden.", "Cela prend environ dix secondes."},  // src/ui/ui_settings.cpp:1455
{"Funkmodul-Update läuft – bitte warten, das Panel startet danach neu.", ""},  // src/ui/ui_settings.cpp:1466
{"Funkmodul aktualisieren?", ""},  // src/ui/ui_settings.cpp:1469
{"Lädt die passende Firmware aus dem Internet und schreibt sie in den Funkchip (etwa eine Minute). Danach startet das Panel neu.", ""},  // src/ui/ui_settings.cpp:1470
{"Aktualisieren", ""},  // src/ui/ui_settings.cpp:1471
{"Funkmodul aus SD-Datei aktualisieren?", ""},  // src/ui/ui_settings.cpp:1474
{"Schreibt die Datei c6.bin von der SD-Karte in den Funkchip. Danach startet das Panel neu.", ""},  // src/ui/ui_settings.cpp:1474
{"Info", "Info"},  // src/ui/ui_settings.cpp:1480
{"Layout-Editor im Browser", "Éditeur de disposition dans le navigateur"},  // src/ui/ui_settings.cpp:1487
{"Zustände neu abfragen", "Redemander les états"},  // src/ui/ui_settings.cpp:1496
{"Funkmodul (ESP32-C6)", ""},  // src/ui/ui_settings.cpp:1499
{"Firmware im Funkchip", ""},  // src/ui/ui_settings.cpp:1502
{"Funkmodul aktualisieren", ""},  // src/ui/ui_settings.cpp:1506
{"Aus SD-Datei c6.bin", ""},  // src/ui/ui_settings.cpp:1507
{"Der Funkchip für WLAN und Bluetooth hat eine eigene Firmware. Passt sie nicht zur Panel-Firmware, lädt das Panel die richtige aus dem Internet und schreibt sie selbst – nur auf Knopfdruck, danach Neustart.", ""},  // src/ui/ui_settings.cpp:1509
{"Fehlersuche (Debug-Log)", "Diagnostic (journal de débogage)"},  // src/ui/ui_settings.cpp:1517
{"Debug-Log auf die SD-Karte schreiben", "Écrire le journal de débogage sur la carte SD"},  // src/ui/ui_settings.cpp:1522
{"Alle Meldungen mit Uhrzeit, alle 60 s Speicher, WLAN und Verbindungen. Dateien je bis 1 MB, die letzten 10. Ansehen und herunterladen im Editor unter Einstellungen → Info.", "Tous les messages avec l'heure, toutes les 60 s mémoire, Wi-Fi et connexions. Fichiers de 1 Mo max., les 10 derniers. À consulter et télécharger dans l'éditeur sous Paramètres → Info."},  // src/ui/ui_settings.cpp:1533
{"Projekt auf GitHub", "Projet sur GitHub"},  // src/ui/ui_settings.cpp:1542
{"Unterstütze das Projekt", "Soutenez le projet"},  // src/ui/ui_settings.cpp:1543
{"Gefällt dir das Panel? Über eine kleine Spende freue ich mich:", "Le panneau vous plaît ? Un petit don me ferait plaisir :"},  // src/ui/ui_settings.cpp:1550
{"Sicherung läuft …", "Sauvegarde en cours …"},  // src/ui/ui_settings.cpp:1585
{"Sicherung liegt auf der SD-Karte.", "La sauvegarde est sur la carte SD."},  // src/ui/ui_settings.cpp:1588
{"Diese Sicherung ist unvollständig.", "Cette sauvegarde est incomplète."},  // src/ui/ui_settings.cpp:1598
{"Layout, Einstellungen und Hintergründe werden durch den Stand vom ", "La disposition, les paramètres et les fonds sont remplacés par l'état du"},  // src/ui/ui_settings.cpp:1602
{" ersetzt. Danach startet das Panel neu.", ". Le panneau redémarre ensuite."},  // src/ui/ui_settings.cpp:1603
{"Sicherung einspielen?", "Restaurer la sauvegarde ?"},  // src/ui/ui_settings.cpp:1604
{"Einspielen", "Restaurer"},  // src/ui/ui_settings.cpp:1604
{"Sicherung wird eingespielt …", "Restauration de la sauvegarde …"},  // src/ui/ui_settings.cpp:1605
{"Die Sicherung vom ", "La sauvegarde du"},  // src/ui/ui_settings.cpp:1622
{" wird von der SD-Karte entfernt.", " sera supprimée de la carte SD."},  // src/ui/ui_settings.cpp:1622
{"Sicherung löschen?", "Supprimer la sauvegarde ?"},  // src/ui/ui_settings.cpp:1623
{"Löschen", "Supprimer"},  // src/ui/ui_settings.cpp:1623
{"Sicherung", "Sauvegarde"},  // src/ui/ui_settings.cpp:1631
{"Sichert Layout, Namen, Einstellungen, Logo und Hintergründe auf die microSD-Karte. Achtung: WLAN- und MQTT-Passwörter stehen dort lesbar.", ""},  // src/ui/ui_settings.cpp:1632
{"SD-Karte", "Carte SD"},  // src/ui/ui_settings.cpp:1636
{"Karte (FAT32 oder exFAT) einstecken und das Panel neu starten.", "Insérez une carte (FAT32 ou exFAT) et redémarrez le panneau."},  // src/ui/ui_settings.cpp:1637
{" frei von ", " libres sur"},  // src/ui/ui_settings.cpp:1643
{"Jetzt sichern", "Sauvegarder maintenant"},  // src/ui/ui_settings.cpp:1646
{"Tippen zum Einspielen", "Toucher pour restaurer"},  // src/ui/ui_settings.cpp:1648
{"Noch keine Sicherung auf der Karte.", "Aucune sauvegarde sur la carte pour l'instant."},  // src/ui/ui_settings.cpp:1652
{"%d Hintergrund", "%d fond"},  // src/ui/ui_settings.cpp:1658
{"%d Hintergründe", "%d fonds"},  // src/ui/ui_settings.cpp:1658
{"unvollständig", "incomplète"},  // src/ui/ui_settings.cpp:1659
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
{"Stand", "État"},  // src/ui/ui_settings.cpp:1851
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
{"Regel „%s“ ausgeführt", "Règle « %s » exécutée"},  // src/ui/ui_settings.cpp:1961
{"Regeln", "Règles"},  // src/ui/ui_settings.cpp:1967
{"Automatisch schalten, direkt am Display: wenn etwas passiert (Taster, Bewegungsmelder, Kachel, Uhrzeit), und falls eine Bedingung stimmt, dann Aktionen ausführen. Läuft auch, wenn Home Assistant nicht erreichbar ist. Angelegt und bearbeitet werden Regeln im Editor im Browser (Knopf „Regeln“).", ""},  // src/ui/ui_settings.cpp:1967
{"Noch keine Regel angelegt.", "Aucune règle pour l'instant."},  // src/ui/ui_settings.cpp:1971
{"Pfeil: Regel sofort ausführen (ohne Auslöser und Bedingung). Schalter: Regel an/aus.", "Flèche : exécuter la règle tout de suite (sans déclencheur ni condition). Interrupteur : règle activée/désactivée."},  // src/ui/ui_settings.cpp:1998
{"IP-Adresse ", "Adresse IP"},  // src/ui/ui_settings.cpp:2167
{"Panel-WLAN 192.168.4.1", "Wi-Fi du panneau 192.168.4.1"},  // src/ui/ui_settings.cpp:2168
{"Antippen zum Abbrechen", ""},  // src/ui/ui_voice.cpp:61
{"Ich höre …", ""},  // src/ui/ui_voice.cpp:86
{"Einen Moment …", ""},  // src/ui/ui_voice.cpp:86
{"Das hat nicht geklappt", ""},  // src/ui/ui_voice.cpp:87
// --- nicht mehr im Quelltext gefunden ---
{"Alde Compact 3020", "Alde Compact 3020"},
{"Alde Compact 3030", "Alde Compact 3030"},
{"Alde Compact 3030 Plus", "Alde Compact 3030 Plus"},
{"LIN-Pins nicht eingestellt", "Broches LIN non configurées"},
{"Keine Antwort vom Alde-Kessel (LIN)", "Pas de réponse de la chaudière Alde (LIN)"},
{"Störung am Alde-Kessel", "Défaut sur la chaudière Alde"},
{"Befehl wird übertragen …", "Envoi de la commande …"},
{"Musik", "Musique"},
{"-Wunused-function", "-Wunused-function"},
{"Super B", "Super B"},
{"Power Quarry / Shentec", "Power Quarry / Shentec"},
{"Renogy", "Renogy"},
{"Renogy Pro", "Renogy Pro"},
{"Renogy BT-1/BT-2", "Renogy BT-1/BT-2"},
{"Renogy Laderegler", "Régulateur de charge Renogy"},
{"Renogy DC-DC-Lader", "Chargeur DC-DC Renogy"},
{"Renogy Wechselrichter", "Onduleur Renogy"},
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
{"SuperSense Tankmodul", "Module de réservoir SuperSense"},
{"Ruuvi", "Ruuvi"},
{"SwitchBot Meter", "SwitchBot Meter"},
{"Simarine STRx", "Simarine STRx"},
{"BTHome", "BTHome"},
{"Dieselheizung", "Chauffage diesel"},
{"Kühlbox", "Glacière"},
{"SuperB", "SuperB"},
{"super b", "super b"},
{"Warte …", "Attente …"},
{"lesen ", "lire "},
{"schreiben ", "écrire "},
{"ohne-Antw ", "sans-rép "},
{"notify ", "notify "},
{"Super B Epsilon V2", "Super B Epsilon V2"},
{"Super B ", "Super B "},
{" – Schreiben abgelehnt", " – écriture refusée"},
{" – nichts empfangen", " – rien reçu"},
{" – empfangen %u B:", " – reçu %u o :"},
{"Anmeldung abgelehnt – dieser Akku wird noch nicht unterstuetzt", "Connexion refusée – cette batterie n'est pas encore prise en charge"},
{" (MAC umgedreht)", " (MAC inversée)"},
{"Passwort abgelehnt – bitte neu eintragen", "Mot de passe refusé – veuillez le ressaisir"},
{"Das Passwort muss 6 Zeichen haben", "Le mot de passe doit comporter 6 caractères"},
{"mit-Antw", "avec-rép"},
{"JBD, Variante FFF0", "JBD, variante FFF0"},
{"JBD, Variante FFE0", "JBD, variante FFE0"},
{"Dieselheizung FFE0", "Chauffage diesel FFE0"},
{"Dieselheizung FFE0/FFE2", "Chauffage diesel FFE0/FFE2"},
{"Dieselheizung FFF0", "Chauffage diesel FFF0"},
{"Verbindung getrennt", "Connexion fermée"},
{"Kopplung abgelehnt – braucht der Akku eine PIN?", "Appairage refusé – la batterie a-t-elle besoin d'un code PIN ?"},
{"Akku verlangt eine Kopplungs-PIN – bitte eintragen", "La batterie demande un code PIN d'appairage – veuillez le saisir"},
{"vom Bluetooth-Stack abgelehnt", "refusé par la pile Bluetooth"},
{"Unbekannte Protokollversion ", "Version de protocole inconnue "},
{"Unverschluesselt, obwohl ein Schluessel eingetragen ist – Paket verworfen", "Non chiffré alors qu'une clé est saisie – paquet ignoré"},
{"Verschluesselt – Schluessel aus der Simarine-App (32 Zeichen) als PIN / Passwort eintragen", "Chiffré – saisir la clé de l'appli Simarine (32 caractères) comme code PIN / mot de passe"},
{"Warte auf Geraetedaten …", "Attente des données de l'appareil …"},
{"Schluessel passt nicht", "La clé ne correspond pas"},
{"Kein gueltiger Fuellstand", "Niveau de remplissage invalide"},
{"Fenster offen", "Fenêtre ouverte"},
{"Fenster zu", "Fenêtre fermée"},
{"Tür offen", "Porte ouverte"},
{"Tür zu", "Porte fermée"},
{"keine Bewegung", "pas de mouvement"},
{"Nässe!", "Humidité !"},
{"Rauch!", "Fumée !"},
{"CO!", "CO !"},
{"Gas!", "Gaz !"},
{"Batterie schwach", "Pile faible"},
{"Manipulation", "Manipulation"},
{"Erschütterung", "Vibration"},
{"Taster: kurz", "Bouton : court"},
{"Taster: doppelt", "Bouton : double"},
{"Taster: dreifach", "Bouton : triple"},
{"Taster: lang", "Bouton : long"},
{"Taster: sehr lang", "Bouton : très long"},
{"Taster: lang doppelt", "Bouton : long double"},
{"Taster: lang dreifach", "Bouton : long triple"},
{"Kein BTHome v2", "Pas de BTHome v2"},
{"Verschluesselt – Schluessel (32 Zeichen) als PIN / Passwort eintragen", "Chiffré – saisir la clé (32 caractères) comme code PIN / mot de passe"},
{"Gefunden: %s \"%s\" %d dBm, %s%s%s", "Trouvé : %s \"%s\" %d dBm, %s%s%s"},
{" (Super-B-Dienst)", " (service Super B)"},
{" ASCII", " ASCII"},
{" binaer", " binaire"},
{"Verbinde …", "Connexion …"},
{"nicht loeschbar", "non effaçable"},
{"Verbinde %s …%s", "Connexion %s …%s"},
{" (gekoppelt)", " (appairé)"},
{"Nicht erreichbar – Akku in Reichweite? App geschlossen?", "Injoignable – batterie à portée ? Appli fermée ?"},
{" – PIN falsch?", " – code PIN incorrect ?"},
{"Kopplung abgelehnt – PIN pruefen", "Appairage refusé – vérifier le code PIN"},
{"Kopplung fehlgeschlagen", "Échec de l'appairage"},
{"Verbunden, aber keine Werte – siehe Protokoll", "Connecté, mais pas de valeurs – voir le journal"},
{"Verbunden, warte auf Werte …", "Connecté, attente des valeurs …"},
{"Renogy ", "Renogy "},
{", Modell ", ", modèle "},
{"Dieselheizung: %s", "Chauffage diesel : %s"},
{"Bitte an der Kühlbox die Settings-Taste drücken …", "Appuyez sur la touche Settings de la glacière …"},
{"Kuehlbox: gekoppelt (Bind %u)", "Glacière : appairée (Bind %u)"},
{"Super B: Anfrage nicht gesendet", "Super B : requête non envoyée"},
{"SuperSense: Init nicht bestaetigt", "SuperSense : initialisation non confirmée"},
{"Fuellstand: ", "Niveau : "},
{" Byte ", " octet "},
{"keine Verbindung", "pas de connexion"},
{"Akku verlangt vermutlich ein Passwort (wie in der App) – bitte als PIN eintragen", "La batterie demande probablement un mot de passe (comme dans l'appli) – saisissez-le comme code PIN"},
{"Bluetti ", "Bluetti "},
{"EcoFlow-Seriennummer fehlt – bitte ueber die Suche neu hinzufuegen", "Numéro de série EcoFlow manquant – rajoutez-la via la recherche"},
{"EcoFlow-Benutzer-ID fehlt – im Editor (Power Stations) anmelden", "ID utilisateur EcoFlow manquant – connectez-vous dans l'éditeur (Power Stations)"},
{"~11014642E00201FD35\r", "~11014642E00201FD35\r"},
{"Warte auf Werte … (Broadcast in der Simarine-App an? App getrennt?)", "Attente des valeurs … (diffusion activée dans l'appli Simarine ? Appli déconnectée ?)"},
{"Warte auf Werte …", "Attente des valeurs …"},
{"Keine Werte – Sensor in Reichweite?", "Pas de valeurs – capteur à portée ?"},
{"Suche gestartet (60 s)", "Recherche lancée (60 s)"},
{"Ungültige Adresse", "Adresse invalide"},
{"Dieses Gerät ist schon eingerichtet", "Cet appareil est déjà configuré"},
{"Kein Platz mehr – es sind schon so viele Bluetooth-Geräte eingerichtet, wie möglich sind", "Plus de place – le nombre maximal d'appareils Bluetooth est déjà configuré"},
{"EcoFlow bitte über „Power Stations suchen“ hinzufügen (Seriennummer nötig)", "Ajoutez EcoFlow via « Rechercher des Power Stations » (numéro de série requis)"},
{"Eingerichtet: %s \"%s\"", "Configuré : %s \"%s\""},
{"E-Mail und Passwort eingeben", "Saisissez l'e-mail et le mot de passe"},
{"Anmeldung läuft schon", "Connexion déjà en cours"},
{"Melde an …", "Enregistrement …"},
{"Zu wenig Speicher für die Anmeldung", "Mémoire insuffisante pour la connexion"},
{"EcoFlow ist in dieser Firmware nicht eingebaut", "EcoFlow n'est pas inclus dans ce firmware"},
{"AC", "AC"},
{"DC", "DC"},
{"Stufe", "Niveau"},
{"Soll-°C", "°C cons."},
{"rein ", "entrée "},
{"raus ", "sortie "},
{" ppm", " ppm"},
{"Fehler E", "Erreur E"},
{"an", "marche"},
{"aus", "arrêt"},
{"Stufe ", "Niveau "},
{"Soll ", "Consigne "},
{"kein Tanksensor angeschlossen", "aucun capteur de réservoir connecté"},
{" mV", " mV"},
{" (max)", " (max)"},
{" (min)", " (min)"},
{"Zelle ", "Cellule "},
{"Wh", "Wh"},
{"Selbsttest", "Autotest"},
{"Zündung", "Allumage"},
{"kühlt ab", "refroidissement"},
{"lüftet", "ventilation"},
{"Betrieb", "Fonctionnement"},
{"Solltemperatur", "Température de consigne"},
{"Innenraum", "Intérieur"},
{"Brennkammer", "Chambre de combustion"},
{"Spannung", "Tension"},
{"CO", "CO"},
{" rechts", " droite"},
{" links", " gauche"},
{"Innen", "Intérieur"},
{"Soll", "Consigne"},
{"Max", "Max"},
{"Temperatur", "Température"},
{"Luftfeuchte", "Humidité"},
{"Luftdruck", "Pression atmosphérique"},
{"CO2", "CO2"},
{"Feinstaub PM2,5", "Particules PM2,5"},
{"Tank 1", "Réservoir 1"},
{"Tank 2", "Réservoir 2"},
{"Tank 3", "Réservoir 3"},
{"Tank 4", "Réservoir 4"},
{"Frischwasser", "Eau propre"},
{"Grauwasser", "Eaux grises"},
{"Schwarzwasser", "Eaux noires"},
{"Kraftstoff", "Carburant"},
{"Inhalt", "Contenu"},
{"Tankart", "Type de réservoir"},
{"verschluesselt", "chiffré"},
{"Tanks", "Réservoirs"},
{"Ladephase", "Phase de charge"},
{"Heute", "Aujourd'hui"},
{"Last", "Charge"},
{"Ladestrom", "Courant de charge"},
{"Eingang", "Entrée"},
{"Leistung", "Puissance"},
{"Ausgang", "Sortie"},
{"Hz", "Hz"},
{"Ladezustand", "État de charge"},
{"AC-Ausgang", "Sortie AC"},
{"DC-Ausgang", "Sortie DC"},
{"AC-Eingang", "Entrée AC"},
{"DC-Eingang", "Entrée DC"},
{"Restzeit", "Autonomie restante"},
{"Strom", "Courant"},
{"Starter", "Démarrage"},
{"lädt", "en charge"},
{"Zyklen", "Cycles"},
{"Gesundheit", "Santé"},
{"Kapazität", "Capacité"},
{" Ah", " Ah"},
{"Zellen", "Cellules"},
{"0x%lX", "0x%lX"},
{"Alarmcode", "Code d'alarme"},
{"entlädt", "en décharge"},
{"Ruhe", "repos"},
{", niedrig", ", faible"},
{", Laden aus", ", charge désactivée"},
{", Entladen aus", ", décharge désactivée"},
{"in Ordnung", "OK"},
{"CST816T (ID %02X, FW %u)", "CST816T (ID %02X, FW %u)"},
{"Touch %s %d,%d", "Touch %s %d,%d"},
{"  %d,%d", "  %d,%d"},
{"CST816T (I2C 0x15)", "CST816T (I2C 0x15)"},
{"Verbunden, warte auf Daten …", "Connecté, en attente des données …"},
{"Netz/TCP, errno %d", "Réseau/TCP, errno %d"},
{"vom GX abgelehnt (%d)", "refusé par le GX (%d)"},
{"MQTT-Fehler %d", "Erreur MQTT %d"},
{"Zugang abgelehnt – Passwort prüfen", "Accès refusé – vérifiez le mot de passe"},
{"GX %s nicht erreichbar – MQTT am GX eingeschaltet?", "GX %s injoignable – MQTT activé sur le GX ?"},
{"Verbunden, warte auf die Portal-ID des GX …", "Connecté, en attente de l'ID de portail du GX …"},
{"Cerbo GX ", "Cerbo GX "},
{"Ladegerät", "Chargeur"},
{"Wechselrichter", "Onduleur"},
{"DC-System", "Système CC"},
{"Solarregler", "Régulateur solaire"},
{"Lichtmaschinenregler", "Régulateur d'alternateur"},
{"DC-DC-Lader", "Chargeur DC-DC"},
{"{\"value\": ", "{\"value\": "},
{"Livewell", "Vivier"},
{"Öl", "Huile"},
{"Benzin", "Essence"},
{"Diesel", "Diesel"},
{"Flüssiggas", "GPL"},
{"LNG", "GNL"},
{"Hydrauliköl", "Huile hydraulique"},
{"Rohwasser", "Eau brute"},
{"Tank", "Réservoir"},
{"Kühlschrank", "Réfrigérateur"},
{"Raum", "Habitacle"},
{"Außen", "Extérieur"},
{"Warmwasser", "Eau chaude"},
{"Gefrierfach", "Congélateur"},
{"Tür", "Porte"},
{"Bilgepumpe", "Pompe de cale"},
{"Bilgealarm", "Alarme de cale"},
{"Einbruchalarm", "Alarme anti-intrusion"},
{"Rauchmelder", "Détecteur de fumée"},
{"Feueralarm", "Alarme incendie"},
{"CO2-Alarm", "Alarme CO2"},
{"Generator", "Groupe électrogène"},
{"Digitaleingang", "Entrée numérique"},
{"GX nicht verbunden", "GX non connecté"},
{"Relais ", "Relais "},
{" Feuchte", " humidité"},
{"keine Trennung seit dem Start", "aucune déconnexion depuis le démarrage"},
{"ohne Fehlermeldung", "sans message d'erreur"},
{"Nur Laden", "Chargeur seul"},
{"Nur Wechselrichter", "Onduleur seul"},
{"Ein", "Marche"},
{"Unbekannt", "Inconnu"},
{"Landstrom", "Branchement à quai"},
{"Prüfe ", "Vérification "},
{"Gefunden: ", "Trouvé : "},
{" (Portal-ID ", " (ID de portail "},
{"WLAN des GX", "Wi-Fi du GX"},
{"Suche ", "Recherche "},
{"Durchsuche das Netz ", "Exploration du réseau "},
{"Fund", "Résultat"},
{"Kein GX gefunden. Am GX: Einstellungen > Dienste > MQTT einschalten.", "Aucun GX trouvé. Sur le GX : Paramètres > Services > activer MQTT."},
{"Kein WLAN – zuerst mit dem Netz des GX verbinden.", "Pas de Wi-Fi – connectez-vous d'abord au réseau du GX."},
{"Suche …", "Recherche …"},
{"Suche konnte nicht starten (Speicher).", "Impossible de lancer la recherche (mémoire)."},
{"Zigbee (eingebaut)", "Zigbee (intégré)"},
{"Shelly (Bluetooth)", "Shelly (Bluetooth)"},
{"Zigbee2MQTT", "Zigbee2MQTT"},
{"{\"t\":\"err\",\"e\":\"Zugangscode falsch oder Verbindung am Panel aus\"}", "{\"t\":\"err\",\"e\":\"Code d'accès incorrect ou connexion désactivée sur le panneau\"}"},
{"offline", "hors ligne"},
{"Deckenlicht", "Plafonnier"},
{"Wandlicht", "Applique murale"},
{"Bettlicht links", "Lumière lit gauche"},
{"Bettlicht rechts", "Lumière lit droite"},
{"Licht Dusche", "Lumière douche"},
{"Licht Waschraum", "Lumière cabinet de toilette"},
{"Ambientelicht 1", "Lumière d'ambiance 1"},
{"Ambientelicht 2", "Lumière d'ambiance 2"},
{"Ambientelicht 3", "Lumière d'ambiance 3"},
{"Zusatzlicht links", "Lumière supplémentaire gauche"},
{"Zusatzlicht Mitte", "Lumière supplémentaire centre"},
{"Zusatzlicht rechts", "Lumière supplémentaire droite"},
{"Küchenlicht", "Lumière cuisine"},
{"Außenlicht", "Lumière extérieure"},
{"Licht Therme", "Lumière chaudière"},
{"Fußbodenlicht", "Lumière au sol"},
{"Dimmer 0", "Variateur 0"},
{"Dimmer 1", "Variateur 1"},
{"Dimmer 2", "Variateur 2"},
{"Dimmer 3", "Variateur 3"},
{"Dimmer 4", "Variateur 4"},
{"Licht Klimaanlage", "Lumière climatisation"},
{"Fußbodenheizung", "Plancher chauffant"},
{"Therme", "Chaudière"},
{"Klimaanlage", "Climatisation"},
{"Hauptschalter", "Interrupteur principal"},
{"Zündung (D+)", "Contact (D+)"},
{"Heizung", "Chauffage"},
{"Heizung elektrisch", "Chauffage électrique"},
{"Heizung Gas", "Chauffage gaz"},
{"Truma Heizung", "Chauffage Truma"},
{"Truma Warmwasser", "Eau chaude Truma"},
{"Klimaanlage (Truma)", "Climatisation (Truma)"},
{"Ultraheat", "Ultraheat"},
{"Innentemperatur", "Température intérieure"},
{"Außentemperatur", "Température extérieure"},
{"Batterietemperatur", "Température batterie"},
{"Heizung Soll", "Consigne chauffage"},
{"Warmwasser Soll", "Consigne eau chaude"},
{"Truma Raum Soll", "Consigne Truma habitacle"},
{"Truma Wasser Soll", "Consigne Truma eau"},
{"Klima Soll", "Consigne climatisation"},
{"Batterie Spannung", "Tension batterie"},
{"Batterie Strom", "Courant batterie"},
{"Batterie Ladezustand", "État de charge batterie"},
{"Batterie Restzeit", "Autonomie batterie"},
{"Bordspannung", "Tension de bord"},
{"Ultraheat Leistung", "Puissance Ultraheat"},
{"Kühlschrank Stufe", "Niveau réfrigérateur"},
{"TH_", "TH_"},
{"[hobby] %s", "[hobby] %s"},
{"Kabel: UART%d RX %d TX %d, 115200 Baud", "Câble : UART%d RX %d TX %d, 115200 bauds"},
{"Verbinde mit dem LSG …", "Connexion à la centrale …"},
{"Kabel: Variablenliste %s (%u Namen)", "Câble : liste des variables %s (%u noms)"},
{"ohne !end", "sans !end"},
{"Keine Antwort vom LSG – Verkabelung (RS232-Wandler, RX/TX) prüfen", "Pas de réponse de la centrale – vérifier le câblage (convertisseur RS232, RX/TX)"},
{"Keine Daten mehr vom LSG", "Plus de données de la centrale"},
{"Kabel -> %s (%s)", "Câble -> %s (%s)"},
{"Kabel: Nummer von %s unbekannt – Befehl verworfen", "Câble : numéro de %s inconnu – commande ignorée"},
{"RX/TX-Pin und UART einstellen", "Régler la broche RX/TX et l'UART"},
{"Box getrennt (Grund %d)", "Boîtier déconnecté (raison %d)"},
{"Keine Box gewählt", "Aucun boîtier sélectionné"},
{"Suche Box …", "Recherche du boîtier …"},
{"Hobby getrennt", "Hobby déconnecté"},
{"Bordbatterie", "Batterie cellule"},
{"Hobby: nicht gestartet", "Hobby : non démarré"},
{"Hobby: Bluetooth %s (Box %s) – %s", "Hobby : Bluetooth %s (boîtier %s) – %s"},
{"Hobby: Kabel %s (UART%d RX %d TX %d) – %s, %u Nummern aus !gvl", "Hobby : câble %s (UART%d RX %d TX %d) – %s, %u numéros de !gvl"},
{"  %-24s %s", "  %-24s %s"},
{"  $%d = %s (nicht ausgewertet)", "  $%d = %s (non évalué)"},
{"Box %s: Dienst/Kanal fehlt", "Boîtier %s : service/canal manquant"},
{"Box %s: Abo fehlgeschlagen", "Boîtier %s : abonnement échoué"},
{"Box antwortet nicht wie erwartet", "Le boîtier ne répond pas comme prévu"},
{"Box nicht erreichbar – in Reichweite? App getrennt?", "Boîtier injoignable – à portée ? Appli déconnectée ?"},
{"Box %s: Verbindung fehlgeschlagen", "Boîtier %s : échec de connexion"},
{"Box %s verbunden", "Boîtier %s connecté"},
{"net-BT_ID-", "net-BT_ID-"},
{"net-BT_VARS", "net-BT_VARS"},
{"Box -> %s%s", "Boîtier -> %s%s"},
{" (fehlgeschlagen)", " (échec)"},
{"Hobby", "Hobby"},
{"Wasserpumpe", "Pompe à eau"},
{"Batteriestrom", "Courant batterie"},
{"Starterbatterie", "Batterie de démarrage"},
{"Batterie Ladestand", "Niveau de charge batterie"},
{"Abwasser", "Eaux usées"},
{"Solar angeschlossen", "Solaire connecté"},
{"SCU-Spannung", "Tension SCU"},
{"AdBlue", "AdBlue"},
{"Fahrertür", "Porte conducteur"},
{"Beifahrertür", "Porte passager"},
{"Solarspannung", "Tension solaire"},
{"Solarstrom", "Courant solaire"},
{"Deckenlicht Wohnen", "Plafonnier séjour"},
{"Ambiente Wohnen", "Ambiance séjour"},
{"Ambiente Schlafen", "Ambiance chambre"},
{"Nachtlicht", "Veilleuse"},
{"Licht Bad", "Lumière salle d'eau"},
{"Licht Küche", "Lumière cuisine"},
{"Lichtgruppe Wohnen", "Groupe de lumières séjour"},
{"LED-Leiste außen", "Bande LED extérieure"},
{"Lichtgruppe Privat", "Groupe de lumières privé"},
{"Licht Sitzgruppe", "Lumière coin repas"},
{"Leselicht Schlafen", "Liseuse chambre"},
{"Kühlschrank Eco", "Réfrigérateur Eco"},
{"Kühlschranktür", "Porte du réfrigérateur"},
{"Lithium Spannung", "Tension lithium"},
{"Lithium Strom", "Courant lithium"},
{"Lithium Temperatur", "Température lithium"},
{"Lithium Ladestand", "Niveau de charge lithium"},
{"Netzspannung", "Tension secteur"},
{"EhcI/4kTEgd2MC4zMi4wGNr5ws4GIgIKAA==", "EhcI/4kTEgd2MC4zMi4wGNr5ws4GIgIKAA=="},
{"ErUKCMO2AhIHdjAuMzIuMBja+cLOBiKfChqcCgoKCAEQAVIEY2FuMAoKCAIQAVIEY2FuMAoKCAMQAVIEY2FuMAoKCAQQAVIEY2FuMAoKCAUQAVIEY2FuMAoKCAYQAVIEY2FuMAoKCAcQAVIEY2FuMAoKCAgQAVIEY2FuMAoKCAkQAVIEY2FuMAoKCAoQAVIEY2FuMAoKCAsQAVIEY2FuMAoKCAwQAVIEY2FuMAoKCA0QAVIEY2FuMAoKCA4QAVIEY2FuMAoKCA8QAVIEY2FuMAoKCBAQAVIEY2FuMAoKCBEQAVIEY2FuMAoKCBIQAVIEY2FuMAoKCBMQAVIEY2FuMAoKCBQQAVIEY2FuMAoKCBUQAVIEY2FuMAoKCBYQAVIEY2FuMAoKCBcQAVIEY2FuMAoKCAEQA1IEbGluMQoKCAIQA1IEbGluMQoKCAMQA1IEbGluMQoKCAQQA1IEbGluMQoKCAUQA1IEbGluMQoKCAYQA1IEbGluMQoKCAcQA1IEbGluMQoKCAgQA1IEbGluMQoKCAkQA1IEbGluMQoKCAoQA1IEbGluMQoKCAsQA1IEbGluMQoKCAwQA1IEbGluMQoKCA0QA1IEbGluMQoKCA4QA1IEbGluMQoKCA8QA1IEbGluMQoKCBAQA1IEbGluMQoKCBEQA1IEbGluMQoKCBIQA1IEbGluMQoKCBMQA1IEbGluMQoKCBQQA1IEbGluMQoKCBUQA1IEbGluMQoKCBYQA1IEbGluMQoKCAEQCFIEbGluMgoKCAIQCFIEbGluMgoKCAMQCFIEbGluMgoKCAQQCFIEbGluMgoKCAUQCFIEbGluMgoKCAYQCFIEbGluMgoKCAcQCFIEbGluMgoECAEQCwoECAIQCwoECAEQDAoECAIQDAoECAMQDAoECAEQDwoECAIQDwoECAMQDwoECAEQEAoECAIQEAoECAEQEwoECAIQEwoECAEQFQoECAIQFQoECAEQFgoECAIQFgoECAEQGAoECAIQGAoECAMQGAoECAEQGQoECAIQGQoECAEQGwoECAIQGwoECAMQGwoECAEQHgoECAIQHgoECAMQHgoECAQQHgoECAUQHgoECAYQHgoECAcQHgoECAgQHgoECAkQHgoECAoQHgoECAsQHgoECAwQHgoECA0QHgoECA4QHgoKCAEQIlIEbGluMQoKCAIQIlIEbGluMQoKCAMQIlIEbGluMQoKCAQQIlIEbGluMQoKCAUQIlIEbGluMQoKCAYQIlIEbGluMQoKCAcQIlIEbGluMQoECAEQJQoECAIQJQoECAEQKwoECAIQKwoECAEQLAoECAIQLAoKCAgQLVIEbGluMQoKCAkQLVIEbGluMQoKCAoQLVIEbGluMQoKCAsQLVIEbGluMQoKCAgQMVIEbGluMQoKCAoQMVIEbGluMQoKCAsQMVIEbGluMQoKCAQQOlIEbGluMQoKCAUQOlIEbGluMQoKCAYQOlIEbGluMQoKCAcQOlIEbGluMQoKCAgQOlIEbGluMQoKCAkQOlIEbGluMQoKCAoQOlIEbGluMQoKCAsQOlIEbGluMQoKCAwQOlIEbGluMQoKCA0QOlIEbGluMQoKCA4QOlIEbGluMQoKCAEQY1IEY2FuMgoKCAIQY1IEY2FuMgoKCAMQY1IEY2FuMgoKCAQQY1IEY2FuMgoKCAUQY1IEY2FuMgoKCAYQY1IEY2FuMgoKCAcQY1IEY2FuMgoKCAgQY1IEY2FuMgoKCAkQY1IEY2FuMgoKCAoQY1IEY2FuMg==", "ErUKCMO2AhIHdjAuMzIuMBja+cLOBiKfChqcCgoKCAEQAVIEY2FuMAoKCAIQAVIEY2FuMAoKCAMQAVIEY2FuMAoKCAQQAVIEY2FuMAoKCAUQAVIEY2FuMAoKCAYQAVIEY2FuMAoKCAcQAVIEY2FuMAoKCAgQAVIEY2FuMAoKCAkQAVIEY2FuMAoKCAoQAVIEY2FuMAoKCAsQAVIEY2FuMAoKCAwQAVIEY2FuMAoKCA0QAVIEY2FuMAoKCA4QAVIEY2FuMAoKCA8QAVIEY2FuMAoKCBAQAVIEY2FuMAoKCBEQAVIEY2FuMAoKCBIQAVIEY2FuMAoKCBMQAVIEY2FuMAoKCBQQAVIEY2FuMAoKCBUQAVIEY2FuMAoKCBYQAVIEY2FuMAoKCBcQAVIEY2FuMAoKCAEQA1IEbGluMQoKCAIQA1IEbGluMQoKCAMQA1IEbGluMQoKCAQQA1IEbGluMQoKCAUQA1IEbGluMQoKCAYQA1IEbGluMQoKCAcQA1IEbGluMQoKCAgQA1IEbGluMQoKCAkQA1IEbGluMQoKCAoQA1IEbGluMQoKCAsQA1IEbGluMQoKCAwQA1IEbGluMQoKCA0QA1IEbGluMQoKCA4QA1IEbGluMQoKCA8QA1IEbGluMQoKCBAQA1IEbGluMQoKCBEQA1IEbGluMQoKCBIQA1IEbGluMQoKCBMQA1IEbGluMQoKCBQQA1IEbGluMQoKCBUQA1IEbGluMQoKCBYQA1IEbGluMQoKCAEQCFIEbGluMgoKCAIQCFIEbGluMgoKCAMQCFIEbGluMgoKCAQQCFIEbGluMgoKCAUQCFIEbGluMgoKCAYQCFIEbGluMgoKCAcQCFIEbGluMgoECAEQCwoECAIQCwoECAEQDAoECAIQDAoECAMQDAoECAEQDwoECAIQDwoECAMQDwoECAEQEAoECAIQEAoECAEQEwoECAIQEwoECAEQFQoECAIQFQoECAEQFgoECAIQFgoECAEQGAoECAIQGAoECAMQGAoECAEQGQoECAIQGQoECAEQGwoECAIQGwoECAMQGwoECAEQHgoECAIQHgoECAMQHgoECAQQHgoECAUQHgoECAYQHgoECAcQHgoECAgQHgoECAkQHgoECAoQHgoECAsQHgoECAwQHgoECA0QHgoECA4QHgoKCAEQIlIEbGluMQoKCAIQIlIEbGluMQoKCAMQIlIEbGluMQoKCAQQIlIEbGluMQoKCAUQIlIEbGluMQoKCAYQIlIEbGluMQoKCAcQIlIEbGluMQoECAEQJQoECAIQJQoECAEQKwoECAIQKwoECAEQLAoECAIQLAoKCAgQLVIEbGluMQoKCAkQLVIEbGluMQoKCAoQLVIEbGluMQoKCAsQLVIEbGluMQoKCAgQMVIEbGluMQoKCAoQMVIEbGluMQoKCAsQMVIEbGluMQoKCAQQOlIEbGluMQoKCAUQOlIEbGluMQoKCAYQOlIEbGluMQoKCAcQOlIEbGluMQoKCAgQOlIEbGluMQoKCAkQOlIEbGluMQoKCAoQOlIEbGluMQoKCAsQOlIEbGluMQoKCAwQOlIEbGluMQoKCA0QOlIEbGluMQoKCA4QOlIEbGluMQoKCAEQY1IEY2FuMgoKCAIQY1IEY2FuMgoKCAMQY1IEY2FuMgoKCAQQY1IEY2FuMgoKCAUQY1IEY2FuMgoKCAYQY1IEY2FuMgoKCAcQY1IEY2FuMgoKCAgQY1IEY2FuMgoKCAkQY1IEY2FuMgoKCAoQY1IEY2FuMg=="},
{"EhsIqdQjEgd2MC4zMi4wGNr5ws4GIgZKBAoCCAA=", "EhsIqdQjEgd2MC4zMi4wGNr5ws4GIgZKBAoCCAA="},
{"EhcIn7UFEgd2MC4zMi4wGNv5ws4GKgIaAA==", "EhcIn7UFEgd2MC4zMi4wGNv5ws4GKgIaAA=="},
{"EhcItPYkEgd2MC4zMi4wGNv5ws4GYgIKAA==", "EhcItPYkEgd2MC4zMi4wGNv5ws4GYgIKAA=="},
{"EhcIjI8GEgd2MC4zMi4wGNv5ws4GSgIKAA==", "EhcIjI8GEgd2MC4zMi4wGNv5ws4GSgIKAA=="},
{"EhUIjekiEgd2MC4zMi4wGNz5ws4GegA=", "EhUIjekiEgd2MC4zMi4wGNz5ws4GegA="},
{"Nicht gekoppelt", "Non appairé"},
{"On", "On"},
{"Off", "Off"},
{"Simply Open Camper", "Simply Open Camper"},
{"Melde Panel bei der SCU an – ggf. am Bedienteil bestätigen …", "Enregistrement du panneau auprès de la SCU – confirmer sur l'unité de commande si nécessaire …"},
{"Anmeldung nicht gesendet", "Enregistrement non envoyé"},
{"SCU lehnt die Anmeldung ab – QR-Code/Token prüfen", "La SCU refuse l'enregistrement – vérifier le code QR/jeton"},
{"SCU hat die Anmeldung nicht bestätigt", "La SCU n'a pas confirmé l'enregistrement"},
{"TLS-Verbindung …", "Connexion TLS …"},
{"SCU antwortet nicht – CONNECTION gedrückt?", "La SCU ne répond pas – CONNECTION appuyé ?"},
{"Abonniere Werte …", "Abonnement …"},
{"Getrennt – suche SCU …", "Déconnecté – recherche de la SCU …"},
{"Verbindungsfehler", "Erreur de connexion"},
{"Befehl nicht gesendet", "Commande non envoyée"},
{"Keine Werte mehr – verbinde neu", "Plus de valeurs – reconnexion"},
{"Kopple …", "Appairage …"},
{"Verbindung fehlgeschlagen", "Échec de la connexion"},
{"Kopplung abgelehnt – an der SCU „CONNECTION“ drücken", "Appairage refusé – appuyez sur « CONNECTION » sur la SCU"},
{"Verschlüsselung fehlgeschlagen – neu koppeln?", "Échec du chiffrement – appairer à nouveau ?"},
{"Verbindung abgebrochen", "Connexion interrompue"},
{"Kein Hymer-Gerät (Dienst fehlt)", "Pas un appareil Hymer (service manquant)"},
{"Kein Hymer-Gerät", "Pas un appareil Hymer"},
{"Kein Hymer-Gerät (UART fehlt)", "Pas un appareil Hymer (UART manquant)"},
{"Suche SCU …", "Recherche de la SCU …"},
{"Hymer getrennt", "Hymer déconnecté"},
{"Kopplung läuft – an der SCU „CONNECTION“ drücken", "Appairage en cours – appuyez sur « CONNECTION » sur la SCU"},
{"Hymer: %s", "Hymer : %s"},
{"  gekoppelt: %s  Identitaet %s  wirbt als %s", "  appairé : %s  identité %s  s'annonce comme %s"},
{"  Kopplung laeuft: %s, verbunden: %s, TLS/Werte: %s", "  appairage en cours : %s, connecté : %s, TLS/valeurs : %s"},
{"  Ziel beim Koppeln: %s, letzter Bonding-Status der SCU: %d", "  cible de l'appairage : %s, dernier état de liaison de la SCU : %d"},
{"  Gesehene Kandidaten (2 = sicher Hymer, 1 = nur Nordic UART):", "  Candidats vus (2 = sûrement Hymer, 1 = seulement Nordic UART) :"},
{"    (noch keine)", "    (aucun pour l'instant)"},
{"    %s typ %u  %4d dBm  Wertung %u  vor %lus  \"%s\"%s", "    %s type %u  %4d dBm  score %u  il y a %lus  \"%s\"%s"},
{"  (gesperrt)", "  (bloqué)"},
{"Hymer", "Hymer"},
{"Basic ZWhnLXByb2QtbW9iaWxlLWFwcC10ZWNobmljYWwtdXNlcjpaez96Ois3bVFhNXZAb2VlNV0lZEVeUSpxeDh9WXIoYWw1eFNUaC05LERdYm48OzhWbzh1PGclc8OcLShOMyV5", "Basic ZWhnLXByb2QtbW9iaWxlLWFwcC10ZWNobmljYWwtdXNlcjpaez96Ois3bVFhNXZAb2VlNV0lZEVeUSpxeDh9WXIoYWw1eFNUaC05LERdYm48OzhWbzh1PGclc8OcLShOMyV5"},
{"Melde mich beim Hymer-Konto an …", "Connexion au compte Hymer …"},
{"Accept", "Accept"},
{"application/json, text/plain, */*", "application/json, text/plain, */*"},
{"Content-Type", "Content-Type"},
{"User-Agent", "User-Agent"},
{"Hymer-Server nicht erreichbar – ist das WLAN mit Internet verbunden?", "Serveur Hymer injoignable – le Wi-Fi est-il connecté à Internet ?"},
{"Anmeldung abgelehnt (%d) – E-Mail, Passwort oder App-Kennung prüfen", "Connexion refusée (%d) – vérifier l'e-mail, le mot de passe ou l'ID d'appli"},
{"Anmeldung fehlgeschlagen (HTTP %d)", "Échec de la connexion (HTTP %d)"},
{"Anmeldung: kein Zugangs-Token erhalten", "Connexion : aucun jeton d'accès reçu"},
{"Prüfe den QR-Code …", "Vérification du code QR …"},
{"Hole das Bestätigungs-Token …", "Récupération du jeton de confirmation …"},
{"Bestätigungs-Token nicht erhalten (HTTP %d)", "Jeton de confirmation non reçu (HTTP %d)"},
{"Bestätigungs-Token leer – Antwort des Servers unbekannt", "Jeton de confirmation vide – réponse du serveur inconnue"},
{"Token erhalten. Jetzt an der SCU „CONNECTION“ drücken und koppeln.", "Jeton reçu. Appuyez maintenant sur « CONNECTION » sur la SCU et appairez."},
{"Token erhalten, Fahrzeug erkannt. Jetzt an der SCU „CONNECTION“ drücken und koppeln.", "Jeton reçu, véhicule reconnu. Appuyez maintenant sur « CONNECTION » sur la SCU et appairez."},
{"Die Anmeldung läuft schon", "La connexion est déjà en cours"},
{"E-Mail und Passwort fehlen", "E-mail et mot de passe manquants"},
{"Eigene App-Kennung gewählt, aber keine eingetragen", "ID d'appli personnalisé choisi, mais aucun saisi"},
{"Der Text aus dem QR-Code fehlt", "Le texte du code QR manque"},
{"Starte …", "Démarrage …"},
{"nicht eingebaut", "non intégré"},
{"Kein Speicher für TLS", "Pas de mémoire pour TLS"},
{"TLS: Record kaputt", "TLS : enregistrement corrompu"},
{"TLS: Auffüllung falsch", "TLS : remplissage incorrect"},
{"TLS: Prüfsumme falsch", "TLS : somme de contrôle incorrecte"},
{"TLS: kein Zertifikat", "TLS : pas de certificat"},
{"TLS: Zertifikat unlesbar", "TLS : certificat illisible"},
{"TLS: RSA fehlgeschlagen", "TLS : échec RSA"},
{"master secret", "master secret"},
{"key expansion", "key expansion"},
{"client finished", "client finished"},
{"TLS: Finished unerwartet", "TLS : Finished inattendu"},
{"server finished", "server finished"},
{"TLS: Finished passt nicht", "TLS : Finished ne correspond pas"},
{"TLS: ServerHello kaputt", "TLS : ServerHello corrompu"},
{"TLS: Version nicht unterstützt", "TLS : version non prise en charge"},
{"TLS: Verschlüsselung nicht unterstützt", "TLS : chiffrement non pris en charge"},
{"TLS: Zertifikat fehlt", "TLS : certificat manquant"},
{"TLS: Zertifikat kaputt", "TLS : certificat corrompu"},
{"TLS: Schlüsseltausch nicht unterstützt", "TLS : échange de clés non pris en charge"},
{"TLS: SCU meldet Fehler %d", "TLS : la SCU signale l'erreur %d"},
{"TLS: Nachricht zu groß", "TLS : message trop grand"},
{"TLS: Datenstrom kaputt", "TLS : flux de données corrompu"},
{"Satellit ", "Satellite "},
{" (MPU-6050)", " (MPU-6050)"},
{"Ruuvi ", "Ruuvi "},
{"Wasserwaage ist ausgeschaltet.", "Le niveau est désactivé."},
{"Der Sensor liefert gerade keinen Wert.", "Le capteur ne fournit aucune valeur pour le moment."},
{"Sensor wurde gerade gewechselt.", "Le capteur vient d'être changé."},
{"Abgebrochen.", "Annulé."},
{"Jetzt mit beiden Vorderrädern auf die Keile fahren (oder die Front anders anheben), dann „Weiter“.", "Montez maintenant les deux roues avant sur les cales (ou soulevez l'avant autrement), puis « Suivant »."},
{"Jetzt das Stützrad ein gutes Stück hochkurbeln (Deichsel hoch), dann „Weiter“.", "Remontez maintenant bien la roue jockey (timon vers le haut), puis « Suivant »."},
{"Kaum Neigung gemessen – die Front bitte etwas mehr anheben und noch einmal „Weiter“.", "Presque aucune inclinaison mesurée – soulevez un peu plus l'avant et appuyez encore sur « Suivant »."},
{"Längs passt jetzt. Optional: nur mit den rechten Rädern auf Keile fahren, dann „Weiter“ – oder „Fertig“.", "Le sens longitudinal est réglé. Facultatif : montez seulement les roues droites sur les cales, puis « Suivant » – ou « Terminé »."},
{"Längs passt jetzt. Optional: die rechte Seite anheben (Hubstütze/Keil), dann „Weiter“ – oder „Fertig“.", "Le sens longitudinal est réglé. Facultatif : soulevez le côté droit (béquille/cale), puis « Suivant » – ou « Terminé »."},
{"Kaum Neigung zur Seite gemessen – die rechte Seite bitte etwas mehr anheben.", "Presque aucune inclinaison latérale mesurée – soulevez un peu plus le côté droit."},
{"Fertig – die Einbaulage ist eingestellt. Jetzt wieder gerade hinstellen und bei Bedarf den Nullpunkt setzen.", "Terminé – la position de montage est réglée. Remettez le véhicule à niveau et réglez le point zéro si besoin."},
{"Fertig – die Einbaulage ist eingestellt.", "Terminé – la position de montage est réglée."},
{"Bitte den Assistenten neu starten.", "Veuillez relancer l'assistant."},
{"Wasserwaage", "Niveau"},
{"Kein Sensor gewählt – in der Weboberfläche einstellen.", "Aucun capteur choisi – à régler dans l'interface web."},
{"Sensor liefert keine Neigung.", "Le capteur ne fournit pas d'inclinaison."},
{"Ausgerichtet", "De niveau"},
{"Rechts ", "Côté droit "},
{"Links ", "Côté gauche "},
{" anheben", " plus haut"},
{"Stützrad ", "Roue jockey "},
{" hoch", " vers le haut"},
{" runter", " vers le bas"},
{"Vorne rechts", "Avant droite"},
{"Vorne links", "Avant gauche"},
{"Hinten rechts", "Arrière droite"},
{"Hinten links", "Arrière gauche"},
{" – Keile zu klein", " – cales trop petites"},
{" auffahren", " sur les cales"},
{" · Cerbo ", " · Cerbo "},
{" · Hobby ", " · Hobby "},
{" · Votronic ", " · Votronic "},
{" · Hymer ", " · Hymer "},
{"11 kg (Europa)", "11 kg (Europe)"},
{"6 kg (Europa)", "6 kg (Europe)"},
{"14 kg (Europa)", "14 kg (Europe)"},
{"20 lb (USA)", "20 lb (États-Unis)"},
{"30 lb (USA)", "30 lb (États-Unis)"},
{"40 lb (USA)", "40 lb (États-Unis)"},
{"Pro Check", "Pro Check"},
{"Pro-200", "Pro-200"},
{"Pro Check H2O", "Pro Check H2O"},
{"Lippert BottleCheck", "Lippert BottleCheck"},
{"Pro Plus", "Pro Plus"},
{"Pro Plus (Mobilfunk)", "Pro Plus (cellulaire)"},
{"TD40/TD200 (Mobilfunk)", "TD40/TD200 (cellulaire)"},
{"Pro Check Universal", "Pro Check Universal"},
{"Pro-200B", "Pro-200B"},
{"Check Standard", "Check Standard"},
{"Check XL", "Check XL"},
{"Check eTrailer", "Check eTrailer"},
{"Senso4s Basic", "Senso4s Basic"},
{"Senso4s Plus", "Senso4s Plus"},
{"Mopeka", "Mopeka"},
{"Warte auf Sensor … (misst alle 15 Minuten)", "Attente du capteur … (mesure toutes les 15 minutes)"},
{"Kein Empfang – außer Reichweite?", "Pas de réception – hors de portée ?"},
{"Nicht bereit – Nullabgleich in der Senso4s-App", "Pas prêt – tarage dans l'appli Senso4s"},
{"Einstellfehler – Flaschengewicht/Inhalt in der Senso4s-App prüfen", "Erreur de réglage – vérifier le poids/contenu de la bouteille dans l'appli Senso4s"},
{"Batterien leer", "Piles vides"},
{"Warnung:", "Avertissement :"},
{" Temperatur", " température"},
{" Neigung", " inclinaison"},
{" Bewegung", " mouvement"},
{"Warte auf Sensor …", "En attente du capteur …"},
{"Kein Echo – Sensor richtig angebracht?", "Pas d'écho – capteur bien fixé ?"},
{"Ungültige Bluetooth-Adresse", "Adresse Bluetooth invalide"},
{"Dieser Sensor ist schon eingerichtet", "Ce capteur est déjà configuré"},
{"Es sind höchstens vier Mopeka-Sensoren möglich", "Quatre capteurs Mopeka au maximum"},
{"Gasflasche", "Bouteille de gaz"},
{"Höhe muss zwischen 0 und 3000 mm liegen", "La hauteur doit être comprise entre 0 et 3000 mm"},
{"Leer und voll liegen zu dicht beieinander", "Vide et plein sont trop proches"},
{"Ungültiger Inhalt", "Contenance invalide"},
{"Sensor nicht gefunden", "Capteur introuvable"},
{"MQTT-Gerät", "Appareil MQTT"},
{"OFF", "OFF"},
{"Nicht verbunden.", "Non connecté."},
{"Tank %d", "Réservoir %d"},
{"Temperatur %d", "Température %d"},
{"Analog %d", "Analogique %d"},
{"Neigung längs", "Inclinaison longitudinale"},
{"Neigung quer", "Inclinaison transversale"},
{"Eingang %d", "Entrée %d"},
{"Schalter %d", "Interrupteur %d"},
{"Sensor", "Capteur"},
{"Satellit", "Satellite"},
{"UDP", "UDP"},
{", UDP", ", UDP"},
{"Bluetooth", "Bluetooth"},
{", Bluetooth", ", Bluetooth"},
{"Schalter nicht gefunden.", "Interrupteur introuvable."},
{"Satellit unbekannt.", "Satellite inconnu."},
{"Der Satellit ist gerade nicht erreichbar.", "Le satellite est actuellement injoignable."},
{"Senden fehlgeschlagen.", "Échec de l'envoi."},
{"GX", "GX"},
{"Hobby ist gerade nicht verbunden (Hauptschalter nur über das Kabel).", "Hobby n'est pas connecté actuellement (interrupteur principal seulement par câble)."},
{"Der GX ist nicht verbunden oder das Relais steht nicht auf „manuell“.", "Le GX n'est pas connecté ou le relais n'est pas sur « manuel »."},
{"Hymer ist gerade nicht verbunden.", "Hymer n'est pas connecté actuellement."},
{" (HA)", " (HA)"},
{" (MQTT)", " (MQTT)"},
{"Victron GX (MQTT)", "Victron GX (MQTT)"},
{"Hymer Connect (Bluetooth)", "Hymer Connect (Bluetooth)"},
{"Hobby (Bluetooth/CI-BUS)", "Hobby (Bluetooth/CI-BUS)"},
{"WLAN ist am Panel aus – Satelliten lassen sich nur mit WLAN einrichten.", "Le Wi-Fi du panneau est désactivé – les satellites ne se configurent qu'avec le Wi-Fi."},
{"Am Panel ist noch kein Heimnetz eingerichtet.", "Aucun Wi-Fi de camping n'est encore configuré sur le panneau."},
{"Es wird gerade schon ein Satellit eingerichtet.", "Un satellite est déjà en cours de configuration."},
{"Der Satellit ist nicht mehr im Einrichtungsmodus – am Satelliten erneut BOOT 3 s halten.", "Le satellite n'est plus en mode configuration – maintenez à nouveau BOOT 3 s sur le satellite."},
{"Verbinde mit dem Satelliten …", "Connexion au satellite …"},
{"Verbindung zum Satelliten fehlgeschlagen.", "Échec de la connexion au satellite."},
{"Der Satellit hat eine ältere Firmware – bitte zuerst aktualisieren.", "Le satellite a un ancien firmware – veuillez d'abord le mettre à jour."},
{"Schlüssel des Satelliten ungültig.", "Clé du satellite invalide."},
{"Schlüsseltausch fehlgeschlagen.", "Échec de l'échange de clés."},
{"Übertrage WLAN-Daten (verschlüsselt) für ", "Transfert des données Wi-Fi (chiffrées) pour "},
{"Übertragen fehlgeschlagen.", "Échec du transfert."},
{"Satellit verbindet sich mit dem WLAN …", "Le satellite se connecte au Wi-Fi …"},
{"Eingerichtet.", "Configuré."},
{"Eingerichtet – IP ", "Configuré – IP "},
{"Satellit meldet: ", "Le satellite signale : "},
{"Keine Rückmeldung vom Satelliten (WLAN erreichbar?).", "Pas de réponse du satellite (Wi-Fi joignable ?)."},
{"SOC-SAT-PAIR-ENC", "SOC-SAT-PAIR-ENC"},
{"SOC-SAT-PAIR-MAC", "SOC-SAT-PAIR-MAC"},
{"keine SD-Karte am Gerät", "pas de carte SD dans l'appareil"},
{"SPI-Bus nicht verfügbar", "Bus SPI indisponible"},
{"Gen2+", "Gen2+"},
{"Gen1", "Gen1"},
{"Shelly", "Shelly"},
{"kein Bluetooth-RPC (Gen1 oder in der Shelly-App ausgeschaltet)", "pas de RPC Bluetooth (Gen1 ou désactivé dans l'appli Shelly)"},
{"RPC-Kanäle fehlen", "Canaux RPC manquants"},
{"Senden fehlgeschlagen", "Échec de l'envoi"},
{"Antwort zu groß", "Réponse trop grande"},
{"keine Antwort", "pas de réponse"},
{"Antwort unlesbar", "Réponse illisible"},
{"Fehler ", "Défaut"},
{"Shelly verlangt ein Passwort", "Shelly demande un mot de passe"},
{"Passwort falsch", "Mot de passe incorrect"},
{"Anmeldung unlesbar", "Connexion illisible"},
{"\",\"algorithm\":\"SHA-256\"}", "\",\"algorithm\":\"SHA-256\"}"},
{"schon eingerichtet", "déjà configuré"},
{"Kein Platz mehr – es sind schon 8 Shellys eingerichtet.", "Plus de place – 8 Shelly sont déjà configurés."},
{"Warte auf erste Verbindung …", "Attente de la première connexion …"},
{"Shelly.GetDeviceInfo", "Shelly.GetDeviceInfo"},
{"Light.", "Light."},
{"Switch.", "Switch."},
{"Toggle", "Toggle"},
{"Set", "Set"},
{"Shelly.GetStatus", "Shelly.GetStatus"},
{"nicht erreichbar – in Reichweite? Bluetooth am Shelly an?", "injoignable – à portée ? Bluetooth activé sur le Shelly ?"},
{"Kein Empfang – Sensor schlaeft (Rad steht) oder ausser Reichweite", "Pas de réception – le capteur dort (roue à l'arrêt) ou hors de portée"},
{"Reifendruck nicht gestartet", "Pression des pneus non démarrée"},
{"Es sind höchstens sechs Reifensensoren möglich", "Six capteurs de pneus au maximum"},
{"vorne links", "avant gauche"},
{"vorne rechts", "avant droite"},
{"hinten links", "arrière gauche"},
{"hinten rechts", "arrière droite"},
{"Warte auf erste Messung …", "En attente de la première mesure …"},
{"Verbindung fehlgeschlagen – ist die App verbunden?", "Échec de la connexion – l'application est-elle connectée ?"},
{"Unbekanntes Gerät (Dienst fehlt)", "Appareil inconnu (service manquant)"},
{"Passwort nicht lesbar", "Mot de passe illisible"},
{"Messung läuft …", "Mesure en cours …"},
{"Unplausibler Messwert", "Mesure invraisemblable"},
{"Kein Messwert erhalten", "Aucune mesure reçue"},
{"Apple", "Apple"},
{"Microsoft", "Microsoft"},
{"Samsung", "Samsung"},
{"Google", "Google"},
{"Victron", "Victron"},
{"Nordic", "Nordic"},
{"Garmin", "Garmin"},
{"Huami", "Huami"},
{"===== Bluetooth in Reichweite (%lu s, aktive Suche) =====", "===== Bluetooth à portée (%lu s, recherche active) ====="},
{" – Liste voll", " – liste pleine"},
{"Nach Hersteller:", "Par fabricant :"},
{" %s %d,", " %s %d,"},
{" 0x%04X %d,", " 0x%04X %d,"},
{"Staerkste Sender:", "Émetteurs les plus forts :"},
{"0x%04X", "0x%04X"},
{"  %s %4d dBm %5lu Pakete  %-9s %s", "  %s %4d dBm %5lu paquets  %-9s %s"},
{"Kein Speicher fuer die Zaehlung", "Pas de mémoire pour le comptage"},
{"SOC-Panel", "SOC-Panel"},
{"Nicht gefunden – außer Reichweite?", "Introuvable – hors de portée ?"},
{"Es sind höchstens vier Gasflaschen möglich", "Quatre bouteilles de gaz au maximum"},
{"Gasflasche ", "Bouteille de gaz"},
{"CP Plus hat den Befehl abgelehnt (Code %u)", "Le CP Plus a refusé la commande (code %u)"},
{"Keine Rückmeldung vom CP Plus", "Pas de réponse du CP Plus"},
{"Truma CP Plus", "Truma CP Plus"},
{"Hoch", "Élevé"},
{"Boost", "Boost"},
{"Keine Verbindung zum CP Plus (LIN)", "Pas de connexion au CP Plus (LIN)"},
{"Warte auf Anmeldung – am CP Plus „PR SET“ > Init ausführen", "En attente d'enregistrement – lancer « PR SET » > Init sur le CP Plus"},
{"Warte auf Status …", "En attente de l'état …"},
{"Störung, Code %d", "Défaut, code %d"},
{"Lese Werte …", "Lecture des valeurs …"},
{"Anmeldung am Bedienteil fehlgeschlagen", "Échec de l'enregistrement sur le panneau de commande"},
{"Getrennt", "Déconnecté"},
{"Kopplung abgelehnt – am iNet X „Gerät hinzufügen“ öffnen", "Appairage refusé – ouvrir « Ajouter un appareil » sur l'iNet X"},
{"Abonnieren abgelehnt – neu koppeln?", "Abonnement refusé – appairer à nouveau ?"},
{"Suche Bedienteil …", "Recherche du panneau de commande …"},
{"Truma iNet X", "Truma iNet X"},
{"Komfort", "Confort"},
{"Schnell", "Rapide"},
{"Kopplung läuft – am iNet X „Gerät hinzufügen“ wählen", "Appairage – choisir « Ajouter un appareil » sur l'iNet X"},
{"Warte auf Daten …", "En attente de données …"},
{"Schlüssel passt nicht", "La clé ne correspond pas"},
{"Gerätetyp 0x%02X wird nicht unterstützt", "Le type d'appareil 0x%02X n'est pas pris en charge"},
{"Der Schlüssel muss 32 Zeichen lang sein (0–9, a–f)", "La clé doit comporter 32 caractères (0–9, a–f)"},
{"Es sind höchstens sechs Victron-Geräte möglich", "Six appareils Victron au maximum"},
{"Windgenerator", "Éolienne"},
{"Wellengenerator", "Générateur d'arbre"},
{"Lichtmaschine", "Alternateur"},
{"Brennstoffzelle", "Pile à combustible"},
{"Wassergenerator", "Hydrogénérateur"},
{"DC/DC-Ladegerät", "Chargeur DC/DC"},
{"AC-Ladegerät", "Chargeur AC"},
{"Verbraucher", "Consommateur"},
{"Elektroantrieb", "Propulsion électrique"},
{"Batteriemonitor", "Contrôleur de batterie"},
{"Ladebooster", "Chargeur CC-CC"},
{"Power Station", "Power Station"},
{"BatteryProtect", "BatteryProtect"},
{"Lithium-Akku", "Batterie lithium"},
{"Victron-Gerät", "Appareil Victron"},
{"Sparbetrieb", "Basse consommation"},
{"Bulk", "Bulk"},
{"Absorption", "Absorption"},
{"Erhaltung", "Floating"},
{"Lagerung", "Stockage"},
{"Ausgleichsladung", "Égalisation"},
{"Durchleitung", "Passthru"},
{"Power Assist", "Power Assist"},
{"Netzteil", "Alimentation"},
{"Startet", "Démarrage"},
{"Wiederholte Absorption", "Absorption répétée"},
{"Auto-Ausgleich", "Égalisation auto"},
{"BatterySafe", "BatterySafe"},
{"Externe Steuerung", "Commande externe"},
{"[victron-ctl] %s", "[victron-ctl] %s"},
{"Geraet verlangt PIN – gebe sie ein (%s)", "L'appareil demande le code PIN – saisie (%s)"},
{"getrennt (Grund %d)", "déconnecté (raison %d)"},
{"Wird geschaltet …", "Commutation …"},
{"Wird eingestellt …", "Réglage en cours …"},
{"Victron-Steuerung: %u Auftraege offen", "Commande Victron : %u tâches en attente"},
{"  %s Typ %u Modus %d Strom %.1f A – %s", "  %s type %u mode %d courant %.1f A – %s"},
{"Kopplung abgelehnt – PIN aus VictronConnect prüfen", "Appairage refusé – vérifier le code PIN de VictronConnect"},
{"Gerät antwortet nicht wie erwartet", "L'appareil ne répond pas comme prévu"},
{"Nicht erreichbar – VictronConnect getrennt? In Reichweite?", "Injoignable – VictronConnect déconnecté ? À portée ?"},
{"Gerät hat den Schalter nicht bestätigt", "L'appareil n'a pas confirmé la commutation"},
{"Gerät hat den Ladestrom nicht bestätigt", "L'appareil n'a pas confirmé le courant de charge"},
{"Gerät liefert keine Werte – PIN/Firmware prüfen", "L'appareil ne fournit pas de valeurs – vérifier code PIN/firmware"},
{"Votronic Batterie", "Votronic batterie"},
{"Votronic Solar", "Votronic solaire"},
{"Votronic Ladegerät", "Votronic chargeur"},
{"Votronic Ladebooster", "Votronic chargeur DC-DC"},
{"[votronic] %s", "[votronic] %s"},
{"U3 (Erhaltung)", "U3 (floating)"},
{"I (Hauptladung)", "I (charge principale)"},
{"Blei-Säure", "Plomb-acide"},
{"Blei-Gel", "Plomb-gel"},
{"AGM 14,4 V", "AGM 14,4 V"},
{"AGM 14,7–14,8 V", "AGM 14,7–14,8 V"},
{"LiFePO4 13,9 V", "LiFePO4 13,9 V"},
{"LiFePO4 14,2 V", "LiFePO4 14,2 V"},
{"LiFePO4 14,4 V", "LiFePO4 14,4 V"},
{"LiFePO4 14,6 V", "LiFePO4 14,6 V"},
{"LiFePO4 14,8 V", "LiFePO4 14,8 V"},
{"lädt Batterie 1", "charge batterie 1"},
{"lädt Batterie 2", "charge batterie 2"},
{"Netzleistung begrenzt", "puissance secteur limitée"},
{"AES aktiv", "AES actif"},
{"Votronic", "Votronic"},
{"keine Daten mehr", "plus de données"},
{"Kabel: UART%d RX %d, 1000 Baud", "Câble : UART%d RX %d, 1000 bauds"},
{"Keine Daten mehr – Kabel prüfen", "Plus de données – vérifier le câble"},
{"Empfange Daten, aber keine gültigen Rahmen – RX-Pin/Pegel prüfen", "Données reçues, mais aucune trame valide – vérifier la broche RX/le niveau"},
{"RX-Pin und UART einstellen", "Régler la broche RX et l'UART"},
{"S-BC getrennt (Grund %d)", "S-BC déconnecté (raison %d)"},
{"Kopplung abgelehnt – PIN prüfen, Taste am S-BC kurz drücken", "Appairage refusé – vérifier le code PIN, appuyer brièvement sur la touche du S-BC"},
{"S-BC verlangt PIN – gebe sie ein (%s)", "Le S-BC demande le code PIN – saisie (%s)"},
{"Kopplung %s (authentifiziert %d, gespeichert %d)", "Appairage %s (authentifié %d, enregistré %d)"},
{"Kein S-BC gewählt", "Aucun S-BC choisi"},
{"Suche S-BC …", "Recherche du S-BC …"},
{"Restkapazität", "Capacité restante"},
{"Ah", "Ah"},
{"Nennkapazität", "Capacité nominale"},
{"PV-Leistung", "Puissance PV"},
{"PV-Spannung", "Tension PV"},
{"PV-Strom", "Courant PV"},
{"Batteriespannung", "Tension batterie"},
{"Regler", "Régulateur"},
{"Reglertemperatur", "Température du régulateur"},
{"Geladen (seit Zurücksetzen)", "Chargé (depuis la remise à zéro)"},
{"Energie (seit Zurücksetzen)", "Énergie (depuis la remise à zéro)"},
{"Lademodus", "Mode de charge"},
{"Batterie 2", "Batterie 2"},
{"Auslastung", "Charge"},
{"%s, vor %lu s", "%s, il y a %lu s"},
{"Kabel", "Câble"},
{"Empfang", "Réception"},
{"Votronic: nicht gestartet", "Votronic : non démarré"},
{"Votronic: Bluetooth %s (S-BC %s) – %s", "Votronic : Bluetooth %s (S-BC %s) – %s"},
{"Votronic: Kabel %s (UART%d RX %d) – %s, %lu Rahmen, %lu verworfen, letzter Typ %02X", "Votronic : câble %s (UART%d RX %d) – %s, %lu trames, %lu rejetées, dernier type %02X"},
{"  %-22s %-28s %s", "  %-22s %-28s %s"},
{"S-BC %s: Kopplung fehlgeschlagen, Fehler %d", "S-BC %s : échec de l'appairage, erreur %d"},
{"S-BC %s: kein Batteriecomputer angeschlossen?", "S-BC %s : pas de calculateur de batterie raccordé ?"},
{"S-BC %s: kein Solarregler angeschlossen?", "S-BC %s : pas de régulateur solaire raccordé ?"},
{"S-BC %s: Dienst fehlt", "S-BC %s : service manquant"},
{"S-BC nicht erreichbar – in Reichweite? App getrennt?", "S-BC injoignable – à portée ? Appli déconnectée ?"},
{"S-BC antwortet nicht wie erwartet", "Le S-BC ne répond pas comme prévu"},
{"S-BC %s: Verbindung fehlgeschlagen", "S-BC %s : échec de la connexion"},
{"S-BC %s verbunden", "S-BC %s connecté"},
{"WLED ", "WLED "},
{"CampAmp  ***  ", "CampAmp  ***  "},
{"Lang drücken auf die Kachel Musik öffnet dieses Fenster", "Un appui long sur la tuile Musique ouvre cette fenêtre"},
{"Ton ist ausgeschaltet – im Editor unter Einstellungen → Ton & Musik einschalten.", "Le son est désactivé – activez-le dans l'éditeur sous Réglages → Ton & Musik."},
{"C A M P A M P", "C A M P A M P"},
{"kHz", "kHz"},
{"Lautstärke", "Volume"},
{"Zufall", "Aléatoire"},
{"Wiederholen", "Répéter"},
{"Liste", "Liste"},
{"CampAmp", "CampAmp"},
{"Simple Open Camper", "Simple Open Camper"},
{"Zeitpunkt unbekannt", "Heure inconnue"},
{"gerade eben", "à l'instant"},
{"vor %ld Min.", "il y a %ld min"},
{"vor %ld Std.", "il y a %ld h"},
{"vor %ld %s", "il y a %ld %s"},
{"Tag", "jour"},
{"Tagen", "jours"},
{"Truma LevelControl", "Truma LevelControl"},
{"Mopeka ", "Mopeka "},
{"Messung beim Satelliten angefordert.", "Mesure demandée au satellite."},
{"Messen geht nur, wenn der Satellit per MQTT verbunden ist.", "La mesure ne fonctionne que si le satellite est connecté via MQTT."},
{"Messung angefordert. Der Sensor meldet sich nur alle paar Minuten – das kann etwas dauern.", "Mesure demandée. Le capteur ne se manifeste que toutes les quelques minutes – cela peut prendre un moment."},
{"Der Name gilt nur für dieses Panel. Leer lassen für den Namen vom Satelliten.", "Le nom ne s'applique qu'à ce panneau. Laisser vide pour le nom du satellite."},
{"Tank umbenennen", "Renommer le réservoir"},
{"Gasflasche umbenennen", "Renommer la bouteille"},
{"Zum Beispiel „Frischwasser“.", "Par exemple « Eau propre »."},
{"Zum Beispiel „Flasche links“ oder „Reserve“.", "Par exemple « Bouteille gauche » ou « Réserve »."},
{"Sensor entfernen?", "Retirer le capteur ?"},
{"Das Panel wertet diesen Sensor dann nicht mehr aus. Die Kachel bleibt leer, bis du sie im Editor entfernst.", "Le panneau ne lira plus ce capteur. La tuile reste vide jusqu'à ce que vous la retiriez dans l'éditeur."},
{"Füllhöhe bei leer (mm)", "Hauteur à vide (mm)"},
{"Sensor misst von oben: Abstand zur Oberfläche, wenn der Tank leer ist – also etwa die Tankhöhe.", "Le capteur mesure par le haut : distance à la surface quand le réservoir est vide – environ sa hauteur."},
{"Messwert, wenn die Flasche leer ist. Bei Gasflaschen meist 38 mm.", "Valeur quand la bouteille est vide. Généralement 38 mm pour les bouteilles de gaz."},
{"Füllhöhe bei voll (mm)", "Hauteur à plein (mm)"},
{"Abstand zur Oberfläche, wenn der Tank voll ist.", "Distance à la surface quand le réservoir est plein."},
{"Messwert bei voller Flasche (bei Gas: 80 % Füllung).", "Valeur avec une bouteille pleine (gaz : remplie à 80 %)."},
{"Gasmenge bei voll (kg)", "Quantité de gaz à plein (kg)"},
{"Inhalt bei voll (Liter)", "Contenance à plein (litres)"},
{"0 = keine Menge anzeigen, nur Prozent.", "0 = ne pas afficher de quantité, seulement le pourcentage."},
{"Gespeichert.", "Enregistré."},
{"Flasche", "Bouteille"},
{"Eigene Werte …", "Valeurs personnalisées …"},
{"Dieser Sensor ist nicht mehr eingerichtet.", "Ce capteur n'est plus configuré."},
{"Gasmenge", "Quantité de gaz"},
{"Akku des Sensors", "Batterie du capteur"},
{"Temperatur am Sensor", "Température au capteur"},
{"Messqualität", "Qualité de mesure"},
{"Letzter Empfang", "Dernière réception"},
{"Letzte Messung", "Dernière mesure"},
{"Füllhöhe", "Hauteur de remplissage"},
{"Jetzt messen", "Mesurer maintenant"},
{"Heiß", "Chaud"},
{"Heizung aus", "Chauffage arrêté"},
{"  ·  Boiler ", "  ·  Chauffe-eau"},
{"Noch kein Status vom Bedienteil – bitte kurz warten.", "Pas encore d'état du panneau de commande – patientez un instant."},
{"Modus", "Mode"},
{"Boiler", "Chauffe-eau"},
{"Eco 40°", "Eco 40°"},
{"Heiß 60°", "Chaud 60°"},
{"Gas", "Gaz"},
{"Elektro", "Électrique"},
{"1 kW", "1 kW"},
{"2 kW", "2 kW"},
{"3 kW", "3 kW"},
{"Energie", "Énergie"},
{"Mix 900 W", "Mixte 900 W"},
{"Mix 1800 W", "Mixte 1800 W"},
{"Elektro 900 W", "Électrique 900 W"},
{"Elektro 1800 W", "Électrique 1800 W"},
{"Elektro aus", "Électrique arrêté"},
{"Innen ", "Intérieur"},
{"   ·   Außen ", "   ·   Extérieur"},
{"   ·   Wasser ", "   ·   Eau"},
{"   ·   Glykol ", "   ·   Glycol"},
{"   ·   %.1f V", "   ·   %.1f V"},
{"Diese Heizung ist in der Firmware nicht eingeschaltet.", "Ce chauffage n'est pas activé dans le firmware."},
{"Sensor nicht eingerichtet", "Capteur non configuré"},
{"misst …", "mesure …"},
{"nicht eingerichtet", "non configuré"},
{"in der Firmware ausgeschaltet", "désactivé dans le firmware"},
{"Sonden %d/%d", "Sondes %d/%d"},
{"Sonden unplausibel", "Sondes incohérentes"},
{"Der Satellit meldet diesen Anschluss gerade nicht.", "Le satellite ne signale pas cette connexion pour le moment."},
{"Noch keine Geräte – zuerst Victron, Cerbo GX, Gas oder Akkus einrichten.", "Pas encore d'appareils – configurez d'abord Victron, Cerbo GX, gaz ou batteries."},
{"Verbinde das Panel mit deinem WLAN (dort, wo auch der Cerbo GX ist). Victron-Geräte, Gasflaschen und Akkus per Bluetooth laufen auch ohne WLAN.", "Connectez le panneau à votre Wi-Fi (là où se trouve aussi le Cerbo GX). Les appareils Victron, les bouteilles de gaz et les batteries en Bluetooth fonctionnent aussi sans Wi-Fi."},
{"Verbinde das Panel mit deinem Heimnetz – oder lass es im Router-Modus ein eigenes WLAN für deinen Zigbee-Hub öffnen.", "Connectez le panneau à votre Wi-Fi domestique – ou laissez-le ouvrir son propre Wi-Fi pour votre hub Zigbee en mode routeur."},
{"MQTT ist eingeschaltet, aber es ist noch kein Broker eingerichtet. Unter Einstellungen → MQTT die Adresse eintragen, den eingebauten Broker einschalten oder MQTT ausschalten, wenn du es nicht brauchst.", "MQTT est activé, mais aucun broker n'est encore configuré. Dans Paramètres → MQTT, saisissez l'adresse, activez le broker intégré ou désactivez MQTT si vous n'en avez pas besoin."},
{"Richte Victron-Geräte, den Cerbo GX, Gasflaschen oder Akkus ein – sobald sie Werte liefern, erscheinen ihre Kacheln von selbst. Anordnen geht im Browser-Editor.", "Configurez des appareils Victron, le Cerbo GX, des bouteilles de gaz ou des batteries – dès qu'ils fournissent des valeurs, leurs tuiles apparaissent d'elles-mêmes. La disposition se fait dans l'éditeur du navigateur."},
{"Akkus", "Batteries"},
{"Füllstand", "Niveau"},
{"Sensor-Batterie", "Pile du capteur"},
{"%d von 3", "%d sur 3"},
{"Verbindung", "Connexion"},
{"WLAN: ", "Wi-Fi : "},
{"Passwort: ", "Mot de passe : "},
{"Einrichten im Browser:", "Configurer dans le navigateur :"},
{"Tailscale: ", "Tailscale : "},
{"MQTT verbunden", "MQTT connecté"},
{"MQTT nicht verbunden", "MQTT non connecté"},
{"MQTT aus", "MQTT désactivé"},
{"  ·  raus ", "  ·  sortie "},
{"Ladestrom (max.)", "Courant de charge (max.)"},
{"Netzstrom-Begrenzung", "Limite du courant secteur"},
{"Einschalten", "Allumer"},
{"Ausschalten", "Éteindre"},
{"E%d", "E%d"},
{"Fehler – nur Ausschalten", "Erreur – arrêt seulement"},
{"Soll rechts (antippen: links)", "Consigne droite (toucher : gauche)"},
{"Soll links (antippen: rechts)", "Consigne gauche (toucher : droite)"},
{"innen ", "intérieur "},
{"jetzt ", "maintenant "},
{"Die Heizung meldet einen Fehler – nur Ausschalten ist möglich.", "Le chauffage signale une erreur – seul l'arrêt est possible."},
{"Das ging nicht.", "Cela n'a pas marché."},
{"Geste %s, Datenseiten %d, Seite %d", "Geste %s, pages de données %d, page %d"},
{"Nur Anzeige.", "Affichage seulement."},
{"Das Panel hängt im WLAN – z. B. dort, wo auch der Cerbo GX ist.", "Le panneau est sur le Wi-Fi – p. ex. là où se trouve aussi le Cerbo GX."},
{"Das Panel öffnet ein eigenes WLAN – Editor per Handy, kein Heimnetz nötig.", "Le panneau ouvre son propre Wi-Fi – éditeur depuis le téléphone, sans réseau domestique."},
{"Eigenes WLAN plus Heimnetz mit Internet-Weiterleitung.", "Wi-Fi propre plus Wi-Fi de camping avec accès Internet."},
{"Kein WLAN: mehr Speicher, Bluetooth läuft ungestört. Kein Cerbo, kein Editor.", "Sans Wi-Fi : plus de mémoire, le Bluetooth fonctionne sans perturbation. Pas de Cerbo, pas d'éditeur."},
{"Unter diesem Namen findest du das Panel im WLAN. Änderung gilt nach einem Neustart.", "Le panneau apparaît sous ce nom sur le Wi-Fi. Le changement s'applique après un redémarrage."},
{"8 bis 63 Zeichen. Änderung gilt nach einem Neustart.", "De 8 à 63 caractères. Le changement s'applique après un redémarrage."},
{"Funkkanal des Panel-WLANs (1–13).", "Canal radio du Wi-Fi du panneau (1–13)."},
{"Mit dem Handy dieses WLAN wählen – der Editor ist dann unter http://192.168.4.1/ erreichbar.", "Choisissez ce Wi-Fi avec le téléphone – l'éditeur est alors accessible sur http://192.168.4.1/."},
{"Wie in Zigbee2MQTT unter mqtt.base_topic – meistens zigbee2mqtt.", "Comme dans Zigbee2MQTT sous mqtt.base_topic – généralement zigbee2mqtt."},
{"Eingebauter Broker an (Port 1883).", "Broker intégré activé (port 1883)."},
{"Eingebauter Broker aus.", "Broker intégré désactivé."},
{"Geräte aus MQTT-Discovery werden gesucht.", "Recherche d'appareils via MQTT Discovery."},
{"MQTT-Discovery ist aus.", "MQTT Discovery est désactivé."},
{"ESPHome, Tasmota & Co.", "ESPHome, Tasmota & co."},
{"Geräte aus MQTT-Discovery anzeigen", "Afficher les appareils de MQTT Discovery"},
{"Geräte, die sich am Broker per Home-Assistant-Discovery melden (ESPHome mit „mqtt:“, Tasmota …), erscheinen wie Satelliten in der Geräteliste – eigene Gruppe je Gerät.", "Les appareils qui s'annoncent sur le broker via Home Assistant Discovery (ESPHome avec « mqtt: », Tasmota …) apparaissent comme des satellites dans la liste des appareils – un groupe par appareil."},
{" Gefunden: %u Werte von %u Geräten.", " Trouvé : %u valeurs de %u appareils."},
{"Shelly (MQTT)", "Shelly (MQTT)"},
{"Shelly-Schalter und -Dimmer über einen MQTT-Broker. In der Shelly-App bzw. Weboberfläche MQTT einschalten und denselben Broker eintragen – die Shellys erscheinen dann als Geräte.", "Interrupteurs et variateurs Shelly via un broker MQTT. Activez MQTT dans l'appli ou l'interface web Shelly et saisissez le même broker – les Shelly apparaissent alors comme appareils."},
{"Derselbe Broker, den auch Zigbee2MQTT benutzt – beim SMHUB Nano der eingebaute Mosquitto. Dort unter MQTT „Allow External“ einschalten, damit das Panel sich verbinden darf.", "Le même broker que Zigbee2MQTT – sur le SMHUB Nano, le Mosquitto intégré. Activez-y « Allow External » sous MQTT pour que le panneau puisse se connecter."},
{"Eingebauter Broker (dieses Panel)", "Broker intégré (ce panneau)"},
{"Shellys mit diesem Panel verbinden: Server %s, Port 1883%s.", "Connectez les Shelly à ce panneau : serveur %s, port 1883%s."},
{", Benutzer und Passwort wie im Editor", ", utilisateur et mot de passe comme dans l'éditeur"},
{"Geräte mit diesem Panel verbinden: Server %s, Port 1883%s.", "Connectez les appareils à ce panneau : serveur %s, port 1883%s."},
{"MQTT ist aus: keine Shellys. Victron, Cerbo GX, Gas und Akkus laufen weiter.", "MQTT est désactivé : pas de Shelly. Victron, Cerbo GX, gaz et batteries continuent de fonctionner."},
{"MQTT ist aus: keine Zigbee-Geräte, kein Cerbo über den Broker. Bluetooth-Geräte und Satelliten per UDP/Bluetooth laufen weiter. Spart Speicher und Funkzeit.", "MQTT est désactivé : pas d'appareils Zigbee, pas de Cerbo via le broker. Les appareils Bluetooth et les satellites en UDP/Bluetooth continuent de fonctionner. Économise mémoire et temps radio."},
{"Name in Zigbee2MQTT: ", "Nom dans Zigbee2MQTT :"},
{"Shelly ", "Shelly "},
{"). Der Name gilt nur für dieses Panel.", "). Le nom ne vaut que pour ce panneau."},
{"Shelly per Bluetooth ", "Shelly en Bluetooth "},
{"WLED „", "WLED «"},
{"Noch keine Geräte mit Werten.", "Pas encore d'appareils avec des valeurs."},
{"Noch keine Geräte von Zigbee2MQTT empfangen.", "Aucun appareil reçu de Zigbee2MQTT pour l'instant."},
{"Fehlende Geräte wurden ergänzt.", "Les appareils manquants ont été ajoutés."},
{"Alles neu anordnen?", "Tout redisposer ?"},
{"Alle Kacheln werden neu verteilt. Eigene Positionen und Größen gehen dabei verloren, Namen bleiben erhalten.", "Toutes les tuiles sont redistribuées. Les positions et tailles personnalisées sont perdues, les noms sont conservés."},
{"Neu anordnen", "Redisposer"},
{"Kacheln wurden neu verteilt.", "Tuiles redistribuées."},
{"Tippe auf ein Gerät, um seinen Namen zu ändern. Anordnen, Icons und Größen gehen bequemer im Browser-Editor.", "Touchez un appareil pour changer son nom. Disposition, icônes et tailles sont plus pratiques dans l'éditeur du navigateur."},
{"Fehlende ergänzen", "Ajouter les manquants"},
{"Alles neu anordnen", "Tout redisposer"},
{"Noch keine Shellys gefunden.", "Aucun Shelly trouvé pour l'instant."},
{"Shellys: unter „Shelly (MQTT)“ einschalten.", "Shelly : activer sous « Shelly (MQTT) »."},
{"Dieser Sensor ist schon eingerichtet.", "Ce capteur est déjà configuré."},
{"Name der Gasflasche", "Nom de la bouteille"},
{"Bluetooth-Adresse ", "Adresse Bluetooth"},
{". Zum Beispiel „Flasche links“ oder „Reserve“.", ". Par exemple « Bouteille gauche » ou « Réserve »."},
{"Eingerichtet. Die erste Messung folgt, sobald sich der Sensor meldet.", "Configuré. La première mesure suit dès que le capteur se manifeste."},
{"Es sind schon vier Gasflaschen eingerichtet.", "Quatre bouteilles sont déjà configurées."},
{"Suche läuft. Der Sensor sendet nur alle paar Minuten – bitte etwas Geduld.", "Recherche en cours. Le capteur n'émet que toutes les quelques minutes – merci de patienter."},
{"Messung angefordert.", "Mesure demandée."},
{"Name des Tanks", "Nom du réservoir"},
{". Den Flaschentyp wählst du danach in der Detailansicht.", ". Vous choisissez ensuite le type de bouteille dans la vue détaillée."},
{"Tank ", "Réservoir"},
{"Eingerichtet. Antippen, um den Flaschentyp zu wählen (vorgegeben: 11 kg).", "Configuré. Touchez pour choisir le type de bouteille (par défaut : 11 kg)."},
{"Es sind schon vier Mopeka-Sensoren eingerichtet.", "Quatre capteurs Mopeka sont déjà configurés."},
{"Suche läuft. Am Sensor kurz die Sync-Taste drücken, dann ist er leicht zu erkennen.", "Recherche en cours. Appuyez brièvement sur le bouton de synchronisation du capteur pour le reconnaître facilement."},
{"Pro Check, Pro Plus, Pro Universal, H2O, TD40 und die älteren Standard-Sensoren. Sie senden ihre Werte laufend – das Panel hört nur mit, die Mopeka-App bleibt nutzbar.", "Pro Check, Pro Plus, Pro Universal, H2O, TD40 et les anciens capteurs Standard. Ils envoient leurs valeurs en continu – le panneau ne fait qu'écouter, l'application Mopeka reste utilisable."},
{"Noch kein Mopeka-Sensor eingerichtet.", "Aucun capteur Mopeka configuré pour l'instant."},
{"Suche läuft …", "Recherche …"},
{"Mopeka suchen", "Rechercher Mopeka"},
{"Gefundene Mopeka-Sensoren (Suche läuft …)", "Capteurs Mopeka trouvés (recherche …)"},
{"Gefundene Mopeka-Sensoren", "Capteurs Mopeka trouvés"},
{"Noch nichts gefunden. Sync-Taste am Sensor drücken.", "Rien trouvé pour l'instant. Appuyez sur le bouton de synchronisation du capteur."},
{"Taste gedrückt, ", "bouton appuyé,"},
{"eingerichtet, ", "configuré,"},
{"Jetzt am Bedienteil im Fahrzeug „CONNECTION“ drücken – du hast 3 Minuten.", "Appuyez maintenant sur « CONNECTION » sur l'unité de commande du véhicule – vous avez 3 minutes."},
{"Kopplung lösen?", "Supprimer l'appairage ?"},
{"Das Panel trennt sich von der Hymer-SCU. Zum erneuten Verbinden musst du neu koppeln.", "Le panneau se déconnecte de la SCU Hymer. Pour se reconnecter, il faut appairer à nouveau."},
{"Lösen", "Supprimer"},
{"Jetzt am iNet X „Gerät hinzufügen“ öffnen – du hast 3 Minuten.", "Ouvrez maintenant « Ajouter un appareil » sur l'iNet X – vous avez 3 minutes."},
{"Das Panel trennt sich vom iNet X. Zum erneuten Verbinden musst du neu koppeln.", "Le panneau se déconnecte de l'iNet X. Pour se reconnecter, il faut appairer à nouveau."},
{"Die Uhrzeit geht beim nächsten Abruf ans CP Plus.", "L'heure est transmise au CP Plus à sa prochaine demande."},
{"Das Panel kennt die Uhrzeit noch nicht.", "Le panneau ne connaît pas encore l'heure."},
{"Truma CP Plus (LIN-Bus)", "Truma CP Plus (bus LIN)"},
{" (LIN-Bus)", " (bus LIN)"},
{"Truma iNet X (Bluetooth)", "Truma iNet X (Bluetooth)"},
{"Uhr ans CP Plus", "Heure vers le CP Plus"},
{"Kopplung läuft …", "Appairage …"},
{"iNet X neu koppeln", "Appairer à nouveau l'iNet X"},
{"iNet X koppeln", "Appairer l'iNet X"},
{"Kopplung lösen", "Supprimer l'appairage"},
{"CP Plus: Nach dem Anschließen am CP Plus einmal „PR SET“ > Init ausführen, damit es das Panel als iNet Box anmeldet. ", "CP Plus : après le branchement, lancez une fois « PR SET » > Init sur le CP Plus pour qu'il enregistre le panneau comme iNet Box."},
{"Alde: LIN-Leitung an die gelbe RJ12-Buchse (Pin 4, Masse Pin 2). Modell, Pins und Baudrate stehen in platformio.ini unter [alde]. ", "Alde : fil LIN sur la prise RJ12 jaune (broche 4, masse broche 2). Modèle, broches et débit se règlent dans platformio.ini sous [alde]."},
{"iNet X: Erst hier „Koppeln“ tippen, dann am Bedienteil „Gerät hinzufügen“ öffnen. Das iNet X merkt sich höchstens vier Geräte.", "iNet X : touchez d'abord « Appairer » ici, puis ouvrez « Ajouter un appareil » sur le panneau de commande. L'iNet X retient au maximum quatre appareils."},
{"%s · %u Gerät(e) · %s", "%s · %u appareil(s) · %s"},
{"online", "en ligne"},
{"Weboberfläche: http://", "Interface web : http://"},
{"Per Bluetooth verbunden (ohne IP). Seine Weboberfläche: WLAN „SOC-Satellite-…“, dann 4.3.2.1.", "Connecté en Bluetooth (sans IP). Son interface web : Wi-Fi « SOC-Satellite-… », puis 4.3.2.1."},
{"Keine IP gemeldet – Weboberfläche über sein eigenes WLAN „SOC-Satellite-…“.", "Aucune IP signalée – interface web via son propre Wi-Fi « SOC-Satellite-… »."},
{"Entfernen nimmt ihn aus der Liste, seine Kacheln bleiben leer. Sendet er weiter, taucht er wieder auf – dann am Satelliten die Sendewege abschalten oder ein anderes Bluetooth-Passwort setzen.", "Retirer le supprime de la liste, ses tuiles restent vides. S'il continue d'émettre, il réapparaît – désactivez alors les voies d'envoi sur le satellite ou définissez un autre mot de passe Bluetooth."},
{"%s · %u Kachel(n)%s%s", "%s · %u tuile(s)%s%s"},
{"Noch keine IP gemeldet.", "Aucune IP signalée pour l'instant."},
{"Welche Kacheln es zeigt: im Editor dieses Panels (Reiter Zusatzdisplays) oder in seiner eigenen Weboberfläche. Entfernen nimmt es aus der Liste – solange es läuft, meldet es sich wieder an.", "Quelles tuiles il affiche : dans l'éditeur de ce panneau (onglet Écrans supplémentaires) ou dans sa propre interface web. Retirer le supprime de la liste – tant qu'il fonctionne, il se réinscrit."},
{"Bluetooth-Passwort der Satelliten", "Mot de passe Bluetooth des satellites"},
{"Gilt für alle Satelliten. Am Satelliten dasselbe Passwort in seiner Weboberfläche eintragen – nur dann nimmt das Panel ihn per Bluetooth auf.", "Valable pour tous les satellites. Saisissez le même mot de passe dans l'interface web du satellite – le panneau ne l'accepte qu'à cette condition via Bluetooth."},
{"Passwort gespeichert.", "Mot de passe enregistré."},
{"Satelliten brauchen WLAN – am Panel ist „WLAN aus“ eingestellt.", "Les satellites ont besoin du Wi-Fi – le panneau est réglé sur « Wi-Fi désactivé »."},
{"Suche läuft – noch %u:%02u. Am Satelliten die BOOT-Taste 3 s halten (oder 3× schnell aus/ein).", "Recherche en cours – encore %u:%02u. Sur le satellite, maintenez la touche BOOT 3 s (ou éteignez/allumez 3× rapidement)."},
{"Satelliten", "Satellites"},
{"Eigene ESP32 mit Sensoren und Relais im Fahrzeug. Sie senden per UDP im WLAN direkt ans Panel (oder über einen MQTT-Broker) – ihre Geräte erscheinen hier und im Editor wie eigene.", "Vos propres ESP32 avec capteurs et relais dans le véhicule. Ils envoient en UDP sur le Wi-Fi directement au panneau (ou via un broker MQTT) – leurs appareils apparaissent ici et dans l'éditeur comme les vôtres."},
{"Satelliten-Passwort", "Mot de passe des satellites"},
{"Noch kein Satellit gehört.", "Aucun satellite détecté pour l'instant."},
{"Zusatzdisplays", "Écrans supplémentaires"},
{"Neuen Satelliten hinzufügen", "Ajouter un nouveau satellite"},
{"%d dBm · antippen zum Einrichten", "%d dBm · toucher pour configurer"},
{"Suche", "Rechercher"},
{"Am Panel ist „WLAN aus“ eingestellt – Satelliten brauchen WLAN.", "Le panneau est réglé sur « Wi-Fi désactivé » – les satellites ont besoin du Wi-Fi."},
{"Der Sensor erlaubt nur eine Verbindung gleichzeitig: Ist gerade die Truma-App oder der Victron GX verbunden, misst das Panel beim nächsten Durchgang.", "Le capteur n'accepte qu'une connexion à la fois : si l'appli Truma ou le Victron GX est connecté, le panneau mesure au passage suivant."},
{"Der Sensor erlaubt nur eine Verbindung gleichzeitig: Ist gerade die Truma-App, Home Assistant oder der Victron GX verbunden, misst das Panel beim nächsten Durchgang.", "Le capteur n'autorise qu'une connexion à la fois : si l'application Truma, Home Assistant ou le Victron GX est connecté, le panneau mesure au prochain passage."},
{"Noch keine Gasflasche eingerichtet.", "Aucune bouteille de gaz configurée pour l'instant."},
{"Truma suchen", "Rechercher Truma"},
{"Alle jetzt messen", "Tout mesurer maintenant"},
{"Gefundene Sensoren (Suche läuft …)", "Capteurs trouvés (recherche …)"},
{"Gefundene Sensoren", "Capteurs trouvés"},
{"Noch nichts gefunden. Der Sensor muss in Reichweite sein.", "Rien trouvé pour l'instant. Le capteur doit être à portée."},
{"LevelControl ", "LevelControl "},
{"Messen", "Mesure"},
{"Abfrage alle", "Interroger toutes les"},
{"15 Minuten", "15 minutes"},
{"60 Minuten", "60 minutes"},
{"Häufigeres Messen kostet die Batterie des Sensors mehr.", "Mesurer plus souvent use davantage la pile du capteur."},
{"Hymer Connect", "Hymer Connect"},
{"Licht, Batterie, Tanks und Schalter direkt von der SCU im Fahrzeug (Hymer, Bürstner, Dethleffs, Eriba, LMC …) – per Bluetooth, ohne Cloud.", "Lumière, batterie, réservoirs et interrupteurs directement depuis la SCU du véhicule (Hymer, Bürstner, Dethleffs, Eriba, LMC …) – en Bluetooth, sans cloud."},
{"SCU im Fahrzeug suchen und verbinden", "Rechercher et connecter la SCU du véhicule"},
{"SCU (Bluetooth)", "SCU (Bluetooth)"},
{"Neu koppeln", "Appairer à nouveau"},
{"Hymer koppeln", "Appairer Hymer"},
{"Erst hier „Hymer koppeln“ tippen, dann am Bedienteil im Fahrzeug „CONNECTION“ drücken (3 Minuten Zeit). Die Werte stehen danach im Editor wie die eines Satelliten namens „Hymer“ und lassen sich aufs Panel ziehen.", "Touchez d'abord « Appairer Hymer » ici, puis appuyez sur « CONNECTION » sur l'unité de commande du véhicule (3 minutes). Les valeurs apparaissent ensuite dans l'éditeur comme celles d'un satellite nommé « Hymer » et peuvent être glissées sur le panneau."},
{"Gefundene Geräte", "Appareils trouvés"},
{"Suche läuft … Die SCU muss in Reichweite und eingeschaltet sein.", "Recherche en cours … La SCU doit être à portée et allumée."},
{" · Hymer", " · Hymer"},
{"Gerät antippen, dann am Bedienteil „CONNECTION“ drücken.", "Touchez l'appareil, puis appuyez sur « CONNECTION » sur l'unité de commande."},
{"Schalter und Lichter: Zeile antippen zum Umschalten.", "Interrupteurs et lumières : touchez la ligne pour commuter."},
{"Box gewählt – verbinde …", "Boîtier choisi – connexion …"},
{"Andere Box wählen", "Choisir un autre boîtier"},
{"Die gemerkte HobbyConnect-Box vergessen und neu suchen?", "Oublier le boîtier HobbyConnect enregistré et rechercher à nouveau ?"},
{"Vergessen", "Oublier"},
{"RX-Pin (GPIO)", "Broche RX (GPIO)"},
{"TX-Pin (GPIO)", "Broche TX (GPIO)"},
{"GPIO, an dem die Sendeleitung des RS232-Wandlers (TXD) hängt; leer = keiner", "GPIO relié à la ligne d'émission du convertisseur RS232 (TXD) ; vide = aucun"},
{"GPIO zur Empfangsleitung des RS232-Wandlers (RXD); leer = keiner", "GPIO de la ligne de réception du convertisseur RS232 (RXD) ; vide = aucun"},
{"Gerade nicht schaltbar (nicht verbunden; Hauptschalter nur über das Kabel).", "Non commutable actuellement (non connecté ; interrupteur principal seulement par câble)."},
{"Noch keine Werte – erst verbinden.", "Pas encore de valeurs – connectez d'abord."},
{"Kacheln angelegt (vorhandene bleiben).", "Tuiles créées (celles existantes restent)."},
{"Wohnwagen und Reisemobile von Hobby: Licht, Bordbatterie, Wasser, Heizung, Kühlschrank und Klima – per Bluetooth über die HobbyConnect-Box oder per Kabel direkt am Steuergerät (LSG, CI-BUS).", "Caravanes et camping-cars Hobby : lumière, batterie cellule, eau, chauffage, réfrigérateur et climatisation – en Bluetooth via le boîtier HobbyConnect ou par câble directement sur la centrale (LSG, CI-BUS)."},
{"HobbyConnect-Box", "Boîtier HobbyConnect"},
{"Box im Fahrzeug per Bluetooth verbinden", "Connecter le boîtier du véhicule en Bluetooth"},
{"Box (Bluetooth)", "Boîtier (Bluetooth)"},
{"Adresse", "Adresse"},
{"Suche läuft … Die Box muss eingeschaltet und in Reichweite sein; die Hobby-App auf dem Handy vorher trennen.", "Recherche en cours … Le boîtier doit être allumé et à portée ; déconnectez d'abord l'appli Hobby du téléphone."},
{"HobbyConnect", "HobbyConnect"},
{"CI-BUS am LSG (Kabel)", "CI-BUS sur la centrale (câble)"},
{"Ersetzt die Box: RS232-Wandler an einer seriellen Schnittstelle", "Remplace le boîtier : convertisseur RS232 sur une interface série"},
{"UART%d", "UART%d"},
{"Schnittstelle", "Interface"},
{"GPIO ", "GPIO "},
{"RX-Pin", "Broche RX"},
{"TX-Pin", "Broche TX"},
{"Das LSG spricht RS232 (±12 V): nur über einen RS232-TTL-Wandler (z. B. MAX3232, 3,3 V) anschließen, 115200 Baud. Waveshare 7\": UART-Stiftleiste (GPIO 15/16). Die Nummern der Werte holt das Panel selbst vom LSG.", "La centrale parle RS232 (±12 V) : à raccorder uniquement via un convertisseur RS232-TTL (p. ex. MAX3232, 3,3 V), 115200 bauds. Waveshare 7\" : barrette UART (GPIO 15/16). Le panneau récupère lui-même les numéros des valeurs auprès de la centrale."},
{"Achtung: UART%d benutzt das Zigbee-Modul – bitte eine andere wählen.", "Attention : UART%d est utilisé par le module Zigbee – choisissez-en un autre."},
{"Kacheln anlegen", "Créer les tuiles"},
{"Schalter und Lichter: Zeile antippen. Im Editor stehen die Werte in der Geräteliste unter „Hobby“, die Bordbatterie als Batteriewächter.", "Interrupteurs et lumières : touchez la ligne. Dans l'éditeur, les valeurs se trouvent dans la liste des appareils sous « Hobby », la batterie cellule comme moniteur de batterie."},
{"S-BC gewählt – verbinde und kopple …", "S-BC choisi – connexion et appairage …"},
{"Anderen S-BC wählen", "Choisir un autre S-BC"},
{"Den gemerkten Bluetooth Connector vergessen und neu suchen?", "Oublier le Bluetooth Connector enregistré et rechercher à nouveau ?"},
{"Adresse des S-BC", "Adresse du S-BC"},
{"Bluetooth-Adresse, z. B. aa:bb:cc:dd:ee:ff – wenn die Suche den S-BC nicht findet", "Adresse Bluetooth, p. ex. aa:bb:cc:dd:ee:ff – si la recherche ne trouve pas le S-BC"},
{"Adresse im Format aa:bb:cc:dd:ee:ff eingeben.", "Saisir l'adresse au format aa:bb:cc:dd:ee:ff."},
{"Kopplungs-PIN", "Code PIN d'appairage"},
{"PIN des S-BC (ab Werk 173928); leer = Standard", "Code PIN du S-BC (par défaut 173928) ; vide = standard"},
{"GPIO, an dem die Sendeleitung (TXD, RJ11 Pin 1) des Votronic-Geräts hängt; leer = keiner", "GPIO relié à la ligne d'émission (TXD, RJ11 broche 1) de l'appareil Votronic ; vide = aucun"},
{"Batteriecomputer und Smart Shunt, Solarregler (SR/MPP), Ladegeräte (VBCS, VAC) und Ladebooster (VCC) von Votronic – per Bluetooth über den Bluetooth Connector S-BC oder per Kabel an der Display-Buchse eines Geräts. Nur Anzeige, das Panel stellt an den Geräten nichts ein. Noch nicht an echten Geräten getestet.", "Calculateur de batterie et Smart Shunt, régulateurs solaires (SR/MPP), chargeurs (VBCS, VAC) et chargeurs DC-DC (VCC) Votronic – en Bluetooth via le Bluetooth Connector S-BC ou par câble sur la prise d'affichage d'un appareil. Lecture seule, le panneau ne règle rien sur les appareils. Pas encore testé avec de vrais appareils."},
{"Bluetooth Connector S-BC", "Bluetooth Connector S-BC"},
{"Batteriecomputer und Solarregler per Bluetooth", "Calculateur de batterie et régulateur solaire en Bluetooth"},
{"von Hand eingeben", "saisir à la main"},
{"Suche läuft … Der S-BC muss Strom haben und in Reichweite sein; die Votronic-App auf dem Handy vorher trennen.", "Recherche en cours … Le S-BC doit être alimenté et à portée ; déconnectez d'abord l'appli Votronic du téléphone."},
{"Erstes Koppeln: am S-BC die Taste kurz drücken, dann verbindet sich das Panel – leuchten beide LEDs, hat es geklappt. Die PIN ist ab Werk 173928.", "Premier appairage : appuyez brièvement sur la touche du S-BC, puis le panneau se connecte – si les deux LED s'allument, c'est réussi. Le code PIN par défaut est 173928."},
{"Display-Link (Kabel)", "Display-Link (câble)"},
{"Display-Buchse eines Votronic-Geräts an einer seriellen Schnittstelle", "Prise d'affichage d'un appareil Votronic sur une interface série"},
{"Westernstecker RJ11 (6-polig): Pin 1 TXD an den RX-Pin, Pin 6 GND an GND. Pin 3 frei lassen, Pin 2 (VBAT+) nicht zur Versorgung nutzen. 1000 Baud, nur Empfang. Pegel vorher messen – über 3,3 V einen Spannungsteiler davor.", "Fiche RJ11 (6 broches) : broche 1 TXD vers la broche RX, broche 6 GND vers GND. Laisser la broche 3 libre, ne pas utiliser la broche 2 (VBAT+) pour l'alimentation. 1000 bauds, réception seulement. Mesurer d'abord le niveau – au-dessus de 3,3 V, placer un diviseur de tension."},
{"Achtung: diese Schnittstelle benutzt schon Hobby (CI-BUS).", "Attention : cette interface est déjà utilisée par Hobby (CI-BUS)."},
{"Im Editor stehen die Geräte in der Geräteliste wie Victron-Geräte (Batteriewächter, Solarregler …).", "Dans l'éditeur, les appareils figurent dans la liste comme les appareils Victron (moniteur de batterie, régulateur solaire …)."},
{"Zigbee-Geräte (Lampen, Steckdosen, Sensoren) direkt am Panel – über das Funkmodul ESP32-H2 im Steckplatz auf der Rückseite, ohne Zigbee2MQTT und ohne Broker.", "Appareils Zigbee (lampes, prises, capteurs) directement sur le panneau – via le module radio ESP32-H2 dans l'emplacement à l'arrière, sans Zigbee2MQTT et sans broker."},
{"Füllstand per Bluetooth. Wähle, welche Geräte das Panel auswerten soll – was aus ist, wird nicht gesucht und belastet Funk und WLAN nicht.", "Niveau de remplissage en Bluetooth. Choisissez les appareils que le panneau doit évaluer – ce qui est désactivé n'est pas recherché et ne charge ni la radio ni le Wi-Fi."},
{"Gas und Heizung", "Gaz et chauffage"},
{"Füllstand und Heizung per Bluetooth. Wähle, welche Geräte das Panel auswerten soll – was aus ist, wird nicht gesucht und belastet Funk und WLAN nicht.", "Niveaux et chauffage par Bluetooth. Choisissez les appareils que le panneau doit lire – ceux désactivés ne sont pas recherchés et ne chargent ni la radio ni le Wi-Fi."},
{"Gasflaschen, bis zu vier", "Bouteilles de gaz, jusqu'à quatre"},
{"Gas- und Tanksensoren, bis zu vier", "Capteurs de gaz et de réservoir, jusqu'à quatre"},
{"Heizung, Boiler und Klima über das Bedienteil", "Chauffage, chauffe-eau et climatisation via le panneau de commande"},
{"Kachel anlegen?", "Créer une tuile ?"},
{"Soll „", "Faut-il placer «"},
{"“ als Kachel auf den Hauptbildschirm?", "» comme tuile sur l'écran principal ?"},
{"Kachel anlegen", "Créer la tuile"},
{"Kachel angelegt. Position und Größe änderst du im Editor.", "Tuile créée. Position et taille se modifient dans l'éditeur."},
{"Dieses Gerät ist schon eingerichtet.", "Cet appareil est déjà configuré."},
{"Schlüssel für ", "Clé pour"},
{"32 Zeichen aus VictronConnect: Einstellungen > Produktinfo > Instant Readout > Details anzeigen.", "32 caractères de VictronConnect : Paramètres > Infos produit > Instant Readout > Afficher les détails."},
{"Eingerichtet. Die Werte erscheinen in wenigen Sekunden.", "Configuré. Les valeurs apparaissent en quelques secondes."},
{"Es sind schon sechs Victron-Geräte eingerichtet.", "Six appareils Victron sont déjà configurés."},
{"Suche läuft. Victron-Geräte erscheinen meist nach wenigen Sekunden.", "Recherche en cours. Les appareils Victron apparaissent généralement en quelques secondes."},
{"Super B verlangt beim Koppeln eine PIN – sie steht auf dem Akku bzw. in der Anleitung.", "Super B demande un code PIN lors de l'appairage – il figure sur la batterie ou dans la notice."},
{"Nur nötig, wenn der Akku beim Koppeln eine PIN verlangt (steht auf dem Akku bzw. in der Anleitung). Meist leer lassen. Später änderbar: Akku antippen > PIN.", "Seulement nécessaire si la batterie demande un code PIN lors de l'appairage (sur la batterie ou dans la notice). En général laisser vide. Modifiable plus tard : toucher la batterie > PIN."},
{"Eingerichtet – das Panel verbindet sich gleich.", "Configuré – le panneau se connecte dans un instant."},
{"Eingerichtet – das Panel koppelt gleich mit PIN.", "Configuré – le panneau s'appaire dans un instant avec le code PIN."},
{"Name der Power Station", "Nom de la Power Station"},
{"Name des Sensors", "Nom du capteur"},
{"Name des Akkus", "Nom de la batterie"},
{"Zum Beispiel „Kühlschrank“ oder „Frischwasser“.", "Par exemple « Réfrigérateur » ou « Eau propre »."},
{"Zum Beispiel „Standheizung“. Die App des Herstellers vorher schließen – das Gerät spricht nur mit einem Gerät.", "Par exemple « Chauffage stationnaire ». Fermez d'abord l'appli du fabricant – l'appareil ne parle qu'avec un seul appareil."},
{"Zum Beispiel „Bordbatterie“. Die App des Herstellers vorher schließen – der Akku spricht nur mit einem Gerät.", "Par exemple « Batterie cellule ». Fermez d'abord l'appli du fabricant – la batterie ne parle qu'avec un seul appareil."},
{"Kein Platz mehr – es sind schon so viele Bluetooth-Geräte eingerichtet, wie möglich sind.", "Plus de place – le nombre maximal d'appareils Bluetooth est déjà configuré."},
{"Suche läuft (1 Minute). Die App des Herstellers vorher schließen.", "Recherche en cours (1 minute). Fermez d'abord l'appli du fabricant."},
{"EcoFlow-Benutzer-ID", "ID utilisateur EcoFlow"},
{"Die Benutzer-ID des EcoFlow-Kontos, an das die Power Station gebunden ist. Bequemer: im Editor unter „Power Stations“ mit E-Mail und Passwort anmelden – dann wird sie automatisch eingetragen. Leer = löschen.", "L'ID utilisateur du compte EcoFlow auquel la Power Station est liée. Plus simple : connectez-vous dans l'éditeur sous « Power Stations » avec e-mail et mot de passe – il est alors saisi automatiquement. Vide = supprimer."},
{"Benutzer-ID gelöscht.", "ID utilisateur supprimé."},
{"Benutzer-ID gespeichert.", "ID utilisateur enregistré."},
{"Power Stations", "Power Stations"},
{"Bluetti, Allpowers, Anker SOLIX und EcoFlow per Bluetooth – ungetestet. Die App des Herstellers vorher schließen; Anker: beim ersten Verbinden ggf. die Taste an der Power Station drücken. Antippen zeigt alle Werte; dort lassen sich AC- und DC-Ausgang ein- und ausschalten.", "Bluetti, Allpowers, Anker SOLIX et EcoFlow en Bluetooth – non testé. Fermez d'abord l'appli du fabricant ; Anker : à la première connexion, appuyer éventuellement sur la touche de la Power Station. Toucher affiche toutes les valeurs ; on peut y allumer et éteindre les sorties AC et DC."},
{"Sensoren", "Capteurs"},
{"Bluetooth-Sensoren – ungetestet: Ruuvi, SwitchBot (Meter, Meter Plus, Outdoor), BTHome (Shelly BLU, Xiaomi mit pvvx-Firmware …), Simarine STRx und SuperSense-Tankmodul. Sie senden nur, das Panel hört zu. Verschlüsselte BTHome- und Simarine-Sensoren brauchen den Schlüssel (32 Zeichen) als PIN.", "Capteurs Bluetooth – non testés : Ruuvi, SwitchBot (Meter, Meter Plus, Outdoor), BTHome (Shelly BLU, Xiaomi avec firmware pvvx …), Simarine STRx et module de réservoir SuperSense. Ils émettent seulement, le panneau écoute. Les capteurs BTHome et Simarine chiffrés ont besoin de la clé (32 caractères) comme code PIN."},
{"Dieselheizung und Kühlbox", "Chauffage diesel et glacière"},
{"Akkus (BMS)", "Batteries (BMS)"},
{"Akkus mit eigenem Bluetooth-BMS. Die App des Herstellers vorher schließen – der Akku spricht nur mit einem Gerät. Das Panel liest nur Werte und schaltet am Akku nichts.", "Batteries avec BMS Bluetooth intégré. Fermez d'abord l'appli du fabricant – la batterie ne parle qu'avec un seul appareil. Le panneau ne fait que lire des valeurs et ne commute rien sur la batterie."},
{"China-Dieselheizungen (Vevor, Hcalory, HeaterCC/AirHeater) und Kompressor-Kühlboxen (Alpicool, IceCube/Plug-in Festivals, Bodega, Brass Monkey) – ungetestet. Bedienen im Fenster der Kachel.", "Chauffages diesel chinois (Vevor, Hcalory, HeaterCC/AirHeater) et glacières à compresseur (Alpicool, IceCube/Plug-in Festivals, Bodega, Brass Monkey) – non testés. Commande dans la fenêtre de la tuile."},
{"Akkus auswerten", "Évaluer les batteries"},
{"Bluetooth-Geräte auswerten", "Évaluer les appareils Bluetooth"},
{"Super B, Power Quarry, Daly, JBD, JK, LiTime, Renogy (auch Laderegler, DC-DC-Lader, Wechselrichter, Shunt), Eco-Worthy, ANT, Vatrer – nur lesen", "Super B, Power Quarry, Daly, JBD, JK, LiTime, Renogy (aussi régulateurs de charge, chargeurs DC-DC, onduleurs, shunt), Eco-Worthy, ANT, Vatrer – lecture seule"},
{"Ein Schalter für Akkus, Power Stations, Sensoren, Heizung und Kühlbox", "Un interrupteur pour batteries, Power Stations, capteurs, chauffage et glacière"},
{"Noch keine Power Station eingerichtet.", "Aucune Power Station configurée pour l'instant."},
{"Noch kein Sensor eingerichtet.", "Aucun capteur configuré pour l'instant."},
{"Noch keine Heizung oder Kühlbox eingerichtet.", "Aucun chauffage ni glacière configuré pour l'instant."},
{"Noch kein Akku eingerichtet.", "Aucune batterie configurée pour l'instant."},
{"gespeichert ", "enregistré "},
{"nicht eingetragen", "non saisi"},
{"Power Stations suchen", "Rechercher des Power Stations"},
{"Sensoren suchen", "Rechercher des capteurs"},
{"Heizung/Kühlbox suchen", "Rechercher chauffage/glacière"},
{"Akkus suchen", "Rechercher des batteries"},
{"Gefunden (Suche läuft …)", "Trouvé (recherche en cours …)"},
{"Gefunden", "Trouvé"},
{"Noch nichts gefunden. Power Station eingeschaltet, Bluetooth an, in der Nähe?", "Rien trouvé pour l'instant. Power Station allumée, Bluetooth activé, à proximité ?"},
{"Noch nichts gefunden. Sensor in der Nähe? Manche senden nur alle paar Sekunden.", "Rien trouvé pour l'instant. Capteur à proximité ? Certains n'émettent que toutes les quelques secondes."},
{"Noch nichts gefunden. Gerät eingeschaltet und in der Nähe? App des Herstellers geschlossen?", "Rien trouvé pour l'instant. Appareil allumé et à proximité ? Appli du fabricant fermée ?"},
{"Noch nichts gefunden. Akku eingeschaltet und in der Nähe?", "Rien trouvé pour l'instant. Batterie allumée et à proximité ?"},
{"Suche den Cerbo GX im Netz … (bis etwa 20 Sekunden)", "Recherche du Cerbo GX sur le réseau … (jusqu'à environ 20 secondes)"},
{"Suche läuft schon.", "La recherche est déjà en cours."},
{"Adresse des Cerbo GX", "Adresse du Cerbo GX"},
{"IP-Adresse oder Name, z. B. 192.168.1.50. Leer = Cerbo GX aus. Am GX: Einstellungen > Dienste > MQTT einschalten.", "Adresse IP ou nom, p. ex. 192.168.1.50. Vide = Cerbo GX désactivé. Sur le GX : Réglages > Services > activer MQTT."},
{"Cerbo GX ausgeschaltet.", "Cerbo GX désactivé."},
{"Gespeichert, verbinde …", "Enregistré, connexion …"},
{"Passwort des Cerbo GX", "Mot de passe du Cerbo GX"},
{"Nur nötig, wenn am GX ein Passwort für das lokale Netz gesetzt ist. Leer = kein Passwort.", "Nécessaire seulement si un mot de passe pour le réseau local est défini sur le GX. Vide = aucun mot de passe."},
{"Gespeichert, verbinde neu …", "Enregistré, reconnexion …"},
{"Cerbo GX (MQTT)", "Cerbo GX (MQTT)"},
{"im Netz suchen und eintragen", "rechercher sur le réseau et saisir"},
{"Automatisch suchen", "Rechercher automatiquement"},
{"Solar, Netz, Ladegerät, Batterie und DC-System vom Cerbo GX (Venus OS). Am GX unter Einstellungen > Dienste > MQTT einschalten, dann „Automatisch suchen“ oder die IP-Adresse von Hand eintragen. Die Kacheln setzt du danach im Editor.", "Solaire, réseau, chargeur, batterie et système DC du Cerbo GX (Venus OS). Sur le GX, activez Paramètres > Services > MQTT, puis « Rechercher automatiquement » ou saisissez l'adresse IP à la main. Les tuiles se placent ensuite dans l'éditeur."},
{"SmartSolar, SmartShunt, BMV und Orion per Bluetooth („Instant Readout“). Das Panel hört nur mit – VictronConnect und ein GX bleiben ungestört. Pro Gerät brauchst du den Schlüssel aus VictronConnect: Einstellungen > Produktinfo > Instant Readout > Details anzeigen.", "SmartSolar, SmartShunt, BMV et Orion par Bluetooth (« Instant Readout »). Le panneau ne fait qu'écouter – VictronConnect et un GX ne sont pas perturbés. Pour chaque appareil, il faut la clé de VictronConnect : Paramètres > Infos produit > Instant Readout > Afficher les détails."},
{"Bluetooth (Instant Readout)", "Bluetooth (Instant Readout)"},
{"Victron auswerten", "Lire Victron"},
{"Aus = das Panel sucht und lauscht nicht nach Victron-Geräten", "Arrêt = le panneau ne recherche ni n'écoute les appareils Victron"},
{"Noch kein Victron-Gerät eingerichtet.", "Aucun appareil Victron configuré pour l'instant."},
{"Geräte suchen", "Rechercher des appareils"},
{"Gefundene Geräte (Suche läuft …)", "Appareils trouvés (recherche …)"},
{"Noch nichts gefunden. Ist Bluetooth am Gerät eingeschaltet?", "Rien trouvé pour l'instant. Le Bluetooth est-il activé sur l'appareil ?"},
{"Suche läuft (2 Minuten). Bluetooth muss am Shelly an sein (Shelly-App > Einstellungen > Bluetooth).", "Recherche en cours (2 minutes). Le Bluetooth doit être activé sur le Shelly (appli Shelly > Paramètres > Bluetooth)."},
{"Noch keine Kanäle – die erste Verbindung zum Shelly steht noch aus.", "Pas encore de canaux – la première connexion au Shelly n'a pas encore eu lieu."},
{"Kacheln angelegt.", "Tuiles créées."},
{"Passwort des Shelly", "Mot de passe du Shelly"},
{"Nur nötig, wenn am Shelly ein Passwort gesetzt ist (Shelly-App > Einstellungen > Authentifizierung). Meist leer lassen. Später änderbar: Shelly antippen.", "Seulement nécessaire si un mot de passe est défini sur le Shelly (appli Shelly > Paramètres > Authentification). En général laisser vide. Modifiable plus tard : toucher le Shelly."},
{"Eingerichtet – das Panel verbindet sich gleich. Danach „Kacheln anlegen“.", "Configuré – le panneau se connecte dans un instant. Ensuite « Créer les tuiles »."},
{"Dieser Shelly ist schon eingerichtet.", "Ce Shelly est déjà configuré."},
{"Name des Shelly", "Nom du Shelly"},
{"Zum Beispiel „Außenlicht“ oder „Wasserpumpe“.", "Par exemple « Éclairage extérieur » ou « Pompe à eau »."},
{"Shelly umbenennen", "Renommer le Shelly"},
{"Diesen Shelly entfernen", "Supprimer ce Shelly"},
{"Entfernt.", "Supprimé."},
{"Wie in der Shelly-App unter Authentifizierung. Leer = kein Passwort.", "Comme dans l'appli Shelly sous Authentification. Vide = pas de mot de passe."},
{"Gespeichert – das Panel meldet sich gleich neu an.", "Enregistré – le panneau se reconnecte dans un instant."},
{"noch nicht verbunden", "pas encore connecté"},
{" %.0f W", " %.0f W"},
{"keine Kanäle", "pas de canaux"},
{"Shelly per Bluetooth (Beta)", "Shelly en Bluetooth (Bêta)"},
{"Shelly Gen2, Gen3 und Gen4 (Plus, Pro, Mini …) ohne WLAN schalten – das Panel verbindet sich kurz per Bluetooth (Stand alle 30 s, Schalten sofort, dauert 1–2 s). Gen1 hat kein Bluetooth: dafür Shelly über MQTT.", "Commuter les Shelly Gen2, Gen3 et Gen4 (Plus, Pro, Mini …) sans Wi-Fi – le panneau se connecte brièvement en Bluetooth (état toutes les 30 s, commutation immédiate, 1–2 s). Gen1 n'a pas de Bluetooth : pour eux, Shelly via MQTT."},
{"Shellys per Bluetooth", "Shelly en Bluetooth"},
{"Shellys suchen", "Rechercher des Shelly"},
{"Eingerichtet", "Configuré"},
{"gesetzt – antippen zum Ändern", "définie – toucher pour modifier"},
{"VERLANGT – antippen zum Eintragen", "EXIGÉ – toucher pour saisir"},
{"Gefundene Shellys (Suche läuft)", "Shelly trouvés (recherche en cours)"},
{"Gefundene Shellys", "Shelly trouvés"},
{"Noch keiner gefunden … Shelly in der Nähe und Bluetooth an?", "Aucun trouvé pour l'instant … Shelly à proximité et Bluetooth activé ?"},
{" · schon eingerichtet", " · déjà configuré"},
{"Sichert Layout, Namen, alle Einstellungen, Gasflaschen, Victron-Geräte, Logo und Hintergründe auf die microSD-Karte. Achtung: WLAN- und MQTT-Passwörter stehen dort lesbar.", "Enregistre la disposition, les noms, tous les paramètres, les bouteilles de gaz, les appareils Victron, le logo et les fonds sur la carte microSD. Attention : les mots de passe Wi-Fi et MQTT y sont lisibles."},
{"Automatisch schalten: wenn etwas passiert (Taster, Bewegungsmelder, Gerät, Uhrzeit), und falls eine Bedingung stimmt, dann Aktionen ausführen. Angelegt und bearbeitet werden Regeln im Web-Editor (Einstellungen > Regeln) mit Bausteinen.", "Commuter automatiquement : quand quelque chose se produit (bouton, détecteur de mouvement, appareil, heure) et si une condition est remplie, des actions sont exécutées. Les règles se créent et se modifient avec des blocs dans l'éditeur web (Paramètres > Règles)."},
{"Fahrzeug", "Véhicule"},
{"Shelly (BT)", "Shelly (BT)"},
{"über 10 Tage", "plus de 10 jours"},
{"  ·  heute ", "  ·  aujourd'hui"},
{"Batteriefühler", "Sonde de batterie"},
{"  ·  Eingang ", "  ·  entrée"},
{"  ·  max. ", "  ·  max. "},
{"  ·  AC ein", "  ·  AC activé"},
{"  ·  AC aus", "  ·  AC désactivé"},
{"  ·  Zellen ", "  ·  Cellules "},
{"Fehler – Heizung prüfen", "Erreur – vérifier le chauffage"},
{"Antippen: abspielen", "Toucher : lecture"},
{"  ·  Lautstärke ", "  ·  volume "},
{"  ·  längs ", "  ·  longitudinal "},
{", quer ", ", latéral "},
{"Eingang ", "Entrée "},
{"  ·  Ausgang ", "  ·  Sortie "},
{"kein Empfang", "pas de réception"},
{"Ausgang an", "Sortie activée"},
{"Ausgang aus", "Sortie désactivée"},
{", rein ", ", entrée "},
{", raus ", ", sortie "},
{"Der GX nimmt die Begrenzung gerade nicht an.", "Le GX n'accepte pas la limite pour le moment."},
{"Gerade nicht möglich – bitte gleich noch einmal.", "Impossible pour le moment – réessayez dans un instant."},
{"Der GX nimmt den Schalter gerade nicht an.", "Le GX n'accepte pas la commutation pour le moment."},
{"Wird geschaltet – die Power Station meldet den neuen Zustand gleich.", "Commutation en cours – la Power Station signalera le nouvel état dans un instant."},
{"Dieses Gerät lässt sich nicht schalten.", "Cet appareil ne peut pas être commuté."},
{"Soll rechts", "Consigne droite"},
{"Soll links", "Consigne gauche"},
{"Deichsel", "Timon"},
{"Front", "Avant"},
{"rechts", "droite"},
{"links", "gauche"},
{"Heck", "Arrière"},
{" cm", " cm"},
{"Stützrad", "Roue jockey"},
{"Der Name gilt nur für dieses Panel. Leer lassen für den Standardnamen.", "Le nom ne s'applique qu'à ce panneau. Laisser vide pour le nom par défaut."},
{"Victron-Gerät umbenennen", "Renommer l'appareil Victron"},
{"Zum Beispiel „Solar Dach“ oder „Bordbatterie“.", "Par exemple « Solaire toit » ou « Batterie cellule »."},
{"Schlüssel ändern", "Changer la clé"},
{"Schlüssel gespeichert.", "Clé enregistrée."},
{"PIN zum Schalten", "Code PIN pour commuter"},
{"Die PIN aus VictronConnect (ab Werk 000000, bei neueren Geräten steht sie auf dem Aufkleber). Nur zum Schalten nötig.", "Le code PIN de VictronConnect (par défaut 000000 ; sur les appareils récents, il figure sur l'étiquette). Nécessaire uniquement pour commuter."},
{"PIN gespeichert.", "Code PIN enregistré."},
{"Das Panel wertet dieses Gerät dann nicht mehr aus. Die Kachel bleibt leer, bis du sie im Editor entfernst.", "Le panneau n'évalue alors plus cet appareil. La tuile reste vide jusqu'à ce que vous la supprimiez dans l'éditeur."},
{"Ertrag heute", "Production du jour"},
{"Laststrom", "Courant de charge (sortie)"},
{"Verbraucht", "Consommé"},
{"Restlaufzeit", "Autonomie restante"},
{"Zusatzeingang", "Entrée auxiliaire"},
{"Eingang Spannung", "Tension d'entrée"},
{"Eingang Strom", "Courant d'entrée"},
{"Ausgang Spannung", "Tension de sortie"},
{"Ausgang Strom", "Courant de sortie"},
{"Strombegrenzung", "Limite de courant"},
{"Netzstrom (230 V)", "Courant secteur (230 V)"},
{"Eingang gesamt", "Entrée totale"},
{"Ausgang gesamt", "Sortie totale"},
{"AC-Eingang (Netz)", "Entrée AC (secteur)"},
{"DC-Eingang (Solar/Auto)", "Entrée DC (solaire/véhicule)"},
{"Balancer", "Équilibreur"},
{"Titel", "Titre"},
{"Nummer", "Numéro"},
{"Als Nächstes", "Étape suivante"},
{"Längs (Front/Heck)", "Longitudinal (avant/arrière)"},
{"Quer (links/rechts)", "Latéral (gauche/droite)"},
{"noch nichts empfangen", "rien reçu pour l'instant"},
{"vor %d s", "il y a %d s"},
{"Cerbo GX verbunden", "Cerbo GX connecté"},
{", Signal ", ", signal"},
{"Starterbatterie ", "Batterie de démarrage"},
{"Mittelpunkt ", "Point milieu"},
{"nicht belegt", "non utilisé"},
{"  ·  ein", "  ·  activé"},
{"  ·  aus", "  ·  désactivé"},
{"gleicht aus", "équilibrage"},
{"ja", "oui"},
{"nein", "non"},
{" von ", " sur "},
{"  ·  Front tiefer", "  ·  avant plus bas"},
{"  ·  Heck tiefer", "  ·  arrière plus bas"},
{"  ·  links tiefer", "  ·  gauche plus bas"},
{"  ·  rechts tiefer", "  ·  droite plus bas"},
{"|Empfang", "|Réception"},
{"Gerät meldet Fehler ", "L'appareil signale le défaut"},
{" – Details in VictronConnect.", " – détails dans VictronConnect."},
{"Dieses Victron-Gerät ist nicht mehr eingerichtet.", "Cet appareil Victron n'est plus configuré."},
{"PIN", "PIN"},
{"Ungueltiges JSON", "JSON invalide"},
{"Set-Cookie", "Set-Cookie"},
{"; Path=/; HttpOnly; SameSite=Strict", "; Path=/; HttpOnly; SameSite=Strict"},
{"Zu viele Versuche - bitte 30 Sekunden warten.", "Trop de tentatives - veuillez attendre 30 secondes."},
{"Passwort falsch.", "Mot de passe incorrect."},
{"Das neue Passwort braucht 8 bis 63 Zeichen.", "Le nouveau mot de passe doit comporter 8 à 63 caractères."},
{"Bitte ein anderes als das Standardpasswort nehmen.", "Veuillez choisir un autre mot de passe que celui par défaut."},
{"Das WLAN-Passwort braucht 8 bis 63 Zeichen.", "Le mot de passe Wi-Fi doit comporter 8 à 63 caractères."},
{"Location", "Location"},
{"Cache-Control", "Cache-Control"},
{"text/plain; charset=utf-8", "text/plain; charset=utf-8"},
{"Datei unbekannt", "Fichier inconnu"},
{"Datei nicht gefunden", "Fichier introuvable"},
{"Content-Disposition", "Content-Disposition"},
{"attachment; filename=\"", "attachment; filename=\""},
{"Datei lässt sich nicht löschen (die aktuelle bleibt, solange der Debug-Log läuft).", "Impossible de supprimer le fichier (le fichier actuel reste tant que le journal de débogage tourne)."},
{"Nicht gefunden", "Introuvable"},
{"Cookie", "Cookie"},
{"SOC-Panel-%04X", "SOC-Panel-%04X"},
{"Dieses Gerät hat noch die alte Speicheraufteilung – einmal per USB neu aufspielen.", "Cet appareil a encore l'ancienne répartition de la mémoire – reflashez-le une fois par USB."},
{"Kein Updater vorhanden – einmal per USB aufspielen (Umgebung …-updater).", "Pas de programme de mise à jour – flashez une fois par USB (environnement …-updater)."},
{"Der Updater lässt sich nicht starten.", "Impossible de démarrer le programme de mise à jour."},
{" (Kanal ", " (canal"},
{"). Das Umbenennen in Zigbee2MQTT betrifft das ganze Gerät.", "). Renommer dans Zigbee2MQTT concerne tout l'appareil."},
{"Auch in Zigbee2MQTT umbenennen", "Renommer aussi dans Zigbee2MQTT"},
{"Umbenennung an Zigbee2MQTT gesendet.", "Changement de nom envoyé à Zigbee2MQTT."},
{"MQTT-Broker eintragen", "Saisir le broker MQTT"},
{"Das Panel spricht direkt mit Zigbee2MQTT. Dafür braucht es die Adresse deines MQTT-Brokers.", "Le panneau dialogue directement avec Zigbee2MQTT. Il a besoin pour cela de l'adresse de votre broker MQTT."},
{"Satellit offline", "Satellite hors ligne"},
{"Simply-Open-Camper-%04X", "Simply-Open-Camper-%04X"},
{"Dieses Gerät ist in Zigbee2MQTT nicht vorhanden.", "Cet appareil n'existe pas dans Zigbee2MQTT."},
{"nicht in Zigbee2MQTT", "pas dans Zigbee2MQTT"},
{"Tippen zum Schalten", "Toucher pour commuter"},
{"Satellit meldet sich nicht", "Le satellite ne répond pas"},
{"Dieses Gerät ist in Zigbee2MQTT nicht (mehr) vorhanden.", "Cet appareil n'existe plus dans Zigbee2MQTT."},
{"Der Satellit hat keine IP-Adresse gemeldet – Einrichten über sein eigenes WLAN „SOC-Satellite-…“.", "Le satellite n'a pas indiqué d'adresse IP – configurez-le via son propre Wi-Fi « SOC-Satellite-… »."},
{"Einrichten im Browser: http://%s/", "Configuration dans le navigateur : http://%s/"},
{"Eigene ESP32 mit Bluetooth-Sensoren (Truma LevelControl, Mopeka, Victron). Sie senden per MQTT, UDP oder Bluetooth – ihre Geräte erscheinen hier und im Editor wie eigene.", "ESP32 personnels avec capteurs Bluetooth (Truma LevelControl, Mopeka, Victron). Ils envoient via MQTT, UDP ou Bluetooth – leurs appareils apparaissent ici et dans l'éditeur comme les vôtres."},
{"Satelliten per Bluetooth", "Satellites via Bluetooth"},
{"Werte direkt per Funk empfangen, ohne WLAN", "Recevoir les valeurs directement par radio, sans Wi-Fi"},
{"Bluetooth-Passwort", "Mot de passe Bluetooth"},
{"Solar, Netz, Ladegerät, Batterie und DC-System vom Cerbo GX (Venus OS). Am GX unter Einstellungen > Dienste > MQTT einschalten und hier die IP-Adresse eintragen. Die Kacheln setzt du danach im Editor.", "Solaire, réseau, chargeur, batterie et système CC du Cerbo GX (Venus OS). Sur le GX, activez Réglages > Services > MQTT et saisissez ici son adresse IP. Placez ensuite les tuiles dans l'éditeur."},
{"Das Panel wertet dieses Victron-Gerät dann nicht mehr aus. Die Kachel bleibt leer, bis du sie im Editor entfernst.", "Le panneau ne lira plus cet appareil Victron. La tuile reste vide jusqu'à ce que vous la retiriez dans l'éditeur."},
{"TD40/TD200", "TD40/TD200"},
{"Gas/Heizung", "Gaz/Chauffage"},
{"vor ", "il y a"},
// clang-format on
