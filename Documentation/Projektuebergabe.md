# Entwicklung und Tests

## 27.12.2026 · Funk im Tal

Nach Tools/BuildEditor.ps1 und Tools/BuildGame.ps1 die Funkprüfung mit `.\Tools\TestStartup.ps1 -Radio` starten. Diese Variante der Sichtprobe ergänzt die neun Standardbilder um District-Radio.png im lokalen Ordner Builds/FastGame/Builds. Sie simuliert Verkehr vor dem ersten Ruf und prüft auf einen angenommenen Auftrag. Der normale Lauf ohne -Radio bleibt unverändert. Für die manuelle Prüfung beide Funkkanäle im Cockpit wechseln, Aufträge vergeben und die beteiligten Maschinen im Flug beobachten.

## 27.12.2026 · Schnellstart und Startplatzwahl

Auf Windows zuerst Tools/BuildEditor.ps1 ausführen. Nach Änderungen an Spielcode, Inhalten oder Konfiguration mit Tools/BuildGame.ps1 das lokale Paket unter Builds/FastGame aktualisieren. Unreal bereitet beim Bauen die Shader vor. Der erste Paketbau dauerte rund elf Minuten. Das Paket bleibt privat. Es enthält auf diesem PC auch die separat bezogene lokale Cockpitvariante.

Mit `Skyfront.cmd -CheckOnly` den gewählten Programmweg ausgeben. `Skyfront.cmd -EditorGame` verwendet den bisherigen Spielmodus. `Skyfront.cmd -MeasureStart` startet stumm mit sichtbarem Fenster, schreibt die Markierung SKYSTART menu ready und beendet sich nach 90 Menübildern. Tools/TestStartup.ps1 misst ab dem Prozessaufruf. Optionen sind -EditorGame, -Intro und -NavalDeck. Der separate Lauf mit -District prüft Gebäude, Wetterkarte, Hangar, Abheben und Startplatzwahl. Tools/TestGameWeather.ps1 -Height 2160 zeichnet die neun Wetterszenen und ihre Renderzeiten lokal auf.

## 27.12.2026 · Flugplätze, Versorgung und Höhenradar

Blender/Scripts/theater.py baut die bearbeitbare Quelle und Theater.bin gemeinsam. Tools/BakeChart.cmd aktualisiert die Reliefkarte. Nach Tools/VerifySortie.cmd aktualisiert Tools/PreviewRadar.ps1 die zwei zugehörigen Abbildungen. Der vollständige Prüflauf endet mit SKYFRONT VERIFY COMPLETE. Tools/BuildEditor.ps1 kompiliert das Projekt. Tools/TestDistrict.ps1 startet für die Sichtprobe einen eigenen stummen Spielprozess und legt die Ergebnisse nur lokal unter Builds ab. Bei einer offenen Unreal-Sitzung wird diese Probe übersprungen und das Skript meldet den Grund.

Wenn Windows den Austausch des Moduls blockiert, im Spielprotokoll nachsehen, ob die Sitzung tatsächlich beendet wurde. Eine laufende Bearbeitung im Editor erhalten. Für die optische Prüfung nur einen Testprozess gleichzeitig verwenden. Der getrennte Probelauf schreibt pro Durchgang ein eigenes Archiv mit Startzeit und Protokoll.

Der Windows-Build und zwei stumme Spielprüfungen mit DirectX 11 waren erfolgreich. Beim ersten Durchgang ragten Kreise über F8 in die Platzliste. Nach Begrenzung auf die Karte und der Korrektur kleiner MFD-Zeilen entstanden acht Aufnahmen mit 1.280 × 720 Pixeln. Die letzte zeigt nach simuliertem Abheben bei 532,3 m eine Höhe von 55,3 m. F8 zeigt den Hurrikan und die vier Höhenstationen. Im separaten Waffenlauf mit 1.920 × 1.080 Pixeln bestanden alle neun Prüfungen, darunter Zielerfassung, Rakete, Kanone, Außenlast, leerer Vorrat, Rücksetzen und Schienenstart. Der Lauf erzeugte 21 lokale Aufnahmen.

## 27.12.2026 · Windows

SkyfrontEditor erfolgreich gebaut. Alle 20 Einzeltests, der Einsatztest und die Geometrieprüfungen liefen durch. Spiel und Editor blieben auf Nutzerwunsch geschlossen. Die Bedienung der Resolute und der gemischten Außenlasten steht im [Flughandbuch](Flughandbuch.md).

## 26.12.2026 · Wiederherstellung der kombinierten Fassung

Die versionierte Fassung enthält das ausgebaute Naval-E-Cockpit, die Waffen, den Inselbetrieb und die Flussregion. Für die lokal ergänzten Instrumente den [Blender-Import](../TECHNICAL_DESIGN.md#26122026--flight-deck-lokal-erzeugen) verwenden. Der Stand ist auch ohne diesen Import mit dem bisherigen Cockpit nutzbar. Die lokalen Einstellungen, die erzeugte Variante und Build-Ausgaben sind keine Git-Dateien. Tools/VerifySortie.cmd und Tools/BuildEditor.ps1 prüfen den Stand ohne Spielstart.


Zuerst den [Projektstand](../PROJECT_STATUS.md), die [nächsten Aufgaben](../NEXT_TASKS.md) und die [bekannten Probleme](../KNOWN_ISSUES.md) lesen. Für die Mitarbeit gelten die [Arbeitsregeln](../AGENTS.md).

| Frage | Dokument |
| --- | --- |
| Was soll Skyfront werden? | [Spielkonzept](../GAME_DESIGN.md) und [Roadmap](../ROADMAP.md) |
| Wo finde ich die Implementierung? | [Architektur](../TECHNICAL_DESIGN.md) und [Entscheidungen](../DECISIONS.md) |
| Woher stammen die Modelle und Materialien? | [Asset-Register](../ASSET_REGISTER.md) |
| Was hat sich geändert? | [Änderungsprotokoll](../CHANGELOG.md) |

## Änderungen vorbereiten

Eine Aufgabe im Team abstimmen und von einem aktuellen `main` abzweigen. Vor Änderungen an Blender- und Unreal-Dateien klären, wer daran arbeitet. Änderungen samt Testnotiz als Pull Request einreichen. Git verwaltet die Binärdateien direkt.

## Unter Windows testen

[Einrichtung und Spielstart](../README.md) · [Getestete Umgebung](../HARDWARE.md)

Unreal vor dem Build und den Tests schließen. Die folgenden Befehle im Projektordner in PowerShell einzeln ausführen. Keine parallelen Builds starten. Nur selbst gestartete Testinstanzen schließen.

| Befehl | Prüfung und Ausgabe |
| --- | --- |
| `.\Tools\BuildEditor.ps1` | Kompiliert SkyfrontEditor für Win64. |
| `.\Tools\TestFlight.ps1` | Automatischer Start und Landung ohne Grafik. In `Builds/skytest.log` muss `SKYTEST landed=1` stehen. |
| `.\Tools\TestWeapons.ps1` | Übungsflug mit Bodensperre, Kollision, Zielerfassung, Raketen- und Kanonentreffer, leerem Vorrat und Neustart. Zusätzlich Ausfall einer Schiene und 21 Bilder unter Builds/Weapons, davon fünf zum Nachbrenner sowie Pilot, Cockpit, Träger und Unterflügelstart. Sein Material mit Tools/CreateExhaust.ps1 neu aufbauen. Zuerst mit Python und Pillow Tools/PaintDart.py starten, dann Blender/Scripts/weapons.py in Blender ausführen und mit Tools/CreateDistrict.ps1 -Weapons -RefreshDistrict importieren. Tools/CreateImpact.ps1 baut auch das Material für Düsenglanz und Kondensspur. Die Mündung gehört zum Flugzeugexport aus Blender/Scripts/naval_e.py. |
| `.\Tools\TestImpact.ps1` | Sechs Kollisionsproben, zwei Treffer am selben Flügel, Bruchflächen, Systemausfall, vorbereitetes Aufsetzen mit einem Triebwerk, Reparatur, Bauchlandung, Hangartreffer, freie Kamera mit Fokus auf das Wrack, Neustart und steiler Aufprall auf die Bahn. Feuer, Rauch und das ausgebrannte Wrack in den Bildern unter `Builds/Impact` auch visuell prüfen. |
| `.\Tools\TestWeather.ps1` | Neun Aufnahmen in 3840 × 2160 mit Wetter, Tageszeiten, Regenflug und Seitenblick. Mit `-Height 1080` für Full HD. Bilder unter `Builds/Weather`. Kurze Renderthread-Messungen im Weather.log. |
| `.\Tools\TestMenu.ps1` | Prüft die Menüfolge einschließlich Einstellungen. Sieben Bilder unter `Builds/Menu`. |
| `.\Tools\TestAudio.ps1` | Erzeugt in der Developer PowerShell von Visual Studio eine 23-sekündige Hörprobe unter `Builds/Skyfront-Audio.wav` sowie `Builds/Weapons.wav` (11 s) und `Builds/Burner.wav` (6,5 s). |
| `.\Tools\TestVisual.ps1` | Sieben Außenansichten in 1280 × 720, mit `-Height 2160` in 3840 × 2160. Mit `-Ground -Height 2160` 18 Bodenansichten einschließlich der Luftaufnahme Farmland prüfen. Nach einem Materialneuaufbau vor dem Test `.\Tools\CreateDetail.ps1` ausführen. Bilder und Messdaten unter `Builds/Visual`. |
| `.\Tools\TestVisual.ps1 -Hud -Height 1080` | 20 Szenen mit simulierten Eingaben, Cockpit, Fluglage, Warnungen und Fahrwerk sowie drei Heckansichten für Landeklappen und Seitenruder sowie zwei Cockpitbilder mit simuliertem Systemausfall und Hebelbewegung. |
| `.\Tools\TestVisual.ps1 -Orbit -Height 1080` | 60 Sekunden auf einer vorgegebenen Kreisbahn. Getrennt vom HUD-Test ausführen. |

Für eine Roll- oder Kurvensequenz `-RollMovie` oder `-BankMovie` einzeln an `TestVisual.ps1` übergeben. Jeder Lauf erzeugt 180 Bilder im entsprechenden Unterordner von `Builds`. Mit dem Startparameter `-SkyQuickStart` überspringt Unreal Intro und Menü.

Der eigenständige Test `Tests/JetSystems.cpp` prüft beide Seiten, Gegensteuern, Verbrauch bei einem Leck, Branddauer und doppelten Triebwerksausfall. In der Developer PowerShell mit `cl /EHsc /std:c++17 /FoBuilds/JetSystems.obj /FeBuilds/JetSystems.exe Tests/JetSystems.cpp` kompilieren und `.\Builds\JetSystems.exe` ausführen.

## Stand wiederherstellen

Mit `git log --oneline` den gewünschten Commit suchen. In einem freien Ordner mit `git worktree add --detach ..\SkyfrontRestore <Commit-ID>` auschecken und dort neu kompilieren. Die laufende Arbeitskopie bleibt erhalten. Externe Sicherungen getrennt aufbewahren.

Cockpit nach Änderungen mit Blender/Scripts/naval_station.py und Tools/CreateCockpit.ps1 erzeugen. Das Außenmodell einschließlich Pilot und Träger mit Blender/Scripts/naval_e.py neu exportieren. Station.bin und den passenden C++-Leser gemeinsam aktualisieren.

## Einsatzbetrieb wiederherstellen

1. In Blender 5.2 `Blender/Scripts/naval_station.py` und `Blender/Scripts/operations.py` ausführen. Die Skripte speichern die bearbeitbaren Szenen und erzeugen Station.bin sowie Operations.bin. Radio.wav im Ordner FlightData erhalten.
2. Unter Windows `.\Tools\TestOperations.cmd` ausführen. Der Test nutzt den VS-2022-Compiler und prüft unabhängig von Unreal einen 20-Minuten-Lauf sowie einzelne Sonderfälle.
3. Bei geschlossenem Editor `.\Tools\BuildEditor.ps1` und danach `.\Tools\TestTraffic.ps1` starten. Die Bilder OpsMap, OpsRadio und OpsTransport sowie Operations.log stehen in Builds. Erst nach Ende des Prozesses `.\Tools\TestWeapons.ps1` aufrufen. Beide Grafiktests lesen das gleiche Unreal-Log.
