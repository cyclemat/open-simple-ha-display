# Home Assistant

[← Übersicht](Home.md) · [🇬🇧 English](../en/Home-Assistant.md)

## Verbinden

1. In Home Assistant unten links auf deinen Namen → **Sicherheit** → **Langlebige Zugangs-Token** → Token erstellen.
2. Im Editor des Displays: **Einstellungen → Home Assistant** → Adresse (z. B. `http://192.168.1.10:8123`) und Token
   eintragen → „Speichern und verbinden“.
3. Die Geräte stehen jetzt links in der Geräteliste. Aufs Display ziehen und speichern.

Das Token bleibt im Display gespeichert und wird nirgends angezeigt. Am Display selbst lässt es sich auch eintragen
(Zahnrad → Home Assistant) – weil es sehr lang ist, geht das Einfügen im Browser leichter.

`https://` funktioniert mit öffentlich gültigem Zertifikat, nicht mit selbst signiertem.

## Kacheln

- **Licht und Schalter:** Tippen schaltet, langes Drücken öffnet Helligkeit und Farbe. Die Kachel zeigt die echte
  Lichtfarbe.
- **Alles andere** (Sensoren, Klima, Rollläden, Schlösser, Media Player, Szenen, Skripte …) *(Beta)*: Wert-Kachel mit
  eigenem Bedienfenster.
- **„Nur Symbol“:** im Editor unter *Darstellung*. Ohne Rahmen und Text, frei in der Größe – gut auf einem Grundriss
  als Hintergrundbild.
- Das Display abonniert bei Home Assistant nur, was als Kachel aufliegt.

## Kameras *(Beta)*

Eine Kamera-Entität aufs Display ziehen. Die Kachel holt alle 10 Sekunden ein neues Bild, Antippen zeigt die Kamera
im Vollbild. Es ist eine Bildfolge – kein flüssiges Video, kein Ton.

## Ton aus Home Assistant *(Beta)*

Lautsprecher (4–8 Ω) an die Lautsprecher-Buchse des Displays. Zwei Wege:

- **Benachrichtigung „Ton“** des Displays (braucht MQTT): Nachricht `gong`, `beep`, `alarm`, `stop` oder der Name
  einer MP3-Datei aus dem Ordner `/sounds` der SD-Karte.
- **Media Player** der [ESPHome-Schnittstelle](Sprachassistent-und-ESPHome.md): Musik und Ansagen.

## Symbole

Neben den eingebauten Symbolen kannst du eigene PNGs hochladen oder mit dem Knopf **HA** den Symbolkatalog von Home
Assistant durchsuchen (englische Namen wie hinter `mdi:`). Der Browser braucht dafür Internet. Bis zu 96 eigene
Symbole.

## Kein Daten-Kreislauf

- Das Display meldet nur, was an seinem eigenen Zigbee-Modul hängt – nie etwas, das aus Home Assistant kommt.
- Seine eigenen Geräte erkennt es in Home Assistant wieder und bietet sie in der Geräteliste nicht noch einmal an.

## Einschränkungen

- Alarmanlagen mit Code lassen sich nicht schalten.
- Einstellungen von Zigbee-Geräten des Displays lassen sich nur am Display bzw. im Editor ändern, nicht aus Home
  Assistant.
