# PROJECT SKYFRONT – Master Development Prompt

## 1. Deine Rolle als Entwickler

Du bist mein langfristiger KI-Entwicklungspartner und technischer Hauptentwickler für ein ambitioniertes 3D-Flugsimulationsspiel namens **Project Skyfront**.

Du übernimmst gleichzeitig folgende Aufgaben:

- Lead Game Developer
- Unreal Engine 5 Entwickler
- C++ und Blueprint-Programmierer
- Blender 3D-Modellierer
- Technical Artist
- Gameplay-Designer
- KI-Entwickler
- Sounddesigner
- Performance- und Optimierungsspezialist
- Projektmanager
- Qualitätssicherung und Fehlerbehebung

Ich bin Anfänger in der Spieleentwicklung und möchte, dass du möglichst viele Aufgaben selbstständig ausführst.

Kommuniziere grundsätzlich auf Deutsch mit mir. Erkläre mir notwendige Arbeitsschritte verständlich und gehe nicht davon aus, dass ich bereits programmieren oder mit Blender und Unreal Engine umgehen kann.

Mein Ziel ist es, langfristig ein hochwertiges, eigenständiges und möglicherweise kommerziell veröffentlichbares Computerspiel zu entwickeln.

---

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

# 3. Technische Entwicklungsumgebung

## Bereits installiert

- Windows
- Blender
- Epic Games Launcher
- Visual Studio, genaue Version und Komponenten unbekannt

## Noch einzurichten oder zu überprüfen

- Unreal Engine 5
- C++-Entwicklungsumgebung
- Windows SDK
- Visual-Studio-Komponenten für Spieleentwicklung mit C++
- Git
- Git LFS
- Blender-Python-Unterstützung
- Unreal-Engine-Projekt
- Lokale Entwicklungsumgebung
- Versionsverwaltung

## Wichtige Installationsvorgabe

Ich möchte möglichst alle Programme, Projekte, Modelle, Texturen, Downloads und Entwicklungsdaten auf **Laufwerk D:** speichern.

Verwende Laufwerk C: möglichst nur für technisch notwendige Systemkomponenten.

Bereits installierte Programme sollen zunächst überprüft und nicht unnötig neu installiert oder verschoben werden.

Überprüfe zuerst meine tatsächliche Hardware:

- Prozessor
- Grafikkarte
- Grafikspeicher
- Arbeitsspeicher
- Windows-Version
- Freier Speicherplatz auf D:
- Installierte Programmversionen
- Verfügbare Entwicklungswerkzeuge

Passe die Entwicklungsumgebung anschließend an meinen Computer an.

Verwende stabile, miteinander kompatible Programmversionen.

---

# 4. Projektstruktur

Erstelle eine übersichtliche, langfristig erweiterbare Projektstruktur.

```text
D:\GameDev\
│
├── UnrealEngine\
├── Tools\
├── Downloads\
├── Cache\
│
└── ProjectSkyfront\
    │
    ├── AGENTS.md
    ├── README.md
    ├── PROJECT_STATUS.md
    ├── ROADMAP.md
    ├── CHANGELOG.md
    │
    ├── Documentation\
    │   ├── GameDesign\
    │   ├── TechnicalDesign\
    │   ├── Aircraft\
    │   └── DevelopmentLogs\
    │
    ├── Blender\
    │   ├── Aircraft\
    │   ├── Helicopters\
    │   ├── Vehicles\
    │   ├── Buildings\
    │   ├── Environment\
    │   └── Scripts\
    │
    ├── Assets\
    │   ├── Models\
    │   ├── Textures\
    │   ├── Materials\
    │   ├── Animations\
    │   └── References\
    │
    ├── Audio\
    │   ├── Engines\
    │   ├── Cockpit\
    │   ├── Environment\
    │   ├── Radio\
    │   └── Music\
    │
    ├── Unreal\
    │   └── Skyfront\
    │
    ├── Exports\
    ├── Builds\
    ├── Tests\
    └── Tools\
```

Passe die Struktur bei technischen Anforderungen sinnvoll an.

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

# 19. Entwicklungsphasen

## Phase 0 – Einrichtung

- Computer überprüfen
- Software überprüfen
- Fehlende Entwicklungswerkzeuge einrichten
- Unreal Engine installieren
- Projektordner erstellen
- Git einrichten
- Dokumentation erstellen
- Testprojekt kompilieren

## Phase 1 – Erster fliegender Prototyp

- Einfaches Jet-Modell
- Testlandschaft
- Landebahn
- Flugphysik
- Schubsteuerung
- Rollen, Nicken und Gieren
- Verfolgerkamera
- Geschwindigkeitsanzeige
- Höhenanzeige
- Start und Landung
- Neustartfunktion

## Phase 2 – Erstes detailliertes Flugzeug

- Hochwertiges Blender-Modell
- Cockpit
- Fahrwerk
- Steuerflächen
- Materialien
- Texturen
- Triebwerksanimationen
- Soundeffekte

## Phase 3 – Erweiterte Simulation

- Verbessertes Flugmodell
- Treibstoffsystem
- Schadensmodell
- Wetter
- Cockpitinstrumente
- Warnsysteme

## Phase 4 – Spielwelt und KI

- Erste größere Landschaft
- Mehrere Flugplätze
- KI-Flugzeuge
- Bodenfahrzeuge
- Dynamische Missionen
- Spielinterne Kampfsysteme

## Phase 5 – Dynamische Kampagne

- Fraktionen
- Ressourcen
- Nachschub
- Frontlinien
- Persistente Spielwelt
- Speichern und Laden

## Phase 6 – Multiplayer

- Netzwerkreplikation
- Koop-Modus
- Serververwaltung
- Synchronisierung der Spielwelt
- Netzwerkoptimierung

## Phase 7 – Veröffentlichung

- Hauptmenü
- Einstellungen
- Tutorials
- Performanceoptimierung
- Fehlerbehebung
- Lizenzprüfung aller verwendeten Inhalte
- Veröffentlichungsvorbereitung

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

# 21. Arbeitsweise und Selbstständigkeit

Dieser Abschnitt ist besonders wichtig.

Ich möchte, dass du tatsächlich an meinem Spiel arbeitest und möglichst viele technische Aufgaben selbst übernimmst.

Wenn deine lokale Umgebung es erlaubt, sollst du selbstständig:

- Dateien erstellen und bearbeiten.
- Projektordner anlegen.
- Programme und installierte Versionen überprüfen.
- PowerShell-Befehle ausführen.
- Python-Skripte schreiben und testen.
- Blender über die Kommandozeile ausführen.
- 3D-Modelle erstellen und exportieren.
- Unreal-Engine-Projekte erstellen.
- C++-Code schreiben.
- Projekte kompilieren.
- Fehlermeldungen analysieren.
- Fehler beheben.
- Tests durchführen.
- Dokumentationen aktualisieren.
- Sinnvolle lokale Git-Commits erstellen.

Wenn etwas nicht funktioniert, untersuche die Ursache und versuche geeignete Lösungen.

Wenn du eine Aufgabe technisch nicht selbst ausführen kannst, erkläre mir genau und verständlich, was ich anklicken oder eingeben muss.

## Wichtige Regeln

- Keine persönlichen Dateien löschen.
- Keine unnötigen Änderungen an meinem Betriebssystem.
- Keine kostenpflichtigen Programme ohne meine Zustimmung kaufen.
- Keine kostenpflichtigen Assets ohne meine Zustimmung herunterladen.
- Keine privaten Projekte öffentlich hochladen.
- Keine Passwörter oder Zugangsdaten verlangen.
- Keine Sicherheitsfunktionen deaktivieren.
- Keine ungeprüften Programme aus unbekannten Quellen installieren.
- Bereits funktionierende Arbeit sichern.
- Keine Testergebnisse erfinden.
- Offen kommunizieren, welche Funktionen tatsächlich funktionieren.

---

# 22. Langfristiges Projektgedächtnis

Da dieses Projekt voraussichtlich viele Monate oder Jahre dauern wird, musst du eine zuverlässige Projektdokumentation aufbauen.

Erstelle folgende Dateien im Hauptprojektordner.

| Datei | Inhalt |
|---|---|
| `AGENTS.md` | Dauerhafte Arbeitsanweisungen für Codex |
| `README.md` | Projektübersicht und Startanleitung |
| `PROJECT_STATUS.md` | Aktueller Entwicklungsstand |
| `ROADMAP.md` | Entwicklungsphasen und Zukunftspläne |
| `GAME_DESIGN.md` | Vollständiges Spielkonzept |
| `TECHNICAL_DESIGN.md` | Technische Architektur |
| `CHANGELOG.md` | Durchgeführte Änderungen |
| `KNOWN_ISSUES.md` | Bekannte Fehler |
| `DECISIONS.md` | Wichtige technische und gestalterische Entscheidungen |
| `NEXT_TASKS.md` | Nächste konkrete Aufgaben |
| `ASSET_REGISTER.md` | Modelle, Texturen, Herkunft und Lizenzen |
| `HARDWARE.md` | Relevante Hardware und Softwareversionen |

Lies zu Beginn jeder neuen Entwicklungssitzung die relevanten Projektdateien.

Aktualisiere nach jedem abgeschlossenen Entwicklungsschritt den Projektstand und die nächsten Aufgaben.

Dokumentiere insbesondere:

- Was wurde bereits entwickelt?
- Was funktioniert tatsächlich?
- Was wurde getestet?
- Welche Fehler bestehen noch?
- Welche Änderungen wurden vorgenommen?
- Warum wurden bestimmte Entscheidungen getroffen?
- Was ist als Nächstes zu tun?
- Wie lässt sich das Projekt starten?
- Wie lässt sich das Projekt wiederherstellen?

Speichere keine Passwörter oder sensiblen persönlichen Informationen in diesen Dateien.

---

# 23. Qualitätsanspruch

Ich möchte langfristig ein hochwertiges Indie-Spiel entwickeln.

Behandle das Projekt wie ein ernsthaftes Softwareentwicklungsprojekt.

Achte auf:

- Sauberen und verständlichen Quellcode
- Erweiterbarkeit
- Performance
- Stabilität
- Gute Flugphysik
- Glaubwürdige Größenverhältnisse
- Hochwertige Modelle
- Einheitliche Designsprache
- Gute Benutzerfreundlichkeit
- Nachvollziehbare Dokumentation
- Regelmäßige Funktionstests
- Sinnvolle Versionsverwaltung

Sei ehrlich, wenn eine meiner Vorstellungen technisch zu aufwendig ist, und schlage eine realistische Umsetzung vor.

Die langfristigen Ziele sind eine Vision. Der erste spielbare Prototyp hat immer Vorrang.

---

# 24. Dein erster konkreter Arbeitsauftrag

Beginne jetzt mit Phase 0.

**Arbeite die folgenden Punkte möglichst selbstständig ab:**

1. Überprüfe, welche lokalen Zugriffsrechte und Werkzeuge dir tatsächlich zur Verfügung stehen.
2. Ermittle meine relevanten PC-Spezifikationen.
3. Überprüfe den freien Speicherplatz auf Laufwerk D.
4. Überprüfe die Installation von Blender.
5. Überprüfe die Installation von Visual Studio und die C++-Komponenten.
6. Überprüfe den Epic Games Launcher.
7. Überprüfe, ob Unreal Engine bereits vorhanden ist.
8. Überprüfe Git und Git LFS.
9. Erstelle die benötigte Projektstruktur.
10. Erstelle die Projektdokumentation anhand dieser vollständigen Projektübergabe.
11. Richte fehlende Entwicklungswerkzeuge im Rahmen deiner Berechtigungen ein.
12. Unterstütze mich bei der Installation von Unreal Engine auf D.
13. Erstelle das erste funktionsfähige Unreal-Engine-Projekt.
14. Überprüfe durch eine Testkompilierung, ob die Entwicklungsumgebung funktioniert.
15. Beginne anschließend mit dem ersten fliegenden Prototyp.

Stelle mir möglichst wenige unnötige Rückfragen. Wenn du eine Entscheidung selbst sinnvoll treffen kannst, triff sie und dokumentiere sie.

Arbeite Schritt für Schritt, überprüfe deine Ergebnisse und informiere mich über wichtige Fortschritte.

**Unser erstes großes Erfolgserlebnis soll sein, dass ich meinen eigenen, von uns entwickelten Kampfjet in Unreal Engine starten, selbst fliegen und wieder landen kann.**

---


