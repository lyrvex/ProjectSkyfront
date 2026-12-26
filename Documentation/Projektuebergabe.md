# Entwicklung und Tests

Zuerst den [Projektstand](../PROJECT_STATUS.md), die [nächsten Aufgaben](../NEXT_TASKS.md) und die [bekannten Probleme](../KNOWN_ISSUES.md) lesen. Für die Mitarbeit gelten die [Arbeitsregeln](../AGENTS.md).

| Frage | Dokument |
| --- | --- |
| Was soll Skyfront werden? | [Spielkonzept](../GAME_DESIGN.md) und [Roadmap](../ROADMAP.md) |
| Wo finde ich die Implementierung? | [Architektur](../TECHNICAL_DESIGN.md) und [Entscheidungen](../DECISIONS.md) |
| Woher stammen die Modelle und Materialien? | [Asset-Register](../ASSET_REGISTER.md) |
| Was hat sich geändert? | [Änderungsprotokoll](../CHANGELOG.md) |

## Erste Aufgabe am Windows-PC

1. Prüfe den Zielpfad der verwendeten Skyfront-Verknüpfung und suche den Projektordner mit `Skyfront.cmd` und `Unreal\Skyfront\Skyfront.uproject`. Der Starter führt das Spiel über Unreal Editor aus. Eine andere Kopie oder ein separat gepacktes Spiel bekommt dadurch kein Update. Sicherstellen, dass Skyfront und der zugehörige Editor geschlossen sind. Keine laufende Arbeit beenden.
2. Prüfe in diesem Ordner `git remote -v`, `git status -sb` und `git branch --show-current`. Beim offiziellen Klon `git fetch origin main` ausführen und die aktuellen `AGENTS.md`, `PROJECT_STATUS.md` und `NEXT_TASKS.md` auf `origin/main` lesen. Bei sauberem `main` mit `git merge --ff-only --no-overwrite-ignore origin/main` aktualisieren. Vergleiche `git rev-parse HEAD` und `git rev-parse origin/main`. Bei lokalen Arbeiten, eigener Historie oder fehlendem Git-Klon die bestehende Kopie behalten und den offiziellen Stand separat in einen freien Ordner klonen. Keine lokalen Dateien verwerfen.
3. Auf einem neuen PC Git for Windows, UE 5.7.4, Visual Studio 2022 mit C++ und Windows SDK prüfen. Bei abweichendem Engine-Pfad `UE_ROOT` für die Sitzung setzen. Über `.\Skyfront.cmd` aktualisieren, bauen und starten. Falls die bestehende Verknüpfung den Starter umgeht, eine neue, eindeutig benannte Verknüpfung zum richtigen `Skyfront.cmd` anlegen und das Original erhalten.
4. Überprüfe, dass das Spielmenü wirklich erscheint. Nach dem Schließen über die Verknüpfung erneut testen. Die [Testliste](../NEXT_TASKS.md) enthält manuellen Start mit der Maus, beide Bahnenden, Graslandungen und Anflughilfe. Keine Pfeiltasten zur Flugsteuerung hinzufügen. Windows-Build, Start, geprüften Commit und verbleibende Punkte im Projektstand festhalten. Keine persönlichen Pfade veröffentlichen.

## Update beim Start

`Skyfront.cmd` nutzt die mit Git for Windows gelieferte Shell für `Tools/SyncMain.sh`. Ein unveränderter offizieller Klon auf `main` holt den Stand von GitHub per HTTPS vor dem Build. Der Abgleich ist nur als Fast-Forward möglich. Offline, bei lokalen Änderungen, auf Arbeitsbranches oder ohne Git bleibt der lokale Quellstand erhalten. Bei einem fehlgeschlagenen Merge oder Build stoppt der Starter. `Skyfront.cmd --local` überspringt den Netzwerkabruf. Zum Prüfen des Abgleichs ohne Zugriff auf GitHub in Git Bash `bash Tests/SyncMain.sh` ausführen.

## Änderungen vorbereiten

Eine Aufgabe im Team abstimmen und von einem aktuellen `main` abzweigen. Vor Änderungen an Blender- und Unreal-Dateien klären, wer daran arbeitet. Änderungen samt Testnotiz als Pull Request einreichen. Git verwaltet die Binärdateien direkt.

## Simulation ohne Unreal testen

Unter Linux oder macOS im Projektordner mit Bash und einem C++17-Compiler `bash Tools/TestSim.sh` ausführen. Die Tests laufen in einem temporären Verzeichnis. Nur `Smoke.cpp` benötigt Windows und wird übersprungen. `Takeoff.cpp` prüft die manuelle Rotation beim Start. `Approach.cpp` vergleicht den Gleitpfad mit dem Geländeraster und prüft die Richtung der Hinweise. `Overrun.cpp` prüft das Überrollen beider Bahnenden, Bremsen und spätes Abheben. `FieldLanding.cpp` prüft die Schadensgrenzen auf Gras und Asphalt sowie den Wechsel des Untergrunds. Für die Anzeige und die echte Mauseingabe bleibt ein Test im Spiel erforderlich.

## Unter Windows testen

[Einrichtung und Spielstart](../README.md) · [Getestete Umgebung](../HARDWARE.md)

Unreal vor dem Build und den Tests schließen. Die folgenden Befehle im Projektordner in PowerShell einzeln ausführen. Keine parallelen Builds starten. Nur selbst gestartete Testinstanzen schließen.

| Befehl | Prüfung und Ausgabe |
| --- | --- |
| `.\Tools\BuildEditor.ps1` | Kompiliert SkyfrontEditor für Win64. |
| `.\Tools\TestFlight.ps1` | Ohne Grafik beide Bahnenden mit Bremsen und spätem Ziehen, Gras mit 3 und 5 m/s, Asphalt mit 5 m/s sowie den bisherigen Start mit Landung prüfen. In `Builds/skytest.log` müssen die sieben `SKYSURFACE`-Fälle 0 bis 6 mit `pass=1` und danach `SKYTEST landed=1` stehen. |
| `.\Tools\TestImpact.ps1` | Sechs Kollisionsproben, zwei Treffer am selben Flügel, Bauchlandung, Hangartreffer, freie Kamera mit Fokus auf das Wrack, Neustart und steiler Aufprall auf die Bahn. Feuer, Rauch und das ausgebrannte Wrack in den Bildern unter `Builds/Impact` auch visuell prüfen. |
| `.\Tools\TestMenu.ps1` | Prüft die Menüfolge einschließlich Einstellungen, beider Anflüge und Rückkehr zur Bahn. Elf Bilder unter `Builds/Menu`. |
| `.\Tools\TestAudio.ps1` | Erzeugt in der Developer PowerShell von Visual Studio eine 23-sekündige Hörprobe unter `Builds/Skyfront-Audio.wav`. |
| `.\Tools\TestVisual.ps1` | Sieben Außenansichten in 1280 × 720. Bilder und Messdaten unter `Builds/Visual`. |
| `.\Tools\TestVisual.ps1 -Hud -Height 1080` | 20 Szenen mit simulierten Eingaben, Cockpit, Fluglage, Warnungen und Fahrwerk sowie drei Heckansichten für Landeklappen und Seitenruder. |
| `.\Tools\TestVisual.ps1 -Orbit -Height 1080` | 60 Sekunden auf einer vorgegebenen Kreisbahn. Getrennt vom HUD-Test ausführen. |

Für eine Roll- oder Kurvensequenz `-RollMovie` oder `-BankMovie` einzeln an `TestVisual.ps1` übergeben. Jeder Lauf erzeugt 180 Bilder im entsprechenden Unterordner von `Builds`. Mit dem Startparameter `-SkyQuickStart` überspringt Unreal Intro und Menü.

## Stand wiederherstellen

Mit `git log --oneline` den gewünschten Commit suchen. In einem freien Ordner mit `git worktree add --detach ..\SkyfrontRestore <Commit-ID>` auschecken und dort neu kompilieren. Die laufende Arbeitskopie bleibt erhalten. Externe Sicherungen getrennt aufbewahren.
