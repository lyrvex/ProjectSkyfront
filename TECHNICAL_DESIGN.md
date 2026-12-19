# 18. Technische Softwarearchitektur

Verwende eine modulare, wartbare und erweiterbare Architektur.

Prüfe folgende Aufteilung:

| Bereich | Technologie |
|---|---|
| Flugphysik | C++ |
| Flugzeugsteuerung | C++ und Enhanced Input |
| Animationen | Animation Blueprints |
| Benutzeroberfläche | UMG |
| Gameplay-Konfiguration | Data Assets |
| Flugzeugmodelle | Blender |
| Modellautomatisierung | Python |
| Effekte | Niagara |
| Sound | MetaSounds |
| KI | C++ und geeignete UE-KI-Systeme |
| Multiplayer | Unreal Networking |
| Versionsverwaltung | Git und Git LFS |

## Vorgeschlagene Komponenten

```text
AircraftPawn
FlightPhysicsComponent
AircraftEngineComponent
AircraftControlComponent
AircraftDamageComponent
LandingGearComponent
FuelSystemComponent
CockpitInstrumentComponent
AircraftCameraComponent
AircraftAudioComponent
AircraftAnimationComponent
WeatherSubsystem
CampaignSubsystem
MissionSubsystem
FactionSubsystem
SaveGameSubsystem
```

Vermeide unnötig komplizierte Architektur am Anfang. Implementiere Komponenten erst dann, wenn sie für den aktuellen Entwicklungsstand benötigt werden.

Flugzeuge sollen möglichst über Konfigurationsdateien oder Data Assets individualisierbar sein, damit später neue Maschinen hinzugefügt werden können.

---


5 km Testfläche und Startbahn entstehen im Spielmodus per C++. Eingangskarte ist /Engine/Maps/Entry. 120 Hz feste Simulationsschritte. Eingaben für den ersten Test direkt vom PlayerController. Enhanced Input und frei belegbare Tasten später. Grafikstart über Skyfront.cmd mit lokalem Zen-Cache auf D.
Die Maus wirkt als virtueller Stick. Rechts und oben sind positiv, der Einzelachsen-Totbereich ist 6 Prozent, maximaler Radius 180 rohe Maus-Einheiten. Der HUD-Pfeil zeigt den gehaltenen Steuerbefehl. Die tatsächliche Flugrichtung kann wegen Trägheit, Geschwindigkeitsabhängigkeit und Assistenz abweichen. Keine Maustaste erforderlich. Leertaste oder mittlere Maustaste zentriert.
## Stand 0.2
Das Flugmodell hat einen vereinfachten Auftriebsverlust oberhalb 0,275 rad Anstellwinkel, begrenzte Lastvielfache und einen rollwinkelabhängigen Auftriebsvektor. Höhenhilfe und Ruderausschlag sind spielerisch abgestimmt. Die Werte sind fiktiv. Die Kamera folgt mit exponentieller Dämpfung und geschwindigkeitsabhängigem Blickwinkel.
Archipelago.h liefert in Metern das Höhenfeld für die 30 km breite Testkarte. Die Zellen sind 100 m breit und in zwei Dreiecke geteilt. GroundAt interpoliert dieselben Dreiecke. Auf der Startbahn gilt z=0. Das Wasser liegt auf -22 m. Die einfache Terrainprüfung betrachtet nur den Flugzeugmittelpunkt. Bäume sind instanzierte Platzhalter.
## 19.12.2026 · Oberflächen und Vergleichsaufnahmen
Tools/CreateSurfaces.ps1 ruft den Unreal-Python-Commandlet mit Tools/CreateSurfaces.py auf und ersetzt ausschließlich die vier generierten Materialien unter /Game/Skyfront/Materials. Quelldateien liegen in Assets/Materials/*.ush. Weltkoordinaten steuern Asphaltkörnung, Reifenabrieb, Fugen, vegetations- und höhenabhängige Flächen und die animierte Wasserfarbe. Engine-Plugin AndroidFileServer wird für diesen Befehl ausgelassen. Bei Paketierung die per LoadObject geladenen Materialien in die Cook-Liste aufnehmen.
Tools/TestVisual.ps1 misst auf zwei statischen Kamerapositionen die Zeit zwischen OnEndFrameRT-Aufrufen, jeweils 179 Intervalle nach einer Aufwärmphase. Das misst die Renderthread-Kadenz, keine Monitor-Ausgabe. Weder reale Flugmanöver noch Stottern beim ersten Laden sind damit erfasst. SkyVisual deaktiviert die Flugsteuerung über die Maus und blendet das HUD aus. Nur der Grafiktest verwendet diesen Modus.

## SF-22 v2
Im Projektordner mit C:\blender.exe -b Blender/Aircraft/SF22.blend --python-exit-code 1 -P Blender/Scripts/ghost_v2.py erzeugen. Das Skript schreibt die v2-Dateien und Ghost.inl. Der alte Exporter ist für den früheren Code bestimmt. Sieben Meshabschnitte gruppieren 3.600 Dreiecke nach Material und Fahrwerksstatus. Die Normalen pro Flächenecke erhalten harte Kanten. UV0 trägt X/Y, UV1 trägt Z in lokalen Metern für die Lackierung. Tools/CreateLivery.ps1 aktualisiert die vier Unreal-Materialien aus Assets/Materials. Danach Tools/BuildEditor.ps1 und Tools/TestVisual.ps1 nacheinander ausführen.

## Düsen und grafischer Überflug
Tools/CreateExhaust.ps1 erzeugt das additive Material. Die beiden Düsen teilen sich eine dynamische Instanz mit den Parametern Power und Boost. Ein Profil steuert die Helligkeit über den Radius der Brennkammer und die Länge der Abgasfahne. Die Geometrie hängt am Flugzeug und wirft keinen Schatten.
Tools/TestVisual.ps1 behält Runway und Coast bei. Gear ist eine dritte statische Kamera auf 1,17 m. Flyby startet über der Bahn in 110 m Höhe bei 158 m/s. Nur im Test wird pro Tick ein fester Physikschritt von 1/120 s mit Rollvorgabe und Nachbrenner ausgeführt. Die Renderzeiten stammen aus der Echtzeituhr des Renderthreads. 1499 Intervalle nach 120 Bildern Vorlauf. Das spielbare Flugmodell läuft weiterhin mit dem normalen Zeitakkumulator. Die Messung belegt weder die Monitorfrequenz noch die Leistung einer ausgelieferten Vollbildversion.

## Wald
C:\blender.exe -b --python-exit-code 1 -P Blender/Scripts/conifers.py erzeugt FBX und Blender-Datei. Tools/CreateForest.ps1 importiert fehlende Meshes in /Game/Skyfront/Forest und prüft die Höhe in Zentimetern. Vorhandene Meshes bleiben beim Materialdurchlauf erhalten. Bei Geometrieänderungen FBX erneut im Editor importieren. UV0 kodiert die Asthelligkeit und den Übergang zwischen Stamm und Nadeln. Die beiden Baumarten teilen sich das Material. Ein gemeinsamer Zufallsstrom setzt die Baumgruppen, getrennte Zufallsströme variieren Größe, Drehung und Position je Art. Pro Baum wird eine Instanz auf das gleiche Höhenfeld wie die Flugphysik gesetzt.

## Küste und Meer
Die Wasseroberfläche ist ein eigenes flaches Raster auf −22 m mit der gleichen Zellteilung und Diagonale wie das Gelände. UV0.x enthält die vorzeichenbehaftete Differenz zwischen Meeresspiegel und Geländehöhe in Metern. Flachwasser und Brandung folgen dadurch dem sichtbaren Ufer. Außerhalb der Inselkarte setzt ein Randstreifen die Wasserfläche fort. Sea.ush steuert Farbverlauf und Schaumbänder, SeaNormal.ush die bewegten Oberflächennormalen. Tools/CreateSurfaces.ps1 -SeaOnly erzeugt ausschließlich das Wassermaterial. Sea ist die fünfte Ansicht in TestVisual.ps1 mit 64 m Kameraabstand über dem Meer.

## Flugplatz
Tools/CreateSurfaces.ps1 -FieldOnly erzeugt die sechs Materialien für Bahn, Vorfeld, Markierungen, Fassaden, Tore und Leuchten. Die Hallen stehen je 90 m auseinander, die erste bei X = 200 m. Shutter.ush und Apron.ush verwenden diese Maße für Torfelder und Stellplätze. Die Giebeldreiecke liegen in einem gemeinsamen Mesh, weitere Bauteile sind nach Material instanziert. Die sechste Testkamera Hangar blickt vom Vorfeld aus auf die Hallen.

## SF-22 v3
C:\blender.exe -b Blender/Aircraft/SF22_v2.blend --python-exit-code 1 -P Blender/Scripts/ghost_v3.py erzeugt die neuen Modelle und Ghost.inl. Die Versionen 2 und 3 verwenden ghost_sections.py für die Umwandlung der Ecknormalen und die Gruppierung nach Material und Sichtbarkeit. Für Version 3 immer die erhaltene SF22_v2.blend als Eingabe nutzen. Anschließend Tools/CreateLivery.ps1, Tools/BuildEditor.ps1 und Tools/TestVisual.ps1 nacheinander ausführen. Die siebte Vergleichskamera Canopy zeigt die Kabine von schräg vorne. Die Transparenz des Visors steigt bei senkrechtem Blick auf das Glas.

## Leistungstest
Tools/TestVisual.ps1 -Height 1080 -Orbit fordert ein Fenster mit 1920 × 1080 und r.ScreenPercentage 100 an. Das Skript liest Breite und Höhe aller PNGs aus dem IHDR-Block. Nach den sieben Vergleichskameras folgt ein zeitgesteuerter Kreisflug um die Flugplatzmitte mit 1.700 m Radius, 420 m Höhe und 60 s Umlaufzeit. Der Test überspringt auf dieser Strecke das Flugmodell. Nach drei Sekunden Vorlauf misst er 60 Sekunden mit FPlatformTime, einmal im Tick und unabhängig davon am Ende der Renderframes. SKYRENDER enthält Median, p95, p99, Maximum und Anzahlen oberhalb der Zeitbudgets für 60 sowie 30 FPS. Die Aufnahme erfolgt erst nach dem Messfenster. Messwerte sind keine Aussage zur tatsächlichen Ausgabe am Monitor. Die Simulation mit fester Schrittweite bleibt über Flyby separat prüfbar.
Tools/CreateSurfaces.ps1 -HillsOnly aktualisiert das Gelände. PixelNormalWS übergibt die interpolierte Normale an den Shader, damit der Materialwechsel zwischen Fels und Gras keine einzelnen Geländedreiecke nachzeichnet.
Tools/TestVisual.ps1 -Hud -Height 1080 nutzt den regulären HUD-Zeichenpfad, Kamera und Flugphysik mit simulierten Mauseingaben. GroundHUD zeigt den Startzustand, AirHUD setzt den Jet in eine Rechtskurve mit Nachbrenner und LowHUD prüft schnelles Sinken unterhalb der Warnhöhe. Der Test läuft getrennt vom Rundflug.

## Fahrwerk
LandingGear.h berechnet den Zustand bei 120 Physikschritten je Sekunde. Die Bewegungszeit in eine Richtung beträgt zwei Sekunden. Die Aufteilung der Blender-Geometrie erfolgt einmalig je Material anhand von X für das Bugfahrwerk und Y für die beiden Hauptbeine. PoseGear dreht die Baugruppen um ihre Aufhängungen und zieht sie in der Endphase ein. Tests/LandingGear.cpp testet Bodenverriegelung, Automatik, Handbetrieb und Rückstellung. Tools/TestVisual.ps1 -Hud ergänzt die drei HUD-Bilder um GearHalf, GearUp und GearDown in einer festen Seitenansicht mit separater Zeitsteuerung.

## 19.12.2026 · Flugbahnsteuerung
Pilot.h verwendet bei 120 Hz das bisherige Modell für Boden und flache Manöver unter 26 m AGL mit weniger als 0,24 rad Flugbahnwinkel und 0,32 rad Querneigung. Sonst bestimmt der virtuelle Stick einen progressiven Sollwinkel bis ±90°. Die Geschwindigkeit entlang der Flugbahn berücksichtigt Schub, Widerstand und Schwerkraft. Unter 77 m/s nimmt die Steuerwirkung ab. Bei vollem Ausschlag sind bis 76° Querneigung möglich. Die spielerisch verstärkte Kurvenrate hängt von Tempo, Querneigung und Flugbahnwinkel ab. Die Kamera folgt gedämpft mit 90 % Querneigung und lokalem Blickversatz. Das HUD zeigt die Gesamtgeschwindigkeit. Tests/Pilot.cpp prüft beide Kurven, Senkrechtflug, Zentrieren und Start. Tools/TestVisual.ps1 -Hud prüft zusätzlich TurnHUD nach 1,5 s und VerticalHUD nach 3,5 s mit je 150 m/s Anfangsgeschwindigkeit und Nachbrenner. HUD-Szenen laufen mit einem Physikschritt pro Bild.

## 19.12.2026 · Kurven und Cockpit
PilotStep verteilt den Ziehbefehl auf den Sollwinkel der Flugbahn (cos² der Querneigung) und eine zusätzliche Drehrate (sin der Querneigung). Künstliche Stabilisierung bleibt aktiv. Das ist eine Spielhilfe mit begrenzter Drehrate und quadratischem Lastwiderstand. Die Mittellage führt zurück in den Horizontalflug.
Cockpit.cpp baut eine eigene Instrumentenkonsole und den Scheibenrahmen mit UE-Grundkörpern relativ zum Augenpunkt auf. Taste C schaltet die Außenhaut und Innengeometrie gegensinnig sichtbar. Die Kamera im Cockpit folgt der Flugzeugrotation direkt. ASkyHUD projiziert die drei Anzeigen an die Einbauposition. TestVisual.ps1 -Hud wechselt nach TurnHUD in das Cockpit und für VerticalHUD wieder zurück.

## 19.12.2026 · SF-22 v4, Instrumentenkonsole und Looping
Der Blickpunkt liegt bei (380, 0, 85) cm. station.py schreibt pro Material eine Sektion mit RGB, Anzahl der Eckpunkte und Indizes, Positionen, Ecknormalen und Dreiecksindizes als Little Endian. Cockpit.cpp liest Content/FlightData/Station.bin. Nach Änderung eines Displayfensters die Projektion in ASkyHUD mitprüfen. DefaultGame.ini nimmt FlightData ins UFS-Paket auf. Die Auslieferung im gepackten Spiel ist noch nicht geprüft.
Während L gehalten wird, gibt der Mauszeiger eine Nickrate vor. Die horizontale Geschwindigkeit darf negativ werden. atan2 und eine gewickelte Winkeldifferenz für die Kamera ermöglichen das Durchfliegen der Rückenlage. Ohne L gelten die bisherigen Flugbahnziele. Der freie Blick übernimmt die Maus bei gehaltener rechter Taste, während die gespeicherte Stickposition erhalten bleibt.
Die Rasterweite des Geländes beträgt 75 m. Fernkämme, Waldabstand zur Straße und Materialkoordinaten müssen zu Archipelago.h passen. Tools/CreateSurfaces.ps1 -HillsOnly -Vapour erzeugt die geänderten Materialien. Die Kondensation besteht aus drei transparenten Schichten pro Tragfläche mit laufendem Rauschen. Intensität aus Lastvielfachem und Tempo. Das ist eine optische Annäherung ohne Feuchtemodell.

## 19.12.2026 · Aktuelle Implementierung von Naval E und Mausflug
Die Angaben zur Taste L und zum Sitz der SF-22 sind historisch. Pilot.h berechnet die Winkelgeschwindigkeit aus Geschwindigkeit und gewünschter Beschleunigung bei einer Schrittweite von 1/120 s. RollStep begrenzt die Winkelbeschleunigung auf 128 Grad/s² und die Rollrate auf 57 Grad/s. Der volle Sollwert für die Querneigung beträgt 76°. Die Kurve baut sich über die Querbeschleunigung auf. Beim Drücken bleibt der vertikale Anteil auch bei Querneigung wirksam. Für langsame, flache Anflüge unter 26 m und den Start bleibt das bestehende Auftriebsmodell aktiv. Es gibt keinen Umschalter für Loopings. Die Anstellung der Nase wird getrennt von der Richtung der Flugbahn geglättet.
naval_e.py erzeugt NavalPaint.bin mit Kennung 0x53464e46. Pro Eckpunkt werden Position, Normale und V-Koordinate als sieben Floats gespeichert. U ergibt sich aus der Längsposition. 17 Gruppen für Rumpf, Fahrwerk und Höhenleitwerke. Die beiden Höhenleitwerke drehen um eigene Achsen, mit Ausschlag aus Nickbefehl und Rollrate. Die Haube verwendet eine vereinfachte Himmelsreflexion mit fester Sonnenrichtung passend zum Licht in SkyJet.cpp. Die Pilotenkamera liegt bei (451, 0, 149) cm. naval_station.py erzeugt die neun Gruppen der Station.bin. Die Anzeigen im Spiel werden auf die Instrumentenflächen projiziert.

## 19.12.2026 · Nickbewegung in der Steilkurve
Der Anstellwinkel in Pilot.h hängt vom vorzeichenbehafteten Nickbefehl und der Geschwindigkeit ab. Die kombinierte Last aus Kurve und Nickrate bleibt im Widerstandsmodell. Beim seitlichen Ausschlag verkleinert MouseStick.h die vertikale Totzone bis auf 1,9 %. Die Ausrichthilfe nimmt mit der Querneigung ab. Im Flug wird der Anstellwinkel nach der Rollbewegung lokal um die Flügelachse angewendet. Die Verfolgerkamera folgt der Flugbahn mit getrennter Dämpfung für Kurs und Nickwinkel. Das Cockpit und die Lageanzeige verwenden die Rumpforientierung.
Die Testsequenz BankEntry bis BankRecover simuliert bei 50 % Empfindlichkeit einen Wechsel am Rand des Steuerkreises. Die Prüfung misst die projizierte Position von Nasenspitze und Heck in Bildkoordinaten, jeweils auf 720 Zeilen normiert. Ein bloßes Verschieben der Kamera reicht zum Bestehen nicht aus. Tests/Pilot.cpp prüft beide Kurvenrichtungen, drei Ausschlagsstärken und den Übergang vom Steigen zum Sinken.

## 19.12.2026 · Freie Drehung
FlightAxes in FlightState.h transportiert die Achsen der Flugbahn mit einem normierten Quaternion. Jede Integration in Pilot.h wendet Nick- und Gierrate im mitbewegten Bezugssystem an. Die Vorwärtsrichtung bestimmt Kurs und Steigrate. Die horizontale Geschwindigkeit ist jetzt ein Betrag. Für die Loopingprüfung im HUD wird die vorzeichenbehaftete Ostkomponente eastSpeed ausgegeben.
RollStep integriert den Rollwinkel ohne Anschlag. SkyJet multipliziert Flugbahnausrichtung, Rollwinkel und lokalen Anstellwinkel in dieser Reihenfolge. Die Verfolgerkamera interpoliert die Orientierung über Quaternionen. Der Rollwinkel im Testprotokoll ist die aufgelaufene Drehung um die Flugbahn. Für die Lage zum Boden sind die transformierten Achsen maßgebend.
Die Dämpfung steigt oberhalb 200 m/s mit dem Quadrat der Geschwindigkeit. Für Wendemanöver wächst der Widerstand mit dem Quadrat der Last. Rollgeschwindigkeit und Seitenruder erhöhen den Widerstandsbeiwert. Flügelkontakt wird in Bodennähe anhand der vertikalen Projektion der Spannweite geprüft. Die Werte sind für das Spiel abgestimmt.

## 19.12.2026 · Dämpfung und Flügelmechanik
DampedStick in MouseStick.h sammelt die Mausbewegungen in Target. Advance integriert im Physikschritt mit 120 Hz eine Bewegung zum Ziel mit maximal 7,5 Radien pro Sekunde und einer Zeitkonstante von 55 ms. Der Übergang vom linearen zum exponentiellen Bereich wird innerhalb des Zeitschritts berücksichtigt. HUD und Pilot lesen Right und Up aus derselben gedämpften Position. Center setzt beide Positionen sofort zurück. Die Tastatursteuerung bleibt unverändert.
Blender/Scripts/naval_wing.py baut den feststehenden Flügel, die Querruder und Vorflügel aus denselben Profilen. NavalPaint.bin enthält nun 20 Material- und Bewegungsgruppen. Kennung 3 kennzeichnet die Querruder, 4 die Vorflügel. In SkyJet.cpp sitzt jede Seite auf ihrer eigenen schrägen Achse. Bei Änderungen der Geometrie auch die Drehpunkte und Achsen in SkyJet.cpp prüfen. Die Ausschläge visualisieren den Steuerbefehl und den Flugzustand. Die aerodynamischen Kräfte werden weiterhin zentral in Pilot.h berechnet.
