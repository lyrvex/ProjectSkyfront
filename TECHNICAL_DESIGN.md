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
