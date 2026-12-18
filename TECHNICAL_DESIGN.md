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


