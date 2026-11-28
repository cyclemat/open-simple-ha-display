# Diagnose

[← Übersicht](Home.md) · [🇬🇧 English](../en/Diagnostics.md)

Diagnose läuft nur auf Anfrage – das Display schreibt kein Dauer-Log.

## Serielle Konsole

USB-C des Displays, 115200 Baud. `help` zeigt alle Befehle.

| Befehl | Zeigt / macht |
|---|---|
| `debug` | Überblick: Netzwerk, Speicher, Verbindungen |
| `zb` | Stand des Zigbee-Moduls, Geräte, Meldungen |
| `zb nb` | Empfang je Gerät (RSSI, LQI), Fehlerzähler |
| `zb scan` | Funkpegel aller Kanäle |
| `zb channel 20` | Kanal wechseln |
| `zb txpower 20`, `zb poll 60` | Sendeleistung, Abfrage der Messwerte |
| `zb setup`, `zb reboot` | Geräte neu einrichten, Modul neu starten |
| `zb trace on`, `zb diag on` | Schaltbefehle bzw. jede Funknachricht mitschreiben |
| `voice`, `voice go` | Stand des Sprachassistenten, ohne Aufweckwort zuhören |
| `esph` | Stand der ESPHome-Schnittstelle |
| `shot` | Bildschirmfoto (mit `tools/shot.py` abholen) |

Die Ergebnisse der `zb`-Befehle stehen danach unter `zb` im Abschnitt `log`.

## Bildschirmfoto

```
python tools/shot.py COM5 bild.png          # halbe Auflösung, etwa 30 s
python tools/shot.py COM5 bild.png full     # volle Auflösung, etwa 2 min
```

## Debug-Log

Im Editor unter **Einstellungen → Info** einschaltbar; schreibt auf die SD-Karte oder in den Arbeitsspeicher.

## Häufige Fragen

**Das Display ist unter `open-simple-ha.local` nicht erreichbar.**
Die IP-Adresse steht am Display unter Zahnrad → Info. Manche Netze leiten `.local`-Namen nicht weiter.

**Web-Passwort vergessen.**
Am Display unter Zahnrad → Netzwerk zurücksetzen.

**Kacheln aus Home Assistant bleiben leer.**
Zahnrad → Home Assistant → „Stand“ ansehen. Meist stimmt die Adresse nicht oder das Token wurde in Home Assistant
gelöscht.

**Zigbee-Geräte erscheinen nicht in Home Assistant.**
MQTT prüfen (Zahnrad → MQTT): Der Mosquitto-Broker muss laufen und die MQTT-Integration eingerichtet sein.

**Zigbee reagiert träge.**
Siehe [Zigbee → Fehlersuche](Zigbee.md#fehlersuche) – fast immer ein vom WLAN belegter Kanal.
