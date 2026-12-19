# 2. Die grundlegende Spielidee

Die wichtigste Inspiration für unser Spiel ist **Nuclear Option**.

Weitere Inspirationen sind:

| Spiel | Gewünschte Inspiration |
|---|---|
| Nuclear Option | Dynamischer Krieg, Fluggefühl, Zugänglichkeit |
| DCS World | Cockpits, Detailgrad und Flugphysik |
| War Thunder | Schadensmodell und Fahrzeugvielfalt |
| VTOL VR | Interaktive Cockpits |
| Arma 3 | Dynamisches Schlachtfeld |
| Ace Combat | Atmosphäre und intensive Flugmomente |
| Microsoft Flight Simulator | Landschaften, Wolken und Beleuchtung |

Nuclear Option ist unsere wichtigste Referenz für das grundsätzliche Spielerlebnis.

Wir entwickeln jedoch ein eigenständiges Spiel mit eigenen Flugzeugen, eigenen Karten, eigener Benutzeroberfläche, eigenen Fraktionen, eigenem Quellcode und eigenen Spielmechaniken.

Die Referenzspiele dienen dazu, die gewünschte Atmosphäre, Zugänglichkeit und Spieltiefe zu vermitteln.

## Meine Vorstellung vom Spielerlebnis

Ich möchte mich wie ein echter Pilot in einem lebendigen, dynamischen Krieg fühlen.

Wenn ich auf einem Flugplatz stehe, sollen andere Flugzeuge starten und landen, Hubschrauber vorbeifliegen, Bodenfahrzeuge unterwegs sein und in der Entfernung Kämpfe stattfinden.

Während ich fliege, soll sich die Welt unabhängig von mir weiterentwickeln.

Wenn ich zurückkomme, könnte sich die Frontlinie verschoben haben, ein Flugplatz beschädigt worden sein oder eine neue Mission auf mich warten.

Der Spieler soll selbst entscheiden können, wie er zum Verlauf des Konflikts beiträgt.

---


# 5. Flugphysik

Die Flugphysik ist einer der wichtigsten Bestandteile des Spiels.

Ich möchte ein Fluggefühl, das realistisch, glaubwürdig und gleichzeitig für Anfänger zugänglich ist.

Der Spieler soll die Eigenschaften seines Flugzeugs spüren.

## Gewünschte Eigenschaften

- Auftrieb
- Luftwiderstand
- Schub
- Gravitation
- Massenträgheit
- Anstellwinkel
- Strömungsabriss
- Unterschiedliche Luftdichte
- Geschwindigkeitsabhängige Steuerwirkung
- Überziehverhalten
- G-Kräfte
- Nachbrenner
- Treibstoffverbrauch
- Veränderungen des Flugverhaltens durch Gewicht
- Beschädigungsabhängiges Flugverhalten
- Fahrwerksphysik
- Radbremsen
- Luftbremsen
- Landeklappen
- Turbulenzen
- Seitenwind

Das Flugzeug soll sich physikalisch nachvollziehbar durch die Welt bewegen.

## Schwierigkeitsgrade

### Einsteiger

- Automatische Stabilisierung
- Unterstützte Steuerung
- Vereinfachte Cockpitbedienung
- Hilfestellungen beim Landen

### Simulation

- Anspruchsvolleres Flugverhalten
- Reduzierte Flugunterstützung
- Erweiterte Cockpitfunktionen
- Realistischere Auswirkungen von Schäden

### Experte

- Umfangreiche Systemverwaltung
- Manuelle Startprozeduren
- Anspruchsvolle Wetterbedingungen
- Minimale Hilfestellungen

---


# 6. Eigene Flugzeuge

Ein besonders wichtiger Bestandteil ist die Erstellung hochwertiger Flugzeugmodelle in Blender.

Ich möchte, dass du Blender möglichst selbstständig über Python-Skripte (`bpy`) steuerst, sofern die lokale Umgebung das ermöglicht.

Die Flugzeuge sollen professionell aussehen und für Echtzeitspiele optimiert sein.

## Geplante Flugzeugtypen

| Projektname | Kategorie |
|---|---|
| SF-22 Ghost | Tarnkappenjäger |
| SF-15 Titan | Schwerer Mehrzweckjäger |
| SF-16 Falconer | Leichter Mehrzweckjäger |
| SF-35 Spectre | Moderner Mehrzweckjet |
| AT-10 Rhino | Erdkampfflugzeug |
| SB-2 Phantom | Tarnkappenbomber |
| SB-52 Atlas | Schwerer Bomber |
| AH-90 Viper | Kampfhubschrauber |
| UH-60 Guardian | Transporthubschrauber |
| CT-130 Hercules II | Transportflugzeug |
| AW-7 Sentinel | Radarflugzeug |
| VT-45 Raven | Senkrechtstarter |
| TR-5 Lynx | Trainingsflugzeug |

Die Namen sind vorläufige Ideen. Entwickle eine eigene, konsistente Designsprache und Namensgebung.

## Anforderungen an die 3D-Modelle

- Glaubwürdige Proportionen
- Hochwertige Rumpfgeometrie
- Saubere Topologie
- Detaillierte Tragflächen
- Modellierte Lufteinlässe
- Detaillierte Triebwerke
- Transparente Cockpithauben
- Detailliertes Fahrwerk
- Separate bewegliche Steuerflächen
- Wartungsklappen und Oberflächendetails
- UV-Mapping
- PBR-Materialien
- Normal Maps
- Roughness Maps
- Metallic Maps
- Verschiedene Lackierungen
- Gebrauchsspuren
- Mehrere Detailstufen (LODs)
- Optimierte Kollisionsmodelle
- Korrekte Skalierung
- Sinnvolle Objekt- und Bone-Namen

Erstelle zunächst ein funktionales Testmodell. Entwickle anschließend schrittweise ein hochwertiges Produktionsmodell.

Überprüfe die Ergebnisse möglichst durch Blender-Renderings aus mehreren Perspektiven und korrigiere sichtbare Modellierungsfehler.

---


# 7. Cockpit

Jedes Flugzeug soll langfristig ein eigenes, detailliertes 3D-Cockpit erhalten.

## Gewünschte Funktionen

- Funktionierendes HUD
- Multifunktionsdisplays
- Geschwindigkeitsanzeige
- Höhenanzeige
- Künstlicher Horizont
- Treibstoffanzeige
- Triebwerksanzeigen
- Warnleuchten
- Kartenansicht
- Navigationsinformationen
- Fahrwerksanzeige
- Beweglicher Steuerknüppel
- Beweglicher Schubhebel
- Animierte Pedale
- Nachtbeleuchtung
- Cockpitbeleuchtung
- Interaktive Schalter
- Bewegliche Cockpithaube
- Freie Kopfbewegung

Die Instrumente sollen mit den tatsächlichen simulierten Flugzeugdaten verbunden sein.

---


# 8. Schadensmodell

Das Schadensmodell soll modular aufgebaut sein.

Ein Flugzeug besteht aus mehreren unabhängig voneinander beschädigbaren Komponenten.

| Bauteil | Mögliche spielerische Auswirkungen |
|---|---|
| Linker Flügel | Ungleichmäßiger Auftrieb |
| Rechter Flügel | Erschwerte Kontrolle |
| Triebwerk | Leistungsverlust |
| Fahrwerk | Probleme bei der Landung |
| Treibstofftank | Treibstoffverlust |
| Elektronik | Ausfall von Anzeigen |
| Hydraulik | Eingeschränkte Steuerung |
| Cockpithaube | Sichtbeeinträchtigungen |
| Höhenruder | Eingeschränkte Nickbewegung |
| Seitenruder | Eingeschränkte Richtungssteuerung |

## Visuelle Schäden

- Verformungen
- Fehlende Bauteile
- Rauchentwicklung
- Feuer
- Funken
- Beschädigte Oberflächen
- Austretende Flüssigkeiten
- Beschädigte Cockpitinstrumente
- Abbrechende Tragflächen
- Trümmerteile

Der Spieler soll versuchen können, ein beschädigtes Flugzeug zurück zum Flugplatz zu bringen und eine Notlandung durchzuführen.

---


# 9. Dynamisches Kriegssystem

Das ist neben der Flugphysik das Herzstück des Spiels und einer der Hauptgründe, weshalb Nuclear Option unsere wichtigste Inspiration ist.

Die Spielwelt soll sich auch ohne den Spieler weiterentwickeln.

## Fraktionen

Zunächst zwei vollständig fiktive Fraktionen mit eigenen:

- Flugzeugen
- Fahrzeugen
- Militärbasen
- Farben
- Symbolen
- Wirtschaftssystemen
- Ressourcen
- Technologien
- KI-Persönlichkeiten

## Dynamische Ereignisse

- Flugplätze können den Besitzer wechseln.
- Frontlinien verschieben sich.
- KI-Flugzeuge starten selbstständig.
- Bodenfahrzeuge bewegen sich durch die Welt.
- Nachschub wird transportiert.
- Beschädigte Einrichtungen werden repariert.
- Ressourcen werden produziert und verbraucht.
- Missionen entstehen automatisch.
- Verluste beeinflussen den weiteren Kriegsverlauf.

Der Krieg soll gespeichert und später fortgesetzt werden können.

## Eigenständige Besonderheit

Ich möchte langfristig ein System, in dem der Spieler eine persönliche Pilotenkarriesre innerhalb einer persistenten Spielwelt erlebt.

Der Spieler kann Erfahrungen sammeln, unterschiedliche Maschinen freischalten, Auszeichnungen erhalten und seinen eigenen Piloten entwickeln.

---


# 10. Spielinterne Kampfsysteme

Das Spiel soll unterschiedliche abstrahierte und fiktive Kampfsysteme besitzen.

- Bordkanonen
- Luft-Luft-Spielmechaniken
- Luft-Boden-Spielmechaniken
- Raketen
- Bomben
- Gegenmaßnahmen
- Radarbildschirm
- Warnsysteme
- Elektronische Störungen
- Aufklärung
- Spielinterne Zielmarkierungen

Alle Systeme sollen für das Gameplay entwickelt und ausbalanciert werden.

Verwende fiktive technische Werte, vereinfachte Simulationen und spielerische Regeln.

Langfristig soll es auch ein fiktives Eskalationssystem mit strategischen Waffen und weitreichenden Konsequenzen für die Spielwelt geben.

Dazu gehören visuelle Effekte, veränderte Umweltbedingungen, beschädigte Infrastruktur und Auswirkungen auf den weiteren Kampagnenverlauf.

---


# 11. Spielwelt und Karten

## Langfristige Zielgröße

- Erste Testkarte mit etwa 5 × 5 km
- Erste spielbare Karte mit etwa 30 × 30 km
- Spätere große Karten mit 100 × 100 km
- Langfristiges Ziel von bis zu 200 × 200 km, sofern technisch sinnvoll

## Landschaften

- Gebirge
- Wälder
- Täler
- Flüsse
- Inseln
- Küsten
- Städte
- Dörfer
- Landwirtschaft
- Industriegebiete
- Wüsten
- Schneegebiete
- Große Meeresflächen

## Infrastruktur

- Militärflugplätze
- Zivilflughäfen
- Landebahnen
- Rollwege
- Hangars
- Kontrolltürme
- Häfen
- Straßen
- Brücken
- Eisenbahnstrecken
- Fabriken
- Kraftwerke
- Lagerhallen
- Flugzeugträger

Die Welt soll auch bei schnellen Tiefflügen überzeugend aussehen.

Verwende bei Bedarf World Partition, Level Streaming, HLOD und weitere geeignete Optimierungstechniken.

---


# 12. Wetter und Atmosphäre

- Dynamischer Tag-Nacht-Wechsel
- Sonnenaufgang
- Sonnenuntergang
- Realistische Wolken
- Regen
- Gewitter
- Blitze
- Nebel
- Schnee
- Unterschiedliche Windverhältnisse
- Turbulenzen
- Veränderliche Sichtweite
- Kondensstreifen
- Wasserdampf an Tragflächen
- Überschallknall
- Triebwerkshitze
- Bewegliche Vegetation
- Nachtbeleuchtung der Städte
- Landebahnbefeuerung

Wetterbedingungen sollen das Flugerlebnis tatsächlich beeinflussen.

---


# 13. Grafik

Wir verwenden Unreal Engine 5.

Ich wünsche mir eine möglichst realistische und atmosphärische Grafik, die gleichzeitig auf normalen Gaming-PCs spielbar bleibt.

Prüfe insbesondere folgende Technologien auf ihre Eignung:

- Nanite
- Lumen
- Niagara
- Volumetric Clouds
- Sky Atmosphere
- Virtual Shadow Maps
- World Partition
- Material Instances
- Decals
- Temporal Super Resolution
- DLSS und FSR, sofern kompatibel und sinnvoll

## Grafikoptionen

- Niedrig
- Mittel
- Hoch
- Ultra
- Benutzerdefiniert

Unser langfristiges Performanceziel sind stabile 60 FPS auf geeigneter Hardware.

Überprüfe regelmäßig die tatsächliche Performance und entwickle nicht ausschließlich für leistungsstarke High-End-PCs.

---


# 14. Sounddesign

Der Sound soll einen großen Teil der Atmosphäre ausmachen.

Ich habe mich bereits mit FL Studio beschäftigt. Wir können es später für Sounddesign und Musik verwenden.

## Gewünschte Geräusche

- Triebwerksstart
- Triebwerksabschaltung
- Nachbrenner
- Unterschiedliche Drehzahlen
- Luftströmungen
- Cockpitgeräusche
- Funkverkehr
- Warnsignale
- Fahrwerksbewegungen
- Bremsen
- Reifen beim Aufsetzen
- Regen auf der Cockpithaube
- Überschallknall
- Dopplereffekt
- Umgebungsgeräusche
- Entfernte Explosionen
- Dynamische Hintergrundmusik

Innen- und Außenansicht sollen unterschiedliche Klangcharakteristiken besitzen.

---


# 15. Steuerung und Kameras

## Unterstützte Eingabegeräte

- Maus und Tastatur
- Xbox-Controller
- PlayStation-Controller
- Joystick
- HOTAS
- Später eventuell VR und Headtracking

## Kameraperspektiven

- Cockpitansicht
- Verfolgerkamera
- Freie Außenkamera
- Filmkamera
- Flügelkamera
- Fly-by-Kamera
- Beobachterkamera
- Wiederholungsmodus

Die Flugsteuerung soll auch ohne Joystick angenehm funktionieren.

Alle wichtigen Tasten sollen frei belegbar sein.

---


# 16. Spielmodi

## Freier Flug

Der Spieler kann ohne Zeitdruck fliegen und Flugzeuge testen.

## Trainingsmodus

- Starten
- Landen
- Kurvenflüge
- Formationsflug
- Navigation
- Notlandungen
- Flugzeugträgerlandungen

## Dynamische Einzelspielerkampagne

Persistente Spielwelt mit dynamischen Ereignissen und KI-Fraktionen.

## Koop-Modus

Mehrere Spieler können gemeinsam innerhalb derselben Kampagne spielen.

## Multiplayer

Langfristig größere Server mit menschlichen Spielern und KI-Einheiten.

Angestrebtes langfristiges Ziel sind 32 bis 64 Spieler, abhängig von den Ergebnissen der Netzwerk- und Performancetests.

## Missionseditor

Spieler sollen später eigene Szenarien und Missionen erstellen können.

---


# 17. Besondere Funktionen zur Abgrenzung

Folgende eigenständige Funktionen möchte ich langfristig berücksichtigen:

- Begehbare Militärflugplätze
- Aussteigen aus dem Flugzeug
- Einsteigen über eine Leiter
- Persönliche Pilotenkarriere
- Eigener Hangar
- Individuelle Flugzeuglackierungen
- Dynamische Reparaturen
- Schleudersitz
- Fallschirm
- Rettungsmissionen
- Persistente Kampagnen
- Flugzeugwartung
- Dynamische Funkkommunikation
- Wirtschaftssystem
- Wetterabhängige Ereignisse
- Wiederholungen und Filmaufnahmen
- Mod-Unterstützung
- Statistiken nach jedem Flug

Diese Funktionen sind langfristige Ziele und sollen die Entwicklung des ersten Prototyps nicht verzögern.

---


# 20. Unser allererstes Flugzeug

Unser erstes richtiges Flugzeug soll vorläufig **SF-22 Ghost** heißen.

Es soll ein moderner, fiktiver zweistrahliger Kampfjet sein.

## Designvorstellung

- Zwei Triebwerke
- Zwei nach außen geneigte Seitenleitwerke
- Sportliche, kantige Silhouette
- Geschwungener Übergang von Rumpf zu Tragflächen
- Große transparente Cockpithaube
- Ein Pilot
- Einziehbares Dreibeinfahrwerk
- Dunkelgraue Tarnlackierung
- Eigene geometrische Formensprache
- Detaillierte Oberflächen
- Moderne Cockpitanzeigen
- Animierte Triebwerksauslässe

Erstelle zuerst eine vereinfachte Version für die Flugphysik.

Verbessere anschließend das Modell schrittweise und behalte frühere funktionierende Versionen über die Versionsverwaltung bei.

---



## Referenz für Fluggefühl und Landschaft vom 19.12.2026
Nutzeraufnahme 20261219-1412-35.9959326.mp4 aus Nuclear Option. Beobachtungen als Orientierung für eigene Modelle, Instrumente und Landschaften. Keine Videodatei oder Spielassets im Projekt.

- 1:32–1:36. Nach dem Abheben rascher Übergang in eine steile Rechtskurve. Im Cockpit bleibt die Instrumententafel am Flugzeug ausgerichtet. Die Landschaft dreht sich deutlich.
- 1:50–1:54. Schneller Wechsel von rechts über die Horizontale nach links. Beim Test Rollgeschwindigkeit, Kurs und Höhe getrennt beobachten.
- 2:00–2:03. Außenansicht mit fast waagerechtem Horizont und stark gerolltem Jet. Kurze Kondensation über den Tragflächen. Als zusätzliche freie Ansicht denkbar. Die mitrollende Verfolgerkamera bleibt erhalten.
- 2:10–2:17,5. Bei 100 % Schub fällt das angezeigte Tempo von 587 auf rund 380 km/h, die Höhe steigt von 495 auf etwa 1100 m. Das zeigt den Energieverlust beim Hochziehen. Keine eindeutige Aussage über die interne Steuerkennlinie.
- Grafikziel für Skyfront sind ein eigenes 3D-Cockpit mit gut lesbaren Instrumenten, wechselnde Beleuchtung, Licht und Schatten auf Feldern und Wäldern, felsige Berge mit hellen Gipfeln und gestaffelte Wolken.

## 19.12.2026 · Kurven und Loopings
Ausgangspunkt ist die einsitzige Super Hornet in den bereitgestellten Flugzeugfotos. Der Nutzerclip um 1 min 50 s zeigt einen Wechsel der Querneigung über mehrere Sekunden. Die erste Abstimmung orientiert sich an diesem Zeitfenster. Seitliche Eingabe baut die Querneigung auf, zusätzlicher Zug erhöht die Kurvenrate. Die vertikale Komponente einer Diagonale bleibt auch beim Drücken erhalten. Ein Looping entsteht durch anhaltenden Zug. Der Pilot bestimmt Beginn und Ende mit dem Mauszeiger.
