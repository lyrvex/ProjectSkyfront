# Technischer Aufbau

## 27.12.2026 · Funk im Tal

COM 2 verwendet die bestehenden Instanzen von RiverFlights. Aufträge erhalten nur eigene Jets in Transit oder Patrol. Rückflug, Anflug und Bahnfreigabe bleiben in der vorhandenen Zustandsmaschine. Das Führungsflugzeug liefert Position und Geschwindigkeit. Die Begleiter steuern mit gedämpfter Geschwindigkeitskorrektur auf versetzte Positionen. Höhenabstand und Ausweichbewegung haben Vorrang. Beim Einsatzneustart werden Kanal, Auswahl, Ziel, Auftrag und Funkpause zurückgesetzt.

Die Zielübergabe speichert die Nummer eines erfassten regionalen Luftkontakts bis acht Sekunden nach der letzten vollständigen Erfassung. Die Zuordnung wird vor Annahme und während der Verfolgung gegen Team und Flugzustand geprüft. Der bestehende Patrouillenkampf bleibt eine abstrakte Simulation. Die Bodenmissionen des Inselverbands bleiben auf COM 1.

## 27.12.2026 · Schnellstart und Startplatzwahl

StartGame.ps1 verhindert parallele Aufrufe über einen benannten Mutex und prüft die Prozesspfade. GameStamp.ps1 prüft Dateinamen, Länge und Änderungszeit von Projekt, Source, Config, Content, optionalem Cockpit, EXE und Paketdateien. Der Vergleich dient der schnellen Änderungserkennung. Bei einem fehlenden oder veralteten Paket bleibt der bisherige Unreal-Spielmodus verfügbar. Das Spiel nutzt die bisherige GameUserSettings.ini. Der lokale Cockpitexport wird nur in die private Spielkopie übernommen.

Die 801 Geländezeilen werden parallel erzeugt. Normalen werden in derselben Reihenfolge wie bisher addiert. Bewuchs verwendet dieselben Dreiecke anhand der bereits berechneten Höhen. Außerhalb des Gitters bleibt die ursprüngliche Abfrage aktiv. 801 Achsenpositionen und 20.147 Höhenproben einschließlich der Rasterübergänge wurden geprüft. Die Tiefen für das Meer stammen aus dem vorhandenen Höhenfeld. Temporäre Wasser- und Indexdaten werden vor der Bepflanzung freigegeben. Baumgruppen verwenden hierarchische Instanzen. Für den Detailwechsel der Geländeabschnitte werden Entfernungsquadrate verglichen und temporäre Listen wiederverwendet.

### Bildrate in den neun Wetteransichten

Gesamtwert je Lauf aus der Zahl der gemessenen Bilder geteilt durch die Summe der Messzeiten. Jede Spalte enthält einen Durchlauf. Die Ausgabegröße bleibt auch bei verringerter interner Auflösung gleich.

| Szene | 1080p | 1080p Profil | 2160p | 2160p Profil |
| --- | ---: | ---: | ---: | ---: |
| Dawn | 56,4 | 68,8 | 14,9 | 40,6 |
| Sunset | 57,6 | 69,3 | 15,3 | 41,0 |
| Overcast | 47,2 | 57,9 | 14,1 | 35,7 |
| Fog | 46,0 | 55,5 | 13,8 | 35,0 |
| Rain | 47,3 | 56,5 | 16,0 | 36,9 |
| Storm | 46,8 | 53,5 | 13,9 | 35,5 |
| Night | 51,0 | 59,5 | 14,8 | 37,5 |
| FlyRain | 41,1 | 52,5 | 14,0 | 31,1 |
| SideRain | 46,3 | 58,2 | 24,2 | 36,3 |
| Gesamt (FPS) | 48,4 | 58,6 | 15,2 | 36,4 |

## 27.12.2026 · Flugplätze, Versorgung und Höhenradar

Die Module 18 bis 30 in Blender/Scripts/theater.py ergänzen die regionale Bibliothek. Der Lader prüft jeden Abschnitt und hält Antennen und Unterbauten getrennt. Bei den Gipfeln und beim Radarwagen drehen sich nur die Antennen. Das Netz verknüpft Darstellung, Kontakt, Zielauswahl und Betriebszustand über gemeinsame Nummern. Zerstörte Anlagen sperren den Raum nicht weiter. Bei den offenen Hangars bleiben Einfahrt und Innenraum frei.

Der Boden unter Larch, Aurora, Pinnacle und Thorn folgt vermessenen Gitterpunkten. Die Flächen werden über 520 m in das umliegende Gelände eingeblendet. Das Höhenradar ist nur in der Eroberung für den größeren Überwachungsbereich zuständig. Die Inselübungen behalten ihren ursprünglichen Aufbau. In der Simulation senkt der Verlust des Radars den nominellen Bereich von 10,5 auf 1,8 km. Das Ausschalten der zugehörigen Flugabwehr beendet diesen Anteil der Überwachung. Die Nahverteidigung hat einen eigenen Zustand.

## 27.12.2026 · Wetterradar und Sichtlinien

WeatherModel.h liefert zusammenhängende, mit dem Wind veränderliche Zellen. Die horizontale Strömung um Auge und Trichter hat zwei Komponenten. Die Höhe des Ascheaustritts wird einmal am Bodengitter ermittelt. Ein Blitz erhält eine Weltposition, die bis zum Ende des Blitzes feststeht. Der Abstand zum nächstgelegenen Höhenabschnitt bestimmt die Tonverzögerung bei 343 m/s.

WeatherRadar.h integriert Dämpfung und Störung an 3 bis 48 Stellen der Sichtlinie. Im Beispiel mit einer durchquerten Zelle lagen beide Enden unter 5 % lokaler Intensität. Trotzdem blieben optisch 6,6 % und per Radar 73,8 % des Reichweitenfaktors. Die KI verlor den entfernten Kontakt und erkannte einen näheren weiterhin. Die Instrumentenkarte berechnet zehn Streifen aus einem gemeinsamen Zeitpunkt und aktualisiert die BGRA-Textur erst nach dem letzten Streifen. Bei ausgeschaltetem WX ruht die Berechnung. Die Vorschau lässt sich nach Tools/VerifySortie.cmd mit Tools/PreviewRadar.ps1 neu erstellen.

## 27.12.2026 · Rauchspur, Mündungsfeuer und Stereoton

FlightEffects.h bündelt die Hüllkurven. Die Spitze reagiert 360 ms, das Licht 74 ms. Von der Spur bleiben 24 mit Zeitstempel versehene Positionen im Abstand von 2,6 m erhalten. Die letzten Flocken lösen sich nach 820 ms auf. Mündungsfeuer und Gas laufen 23 bzw. 190 ms. Bei mehreren Schüssen im selben Bild steuert das Alter des jüngsten Schusses die Helligkeit.

Der Audiothread verarbeitet Zweikanal-PCM mit 32 kHz. Die Anzahl übergebener Werte wird in Stereoframes umgerechnet. Das Funkband behält beide Kanäle. Der Oszillator für Dauerfeuer läuft über Puffergrenzen hinweg und ein Hochpass entfernt den Gleichanteil. Im isolierten Test lagen der stärkste Anteil zwischen 70 und 129 Hz bei 100 Hz und der Mittelwert bei −26,4 PCM-Einheiten. Volle Auslenkung des Motors ergab 12,2 dB Pegeldifferenz. Der Test vergleicht auch eine durchgehende Sekunde mit 397 Frames großen Teilpuffern.

## 27.12.2026 · Visier und Cockpitinstrumente

Combiner.h enthält die Projektion des einbeschriebenen Rechtecks, die Segmentbegrenzung und ein eigenes Alphabet aus Linien. GlassHUD.inl liefert die echten Zustandswerte des Jets und projiziert alle vier Glasecken. Die Blickrichtung beeinflusst die Projektion, die Fluglage bleibt vom Blickwinkel unabhängig. Die Karte besteht aus 32 texturierten Dreiecken auf dem rechten Display. Der lokale GLB-Test vergleicht Anker und prüft die Lage der Strahlen gegen die importierten Dreiecke.

Nach Tools/VerifySortie.cmd zeichnet Tools/PreviewGlass.ps1 die Linien aus Builds/Combiner-lines.txt für die Handbuchabbildung. Die Werte der beiden Beispielszenen stehen in Tests/Combiner.cpp.

## 27.12.2026 · Luftverkehr im Flusstal

RiverFlights.h verwaltet acht Flugzeuge in 50-ms-Schritten und verwendet die Platz- und Lieferbestände des Straßennetzes. Der Endanflug startet 2.750 m vor dem Aufsetzpunkt. Die Sperrprüfung umfasst fünf Proben auf der Piste sowie fünf entlang des Anflugs. Alleingültige Belegung je Bahn, Vorrang für Ankünfte und Abbruch bei Spielerbelegung werden in Tests/RiverFlights.cpp geprüft. Die Anzeige nutzt vorhandene Blender-Exporte aus dem Inselbetrieb.

## 27.12.2026 · Anflugfreigabe

Base::sampleApproach liest fünf Proben gleichmäßig über 2.150 m. Ein Abwindwert über 6 oder ein Windunterschied über 18 zwischen Anfang und Ende sperrt den Anflug. Das sind Spielparameter. Der mittlere Abwind erhöht die Anflughöhe zwischen den festen Endpunkten. Die Seitenwindkorrektur geht über den letzten zwölf Höhenmetern auf null zurück. Die Tests trennen Wetterdaten, definierte Testfronten und vollständige KI-Umläufe. HangarSelection.h kapselt die Wechsel zwischen Basis, Jet, Transporter und Auftrag.

## 27.12.2026 · Kacheln und Flugdeck

TerrainTiles verarbeitet 20 × 20 Kacheln. Jede Stufe teilt dieselben 160 Randsegmente. Die Tests zählen 3.200, 1.032 und 392 Dreiecke pro Kachel. Bis zu drei Wechsel pro Bild begrenzen die Umbauarbeit. DeckOps berechnet Position und Flugzeugkontakt aus derselben Uhr. Die Halteposition bei 8 m führt über 108 m Katapultstrecke zum Abheben. Carrier.cpp prüft zulässige und abgewiesene Kontakte.

Für die Außenlastenansicht nach dem Export im Projektordner `C:\blender.exe -b --factory-startup --python-exit-code 1 -P Blender/Scripts/theater_view.py -- --stores` aufrufen. Ohne Zusatz entsteht die Hafenansicht.

## 26.12.2026 · Flussregion und Prüfung ohne Spielstart

Theater.h enthält die Positionen, Straßen, Geländeeinschnitte, Fahrzeuge und Vorräte. Archipelago.h nutzt dieselben Koordinaten für Höhen, Ballistik und Radkontakt. RiverDistrict.cpp platziert die zehn Blender-Module in Metern, animiert Kolonnen, Radare und Schiff und blendet getroffene Ziele aus. District.inl instanziert die bestehenden Tower, Hallen und Lampen. Die ursprüngliche KI in Operations.h bleibt auf den drei Inselplätzen stationiert.

Die beiden Blender-Skripte erzeugen die Modelle und danach eine separate Ansicht. Vor einer Neuerzeugung manuelle Änderungen an der Blend-Datei sichern. Die Laufzeitdaten liegen bereits im Repository. Für die automatisierten Prüfungen reicht der letzte Befehl.

~~~powershell
C:\blender.exe -b --factory-startup --python-exit-code 1 -P Blender/Scripts/theater.py
C:\blender.exe -b --factory-startup --python-exit-code 1 -P Blender/Scripts/theater_view.py
.\Tools\BakeChart.cmd
.\Tools\VerifySortie.cmd
~~~

VerifySortie läuft mit Visual Studio 2022 und Node.js. Die Tests schreiben nach Builds. Der Test für die optionale Cockpitvariante läuft bei vorhandener lokaler Station.bin mit. Das Spiel bleibt geschlossen.


## 26.12.2026 · Flight Deck lokal erzeugen

Vom Projektordner aus mit Blender 5.2.3 im Hintergrund ausführen. Die Konvertierung legt die F-16-Teile und Lizenztexte lokal ab. Sie ersetzt die lokalen Ausgaben Falcon.blend, FlightDeck.glb und Saved/Falcon/Station.bin. Manuelle Bearbeitungen vorher separat speichern.

~~~powershell
C:\blender.exe -b --factory-startup --python-exit-code 1 -P Blender/Scripts/falcon.py
.\Tools\BakeChart.cmd
node Tools/CheckFlightDeck.cjs
~~~

Das Skript verwendet Augenkoordinaten in Metern. CanopyFrame und MainPanel sind die Wurzeln. MainPanel hat die Kinder LeftMFD_Screen, CenterMFD_Screen, RightMFD_Screen und HUD_CombinerGlass. Für Unreal wird die Y-Achse gespiegelt. Das stationäre Innenmodell und zwei bewegliche Gruppen werden wie bisher in Zentimetern gelesen. Die Glasfläche im Blender-Modell ist im Spiel eine freie Projektionsöffnung. GlassHUD.inl begrenzt Linien im projizierten Rechteck und lässt Text mit zu wenig Rand weg. Bei freiem Blick erlischt das HUD. Der Unreal-Parameter -NavalDeck lädt die bisherigen Instrumente mit Helmvisier.

Die Höhenfunktion in Archipelago.h nutzt double und dieselben Dreiecke für Darstellung und Kontakt. Achsenabstände von 75, 150 und 300 m verbinden das Zentrum mit dem äußeren Gelände. Die spielbare Grenze liegt 40 km vom Zentrum, die Geländegrenze bei 60 km. Das Raster ist statisch. BakeChart.cpp erzeugt 2048 × 2048 BGRA-Pixel für Hangar, Einsatzkarte und MFD sowie vorzeichenbehaftete Höhen in Dezimetern unter Builds/Theater.r16. Nach Höhenänderungen neu erzeugen.

Die Zeitsteuerung von Kanone und Raketen steht in ReleaseTiming.h. WeatherModel.h berechnet gemeinsame Wetterwerte für Drift, Vereisung, Sicht, Zielsuchweite und Bahnsperren. Der Wetterstatus einer Bahn ist vom dauerhaften Schaden getrennt. Das Menü simuliert den Verkehr als Vorschau. Beim Übergang in den Flug beginnt eine neue Simulation.


Das Unreal-Projekt liegt unter [Unreal/Skyfront](Unreal/Skyfront). Beim Start lädt Unreal die Karte `/Engine/Maps/Entry`. Der Spielmodus `SkyMode` und der Jet erzeugen die Szene zur Laufzeit. Der [C++-Quellcode](Unreal/Skyfront/Source/Skyfront) enthält Simulation, Darstellung und Eingabe.

## Vom Mauszeiger zum Flugzeug

1. **Eingabe** – `MouseStick.h` sammelt die Mausbewegung. `DampedStick` nähert sich dem Ziel mit maximal 7,5 Radien pro Sekunde und einer Zeitkonstante von 55 ms. HUD und Flugsteuerung lesen dieselbe Position. Zentrieren löscht Ziel und Ausschlag sofort.
2. **Simulation** – `SkyJet.cpp` integriert mit 120 Hz. `Pilot.h` verwendet am Boden und bei langsamen, flachen Anflügen unter 26 m das Auftriebsmodell aus `FlightState.h` mit `Assist.h`. Im freien Flug bestimmen Nick- und Gierrate die Flugbahn. Last, Rollen und Seitenruder erhöhen den Widerstand.
3. **Fluglage** – `FlightAxes` führt das Bezugssystem der Flugbahn als Quaternion mit. Der Jet kombiniert Flugbahn, freie Rollbewegung und lokalen Anstellwinkel. `RollStep` begrenzt die Drehgeschwindigkeit abhängig vom Tempo. Die Verfolgerkamera folgt gedämpft, die Cockpitkamera folgt der Rumpflage.
4. **Bodenkontakt** – `SkyJet.cpp` prüft Bahn, Gelände, Flügelhöhe und Sinkrate. `LandingGear.h` steuert das animierte Fahrwerk. Die Ausfahrzeit beträgt zwei Sekunden.

## Hindernisse und Absturz

Beim Aufbau der Karte trägt SkyJet die sechs Hangars, den Tower und die tatsächlich platzierten Bäume in ein Raster mit 64 m Kantenlänge ein. Die Baumform besteht aus Stamm und vier schmaler werdenden Kronenabschnitten. Pro Physikschritt prüft `SweepJet` die Wege von Punkten an Rumpf, Flügeln und Leitwerk gegen die um den jeweiligen Radius erweiterten Quader. Das Raster verwendet Meter, die Darstellung Zentimeter.

`SweepJet` priorisiert Rumpfkontakt und ermittelt sonst die innerste getroffene Flügelstation oder das betroffene Leitwerk. `Strike` trennt anhand von Tempo, Hindernis und Kontaktpunkt ein Stück ab. `CutPart` teilt die Dreiecke der Außenhaut und der betroffenen Steuerflächen, interpoliert die UVs und sichert das Original bis zum Neustart. Die verbleibende Spannweite begrenzt weitere Kollisionsproben. Asymmetrischer Verlust erzeugt ein Rollmoment. Weniger Leitwerksfläche begrenzt die Nick- und Giersteuerung. Beim Totalschaden wird das Trümmermodell aus den verbleibenden Teilen aufgebaut.

`Fracture.cpp` zerschneidet beim Laden das Außenmodell an schrägen Ebenen. Die Schnittpunkte übernehmen interpolierte Texturkoordinaten. UV3 markiert Bruchkanten und Materialgruppen. Fahrwerk und Steuerflächen bilden eigene Teile. `Tools/CreateWreck.ps1` erzeugt `M_SF_Wreck` aus `Slate.ush`, `Wreck.ush` und dem Lackatlas `NavalPaint`.

`Debris.cpp` übernimmt die Geschwindigkeit vor dem Kontakt. Jedes Teil hat eine eigene Rotation, Schwerkraft, Luftwiderstand und Gleitreibung. Stützpunkte aus 26 Richtungen liefern die Ausdehnung für den Bodenkontakt und die Kollision mit Gebäudequadern. Die Kontaktantwort entfernt die Geschwindigkeit in die Wand oder den Boden. `Impact.cpp` steuert Glut, Licht und Rauch. Die Kamera behält Position, Orientierung und Bildwinkel beim Aufprall bei. `FlyCamera` verarbeitet freie Bewegung und richtet die Kamera nur auf Tastendruck zum gewichteten Mittelpunkt der Trümmer aus. Beim Neustart verschwinden die Bruchstücke und das unbeschädigte Modell wird wieder sichtbar. Die Explosion nutzt `M_SF_Impact`. Bei Änderungen an `Assets/Materials/Impact.ush` das Material über `Tools/CreateImpact.ps1` neu erzeugen.

## Systeme bei Flügelverlust

`JetSystems.h` verwaltet zwei unabhängige Seiten. Ab 4,2 m verbleibender Halbspannweite oder weniger verliert der betroffene Tank 1,2 Prozentpunkte pro Sekunde zusätzlich zum normalen Verbrauch. Bei 3,6 m sinkt die Steuerwirkung um 24 Prozentpunkte pro beschädigter Seite. Bei 3 m fällt das Triebwerk aus. Resttreibstoff ermöglicht einen maximal zwölf Sekunden langen Brand mit dem vorhandenen Aufprallmaterial. Die Werte sind Spielparameter.

Die Simulation berücksichtigt den verfügbaren Schub und ein Giermoment. Das Rollmoment bleibt auf 72 % der verbliebenen Steuerwirkung begrenzt. Düse, Schubanzeige und Ton folgen dem Ausfall. WingWeb schließt die Schnittsegmente auf beiden Seiten mit einem vertieften Steg entlang des Blender-Flügelprofils. Die Bruchflächen nutzen das kalte Wrackmaterial.

## Modell und Cockpit

`Unreal/Skyfront/Content/FlightData` enthält zwei Dateien. `DefaultGame.ini` schließt den Ordner beim Verpacken als UFS ein.

| Datei | Inhalt und Abhängigkeiten |
| --- | --- |
| `NavalPaint.bin` | Außenmodell mit 24 Gruppen. `SkyJet.cpp` liest Position, Normale und V-Koordinate je Eckpunkt. Kennungen 3 und 4 steuern Querruder und Vorflügel, 5 und 6 die Landeklappen und Seitenruder. Die Scharnierachsen in `PoseLandingSurfaces` sind in Zentimetern angegeben. Die optischen Ausschläge ändern die Kräfte des Flugmodells nicht. Bei Änderungen an `naval_wing.py` auch die Drehachsen prüfen. |
| `Station.bin` | Format 0x53463333 mit neun Oberflächen und drei Baugruppen für Instrumententräger, Knüppel und Schubhebel. Der Export enthält 19 Abschnitte. `Cockpit.cpp` lädt die Geometrie. Nach Änderungen an den Displayflächen die Projektion der drei Anzeigen in `ASkyHUD` prüfen. |

Vor dem Export Unreal schließen und bearbeitete Modelle sichern. Die Skripte ersetzen die Zieldateien. Im Projektordner mit Blender im Suchpfad ausführen.

~~~sh
blender -b --factory-startup --python-exit-code 1 -P Blender/Scripts/naval_e.py
blender -b --factory-startup --python-exit-code 1 -P Blender/Scripts/naval_station.py
blender -b Blender/Aircraft/Naval_E.blend --python-exit-code 1 -P Blender/Scripts/naval_preview.py
~~~

`naval_station.py` verwendet Teile von `station.py`. Ein direkter Aufruf des älteren Skripts überschreibt die Pilotensicht mit der SF-22-Version.

## Cockpit im Betrieb

Cockpit.cpp befestigt Steuerknüppel, Schubhebel und Instrumentenlicht am Innenmodell. Die Hebel folgen den Eingaben vor der Schadensberechnung. Das untere Display liest beide Seiten aus JetSystems. Die rote Beleuchtung bleibt aktiv, solange mindestens ein Brand läuft. Die Schalter im Blender-Modell sind rein optisch.

Die rechte Anzeige zeichnet ein einmalig berechnetes Raster mit 64 × 64 Höhenproben aus Archipelago.h. Die Karte ist auf die Bahnmitte zentriert. Die positive X-Achse des Spiels zeigt nach oben, die positive Y-Achse nach rechts. Die Projektion folgt während des freien Blicks dem Display.

## Insel und Flugplätze

Archipelago.h definiert drei parallele Bahnen, zwei Orte und die Geländeanpassung. Die Längsachse der Bahnen ist X. NearestField vergleicht die Entfernung zur Bahnmitte, OnRunway prüft die tatsächlichen Abmessungen. Die zusätzlichen Bahnen teilen sich das dynamische Regenmaterial der Basis. District.inl platziert die Blender-Modelle als Instanzen mit separaten Kollisionsboxen. Die Landebahnen nutzen einzelne Mesh-Komponenten mit dem dynamischen Regenmaterial. Die Landstraßen, Ortsstraßen, Zufahrten und Bankette folgen Weltkoordinaten in Ground.ush. Bei Änderungen die Positionen in Archipelago.h, SkyJet.cpp und Ground.ush gemeinsam prüfen.

### Stadt und Flugbetriebsflächen aus Blender

Neue Modelle immer in Blender erstellen. Die bearbeitbare Sammlung liegt unter Blender/Environment/District.blend. Für eine vollständige Neuerzeugung aus dem Skript zuerst manuelle Änderungen an der Sammlung sichern. Im Projektordner mit `C:\blender.exe -b --factory-startup --python-exit-code 1 -P Blender/Scripts/district.py` die Sammlung und 32 FBX-Dateien exportieren. Bei geschlossenem Unreal mit `.\Tools\CreateDistrict.ps1 -RefreshDistrict` reimportieren. UV0 dient den Tangenten, UV1 bis UV4 tragen lineare RGB-Werte und den Oberflächentyp. Das Material M_District verwendet die eigene 4K-Maske T_SF_Works4K. Der Bodentest erfasst auch Tower, Hangar, Schwelle und Markt.

### Vegetation und Felder

[meshkit.py](Blender/Scripts/meshkit.py) stellt die gemeinsamen Blender-Funktionen für Stadt und Natur bereit. Bei geschlossenem Unreal mit `C:\blender.exe -b --factory-startup --python-exit-code 1 -P Blender/Scripts/nature.py` die Naturbibliothek und FBX-Dateien erzeugen. Das Skript überschreibt Nature.blend, daher manuelle Änderungen vorher sichern. `.\Tools\CreateDistrict.ps1 -Nature -RefreshDistrict` erzeugt M_Nature und importiert die 15 Modelle neu.

Nature.inl verteilt hierarchisch instanzierte Modelle mit festen Zufallswerten. Bäume und Felsen haben vereinfachte Trefferbereiche. Gras, Getreide und Büsche sind weich und lösen keine Treffer aus. Die 4K-Maske aus Tools/BakeStems.py erzeugt mit Pillow die feinen Halme, Helligkeitsunterschiede und Ähren auf gekreuzten Blender-Flächen. Die vierte zusätzliche UV-Ebene trägt die Biegung für eine zeitabhängige Windbewegung. Die maximale Sichtweite beträgt 88 m für Gras und 123 m für Weizen. FarmPlots.inl enthält die festen Positionen, Richtungen, halben Seitenlängen und Kulturen von 113 Parzellen. Der Lageplan entstand durch zufällige Auswahl von 36 Gruppen auf flachen, unbebauten Flächen. In jedem Viertel um die Basis liegen neun Gruppen. Nature.inl und der Bodenshader verwenden dieselben lokalen Achsen für Fahrspuren und Weizen. Nach Änderungen des Lageplans Tools/CreateDetail.ps1 -HillsOnly und Tools/BuildEditor.ps1 ausführen. Tests/Farms.cpp prüft die Verteilung sowie Abstände zu Verkehrsflächen, Bebauung und anderen Parzellen.

## Gelände und Materialien

`Archipelago.h` liefert das Höhenfeld mit 75 m Rasterweite. `GroundAt` interpoliert die Dreiecke des Geländes. Die Bahn liegt auf 0 m, der Meeresspiegel auf −22 m. Die Wassertiefe steuert die Brandung. Fichten und Tannen sind instanzierte Meshes.

Die [Shaderquellen](Assets/Materials) und [Generatoren](Tools) gehören zusammen. Nach Änderungen die erzeugten Unreal-Assets mitprüfen.

Die 20 Spielmaterialien kombinieren prozedurale Shader mit zwei linearen 4K-Maskentexturen. Jeder Farbkanal enthält eine eigene Struktur. [Ground.ush](Assets/Materials/Ground.ush) mischt fünf 4K-Farbkarten in Weltkoordinaten. Zwei passende 4K-Normalenkarten liefern das Relief für Gras und Asphalt. Die Materialgrenzen folgen der Entfernung zu den Fahrbahnrändern. Die Abmessungen der Rechtecke in Ground.ush beim Ausbau mit den Boxen in SkyJet.cpp synchron halten. Das Gelände am Flugplatz liegt 12 mm unter der Bahn und geht zum Talboden über. Vorfeld und Rollwege schließen bündig an die Bahn an. Die Schotterstreifen selbst sind optisch. Metallflächen erhalten zusätzliche Oberflächennormalen aus benachbarten Texeln. Bewegliche Teile nutzen lokale Koordinaten, animierte Effekte eigene UVs. Die separate 4K-Lackierung bleibt erhalten. Die Bildschirmauflösung lässt sich unabhängig davon einstellen.

Nach jedem Neuaufbau eines Grundmaterials abschließend bei geschlossenem Unreal **Tools/CreateDetail.ps1** ausführen. Der Schritt überspringt Materialien, die die Detailstufe bereits enthalten. Für eine Änderung an einem Profil das zugehörige Grundmaterial zuerst neu erzeugen. Die fertigen Texturen liegen als Unreal-Assets im Repository. Nur für die Rekonstruktion fehlender Masken mit Python, NumPy und Pillow **python Tools/BakeDetail.py** ausführen. Die PNGs entstehen lokal unter Builds/Detail. Die sieben Originaldateien der Bodentexturen lassen sich mit **python Tools/FetchGround.py** abrufen. Vorhandene Unreal-Texturen werden beim Import übersprungen. Für Änderungen an Ground.ush zuerst CreateSurfaces.ps1 -GroundOnly und CreateWeather.ps1 ausführen, anschließend CreateDetail.ps1 und TestVisual.ps1 -Ground -Height 2160. Der Test zeigt Bahnschulter, Abzweigung, Landstraße, Wiese, alle drei Plätze und beide Orte sowie vier Nahansichten.

| Werkzeug | Aufgabe |
| --- | --- |
| `PaintNaval.py` und `CreateLivery.ps1` | Mit Pillow die 4K-Lackierung erzeugen. Das PNG in Unreal als `/Game/Skyfront/Materials/NavalPaint` reimportieren, speichern, Materialien aktualisieren und das Außenmodell neu exportieren. |
| `CreateSurfaces.ps1` | Mit `-SeaOnly`, `-FieldOnly` oder `-HillsOnly` einzelne Bereiche aktualisieren. `-Vapour` ergänzt Kondensation. |
| `CreateExhaust.ps1` | Düsenmaterial mit den Parametern `Power` und `Boost` erstellen. |
| `CreateForest.ps1` | Fehlende FBX-Meshes aus `conifers.py` importieren und das Waldmaterial aktualisieren. Geänderte vorhandene Meshes im Editor neu importieren. |

## Wetter und Licht

WeatherModel.h berechnet Uhrzeit, Sonnenstand, Niederschlag, Seitenversatz und Böen. Weather.cpp verbindet sie mit Lichtquellen, Wolkenschicht, Höhennebel und Kamerabelichtung. Zwei mit der Kamera wandernde Volumen umschließen weltfest verteilte Tropfen. PlaceWeather bewegt sie mit Fallgeschwindigkeit und Seitenwind. Der relative Fahrtwind bestimmt Länge und Richtung der Streifen. Die Tiefenprüfung verdeckt Niederschlag hinter dem Flugzeug. Die Tropfen auf der Kanzel liegen auf einer am Flugzeug befestigten Kugelkappe. Auf der Bahn zeichnet M_SF_WetRunway nasse Zonen, niedrigere Rauheit und animierte Wellenringe. M_SF_Precip nutzt lokale UV-Koordinaten der einzelnen Flächen. Mit Tools/CreateWeather.ps1 beide Materialien neu erzeugen. SkySound.h erzeugt Regenrauschen und verzögerten Donner. Skyfront.Weather speichert Wetterlage, Startstunde und Zeitfaktor lokal.

## Menü und Ton

`FlightUI.h` zeichnet Formen und skalierbare Schrift auf dem Unreal Canvas. Das Layout verwendet 1280 × 720 als Bezugsgröße. `FlightMenu.cpp` steuert Intro, Startmenü, Hilfe, Einstellungen und Pause. `SkyAudio.cpp` speichert die sechs Optionen einschließlich Ausgabemodus und Renderfaktor unter `Skyfront.Options` in der lokalen Unreal-Konfiguration. Der Menütest überspringt das Lesen und Schreiben dieser Werte.

Der Audiothread erzeugt die Samples mit `SkySound.h` aus einer Kopie des Flugzustands. Der Startparameter `-NoSound` überspringt die Audioinitialisierung.

## Tests auswerten

Die [Testanleitung](Documentation/Projektuebergabe.md) listet die Aufrufe. `Flyby` nutzt die Flugphysik mit fester Schrittweite. `Orbit` gibt die Flugbahn vor und misst nach einer Aufwärmphase 60 Sekunden lang Spiel- und Renderthread. `SKYRENDER` beschreibt die Zeit zwischen Renderframes. Die tatsächliche Bildausgabe am Monitor ist damit nicht gemessen.

Im HUD-Test prüfen `BankEntry` bis `BankRecover` die Nickbewegung in der Steilkurve bei 50 % Empfindlichkeit. Die Messung vergleicht Nasenspitze und Heck in Bildschirmkoordinaten, normiert auf 720 Zeilen.

## Übungswaffen

Weapons.cpp verwaltet sechs Raketen, 24 wiederverwendbare Leuchtspuren und eine Drohne in Metern. Die Zielnummer verhindert, dass eine Rakete nach einem Zielwechsel einer neuen Drohne folgt. Segmente werden gegen die Kollisionszellen und das Geländedreiecksnetz geprüft. Das HUD projiziert die Schussrichtung und die Drohne getrennt. SkyAudio.cpp übergibt die Ereignisse unter der vorhandenen Audiosperre an SkySound.h. Tests/Audio.cpp prüft die vier Signale einschließlich Abklingen und stummgeschalteter Effekte.

Die sechs Schienen haben unabhängige Belegungszustände. Beim Verlust einer Spitze bleibt eine bereits gestartete Dart im Flug. Die ersten 0,1 s verlaufen ohne Zielkorrektur. Pro Rakete stehen 24 wiederverwendete Rauchflächen in Abständen von 1,25 m zur Verfügung. Impact.ush unterscheidet den hellen Abgasstrahl (Heat 6) und die durchscheinende graue Spur (Heat 5) vom Feuer der Treffer. Beim Start mischt SkySound einen kurzen mechanischen Impuls mit ansteigendem, dann zunehmend gedämpftem Rauschen. Die elfsekündige Probe wiederholt dieselbe Sequenz nach 5,5 Sekunden im Cockpit. Die UV0-Koordinaten des zylindrischen Mantels liegen in der dritten U-Kachel und aktivieren den Schriftzug. Andere Flächen behalten lokale UVs für stabile Tangenten.

## Nachbrenner am 22. Dezember 2026

Die bestehende Düsengeometrie bleibt erhalten. UV1 trägt den radialen Richtungsvektor. Der zweite Motor erhält über einen Versatz in UV0 seine eigene zeitliche Phase. Exhaust.ush zeichnet Glühringe, Helligkeitsverlauf und ein mit der Schubstufe wachsendes Muster von Verdichtungen. Der Audiosynthesizer mischt tief gefiltertes Rauschen, Druckanstieg und kurze Spitzen zum Triebwerksgeräusch. Das ist eine grafische und akustische Annäherung. Es gibt keine Strömungsberechnung.

## Helmvisier und Pilotensitz am 22. Dezember 2026

naval_station.py lädt naval_controls.py und naval_pack.py. Die drei Gruppen teilen ein lokales Koordinatensystem in Zentimetern. Drehpunkte relativ zum Auge sind (33, 0, −68) und (36, −23, −39). Das Material M_SF_Cockpit liest Position und Oberflächennummer aus zwei UV-Kanälen. Die Neigung der Kamera beträgt im Geradeausblick −5° bei 90° Sichtfeld. Im Visier verwenden Kurs, Fluglage und Waffen dieselbe logische Bildfläche. H schaltet zwischen drei Stufen, Bild auf und Bild ab regeln die Helligkeit. Die Werte werden im Abschnitt Skyfront.Options gespeichert. Die Außenkamera zeigt im Flug keine Einblendungen. Nach dem Absturz bleibt die Bedienhilfe verfügbar.

Die sechs Stationen liegen paarweise bei 6,918, 5,263 und 3,86 m seitlichem Abstand zur Mitte. Die äußeren beiden Unterflügelpaare tragen Dart, die inneren Pylone bleiben frei. Die Restspannweite entscheidet je Seite, welche Stationen noch verfügbar sind.

## Einsatzbetrieb am 23. Dezember 2026

`Operations.h` enthält den von Unreal unabhängigen Simulationskern. Koordinaten in Metern, Geschwindigkeiten in m/s und Zeit in Sekunden. Sites definiert Schwellen, Richtung, Aufsetzpunkt, Ausfahrt und Vorfeld. Type, Slots, Calls und Task bilden die Datenbasis. Das westliche Feld wird nach Westen angeflogen, damit der Endanflug im flachen Korridor bleibt. Eine Reservierung je Feld umfasst Rollweg und Bahn. Anflüge erhalten einen Zeitbonus, Rückflüge ohne Freigabe warten beim Anflugpunkt. Die Vergabe erfolgt vor den einzelnen Flugschritten. Bei einer Sperre im Endanflug wird der Platz freigegeben.

World::dispatch teilt die KI ein, World::recommend schlägt dem Spieler einen Auftrag vor. Die neun Flugzeuge nutzen unabhängige Zustände und Vorräte. Die Basis zieht bei Einsatzbeginn ein Flugzeug, Treibstoff und Waffen ab. Bei Rückkehr werden Restbestände gutgeschrieben und Reparaturen bezahlt. Transporter beladen auf Central. Ein Abwurf bringt weniger Vorrat ein und wirkt erst nach dem Aufsetzen der Last. Die Inventare verwenden vereinfachte Spielwerte.

`Operations.cpp` übersetzt die Simulation in Unreal-Komponenten, Eingaben, Karte und Funk. Die Zeitschritte der Einsatzsimulation sind im Spiel auf 40 ms begrenzt. Die KI-Flugzeuge verwenden kopierte Mesh-Abschnitte des Naval E oder das Blender-Modell Lift. Die Schüsse der KI verwenden ein eigenes Projektil pro Flugzeug und das vorhandene Dart-Modell. Spielerwaffen verwenden die bestehende Flugbahn und ein im Einsatz ausgewähltes Ziel. Die Waffenlogik im Training bleibt separat. Der Audiothread liest den kurzen Funkton aus einem unveränderlichen PCM-Puffer.
