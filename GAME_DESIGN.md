# Spielkonzept

**Skyfront soll den Rückflug genauso spannend machen wie den Start.** Wenn du zu deinem Flugplatz zurückkehrst, kann die Bahn beschädigt sein. Reicht der Treibstoff bis zur nächsten Insel? Kannst du die Maschine dort noch landen?

Heute kannst du im Naval E frei fliegen. Die folgenden Ziele beschreiben den weiteren Ausbau. Den spielbaren Umfang zeigt der [Projektstand](PROJECT_STATUS.md).

## Fluggefühl

Maus und Tastatur sollen für die erste Landung reichen. Bei einem schnellen Richtungswechsel soll die Trägheit des Jets spürbar bleiben. Wer in einer steilen Kurve stärker zieht, dreht enger und verliert Fahrt. Bei einem Looping bestimmt der Pilot selbst, wann er abfängt.

| Spielweise | Geplante Hilfen |
| --- | --- |
| Einsteiger | Stabilisierung, vereinfachtes Cockpit und Hilfe beim Anflug |
| Simulation | Weniger Stabilisierung, mehr Instrumente und spürbare Systemausfälle |
| Experte | Manuelle Startverfahren, Systemverwaltung und anspruchsvolles Wetter |

Treibstoff, Beladung, Luftdichte und Schäden sollen das Flugverhalten verändern. Seitenwind, Turbulenzen, Radbremsen, Luftbremsen und Landeklappen sollen besonders bei der Landung eine Rolle spielen.

## Flugzeuge und Cockpit

Der erste Entwurf war die **SF-22 Ghost**, ein zweistrahliger Jet mit geneigten Leitwerken. Der aktuelle **Naval E** besitzt eine eigene Pilotensicht. Bei weiteren Modellen zählen glaubwürdige Maße, bewegliche Steuerflächen, saubere Geometrie, PBR-Materialien, passende Kollisionsformen und mehrere Detailstufen.

Im Cockpit reagieren Karte, Tankanzeigen, Triebwerksstatus, Steuerknüppel und Schubhebel auf die Simulation. Die Instrumentenbeleuchtung wechselt bei einem Brand automatisch die Farbe. Cockpittasten und Schalter bleiben reine Modelldetails. Animierte Pedale und eine Beleuchtung für Nachtflüge sind mögliche Ergänzungen. Die Anzeigen müssen auch in einer steilen Kurve lesbar bleiben.

<details>
<summary>Frühere Entwürfe und vorläufige Projektnamen</summary>

| Einsatz | Entwürfe |
| --- | --- |
| Jagd und Mehrzweck | SF-22 Ghost, SF-15 Titan, SF-16 Falconer, SF-35 Spectre |
| Erdkampf und Bomber | AT-10 Rhino, SB-2 Phantom, SB-52 Atlas |
| Hubschrauber | AH-90 Viper, UH-60 Guardian |
| Transport und Radar | CT-130 Hercules II, AW-7 Sentinel |
| Senkrechtstart und Training | VT-45 Raven, TR-5 Lynx |

</details>

## Eine Welt, die sich weiterentwickelt

Zwei fiktive Fraktionen betreiben Flugplätze, bewegen Nachschub und reparieren ihre Infrastruktur. KI-Piloten fliegen eigene Einsätze. Aus Versorgungslücken, Verlusten und wechselnden Fronten entstehen neue Missionen. Der Kampagnenstand soll sich speichern lassen.

- **Training** beginnt mit einer Platzrunde. Später folgen Navigation, Formationsflug, Notlandungen und Trägerlandungen.
- **Einsätze** verbinden Aufklärung, Luft- und Bodenziele. Radar, Gegenmaßnahmen, Waffen und Eskalation folgen vereinfachten, fiktiven Spielregeln.
- **Schäden** betreffen einzelne Bauteile. Ein beschädigter Flügel verändert den Auftrieb, ein Leck verkürzt die Reichweite und defekte Elektronik kann Anzeigen ausfallen lassen. Rauch, Verformungen und fehlende Teile machen Schäden sichtbar.
- **Karriere** verbindet Einsätze mit Erfahrung, Auszeichnungen, einem eigenen Hangar und Lackierungen. Wartung, Rettungsmissionen und begehbare Flugplätze sind mögliche Erweiterungen.

## Landschaft, Wetter und Klang

Auf der Inselkarte sollen Küsten, Waldgrenzen und die Befeuerung der Bahn beim Orientieren helfen. Für größere Karten mit weiteren Flugplätzen, Städten, Häfen und Industrieanlagen müssen Streaming und Leistung zuerst im Tiefflug überzeugen. Ausbaustufen von 100 bis 200 km Kantenlänge bleiben offen.

Tageszeit, Wolken, Nebel, Niederschlag und Wind sollen Sicht und Flugbedingungen ändern. Im Cockpit sollen Wind und Triebwerk anders klingen als in der Außenansicht. Funk, Wettergeräusche und räumliche Effekte sollen die Fluggeräusche ergänzen.

## Längerfristige Optionen

- Frei belegbare Tasten, Controller, Joystick und HOTAS. Headtracking und VR später prüfen.
- Replays, Filmkameras, Statistiken, Missionseditor und Unterstützung für Mods.
- Gemeinsame Kampagnen im Koop. Größere Server mit 32 bis 64 Spielern hängen von Netzwerk- und Leistungstests ab.

[Entwicklungsphasen](ROADMAP.md) · [Technische Umsetzung](TECHNICAL_DESIGN.md)
