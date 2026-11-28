# Zigbee

[← Übersicht](Home.md) · [🇬🇧 English](../en/Zigbee.md)

Zigbee-Geräte hängen direkt am Display – über das Funkmodul ESP32-H2 im Steckplatz auf der Rückseite. Zigbee2MQTT
oder ein Zigbee-Stick sind dafür nicht nötig. Die mitgelieferte Antenne muss am Modul aufgesteckt sein.

## Geräte anlernen

1. **Einstellungen → Zigbee → „Gerät anlernen“** (am Display oder im Editor). Das Netz ist 3 Minuten offen.
2. Das Gerät in den Kopplungsmodus bringen – meist Taste lange halten, bis es schnell blinkt; Lampen mehrmals aus-
   und einschalten.
3. Das Modul fragt das Gerät ab und richtet die Meldungen ein. Neue Geräte bekommen von selbst eine Kachel.

Gerät antippen: Werte, Einstellungen, eigener Name, Entfernen.

## In Home Assistant anzeigen

1. In Home Assistant das Add-on **Mosquitto broker** installieren und die MQTT-Integration einrichten.
2. Im Editor: **Einstellungen → MQTT** → Adresse des Brokers, Benutzer und Passwort.
3. Die Geräte erscheinen unter *Geräte & Dienste → MQTT* – schaltbar und mit allen Messwerten.

Entfernst du ein Gerät am Display, meldet es das Gerät in Home Assistant ab.

## Funk einstellen

**Einstellungen → Zigbee → Funk**

| Einstellung | Bedeutung |
|---|---|
| **Kanal** (11–26) | Das Modul fordert alle Geräte auf, mit umzuziehen. Geräte am Netz folgen sofort, Batteriegeräte beim nächsten Aufwachen; manche müssen neu angelernt werden. |
| **Sendeleistung** | 20 dBm (voll) bis −24 dBm |
| **Messwerte abfragen** | Fragt Leistung, Spannung und Zähler ab, wenn ein Gerät sie nicht selbst meldet. Aus bis alle 10 min. |

| Knopf | Wirkung |
|---|---|
| **Kanäle messen** | Funkpegel aller Kanäle – zeigt, wo WLAN oder andere Netze stören |
| **Empfang prüfen** | Empfangsstärke (RSSI) und Verbindungsgüte (LQI) je Gerät |
| **Geräte neu einrichten** | Binden und Melden wiederholen |
| **Modul neu starten** | Netz und Geräte bleiben erhalten |

Die Ergebnisse stehen unter **„Meldungen des Moduls“**.

### Den richtigen Kanal finden

Zigbee und WLAN teilen sich das 2,4-GHz-Band. Ein WLAN-Kanal überdeckt mehrere Zigbee-Kanäle:

| WLAN-Kanal | stört Zigbee-Kanal | ruhig daneben |
|---|---|---|
| 1 | 11–14 | 15 |
| 6 | 16–19 | 20 |
| 11 | 21–24 | 25, 26 |

„Kanäle messen“ zeigt die Pegel in dBm. Um −110 ist still, alles über etwa −90 ist belegt.

## Fehlersuche

| Beobachtung | Was tun |
|---|---|
| Geräte reagieren verzögert, erst schnell, dann gar nicht, dann alles auf einmal | „Kanäle messen“ und auf einen ruhigen Kanal wechseln. Im Test war das die Ursache (WLAN auf Zigbee-Kanal 17). |
| Ein Gerät am Netz reagiert gar nicht mehr | 10 Sekunden stromlos machen |
| Batteriegerät fehlt nach einem Kanalwechsel | einmal betätigen; hilft das nicht, neu anlernen |
| „Modul antwortet nicht“ | Sitz des Moduls im Steckplatz prüfen, Display neu starten |
| Zähler „Sendefehler“ steigt laufend | Empfang prüfen: RSSI besser als etwa −80 dBm und LQI über 30 sind in Ordnung |

Schaltbefehle gehen je Gerät geordnet hinaus: einer zur Zeit, bei schnellem Tippen zählt der letzte Wunsch.

## Netz neu bilden

**Einstellungen → Zigbee → „Netz neu bilden“** (nur am Display): Alle Geräte verlieren die Verbindung und müssen neu
angelernt werden. Nur bei hartnäckigen Störungen nötig. Das neue Netz nimmt den eingestellten Kanal.
