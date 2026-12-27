# Project Skyfront · 0.3

**27.12.2026** · Windows startet über **Skyfront.cmd** direkt ins Menü, wenn das geprüfte Spielpaket bereitsteht. **Skyfront-Performance.cmd** reduziert bei Bedarf die interne 3D-Auflösung sowie Schatten- und Wolkendetails für diese Sitzung. Im Hangar öffnet **F8** die [große Startplatzkarte](Documentation/Flughandbuch.md).

**27.12.2026** · [Hangar, Außenlasten und Trägerbetrieb](Documentation/Flughandbuch.md) sowie [Prüfstand der sechs Bereiche](PROJECT_STATUS.md).

**26.12.2026** · Skyfront.cmd startet die kombinierte lokale Version. M wechselt im Menü den Flugmodus und öffnet im Cockpit die Einsatzkarte. F2 öffnet das Wetter, F3 den [Hangar](Documentation/Flughandbuch.md). Die optionale Cockpitvariante und die lokale Installation sind im [technischen Aufbau](TECHNICAL_DESIGN.md) beschrieben.


Fliege den **Naval E** über ein 80 × 80 km großes Fluggebiet. Starte auf der 2,5 km langen Basisbahn, überfliege die beiden Orte und lande auf einem der [neun Flugplätze](Documentation/Flughandbuch.md#neun-flugplätze-und-die-flussregion). F8 zeigt die Flussregion. Die archivierten Menübilder stammen von früheren Builds.

[Mac-Entwicklerpaket und Hörprobe](https://github.com/lyrvex/ProjectSkyfront/releases/tag/v0.3-dev) · [Flughandbuch](Documentation/Flughandbuch.md) · [Projektstand](PROJECT_STATUS.md)

![Naval E auf der Startbahn im Skyfront-Hauptmenü](Documentation/StartMenu.png)

Auf `main` sind bereits [Kollisionen mit Hangars, Tower und Bäumen](Documentation/Flughandbuch.md#hindernisse) eingebaut. Die DMG für 0.3 enthält diesen Schritt noch nicht.

## Spiel starten

Skyfront ist ein **Flugprototyp für Unreal Engine 5.7.4**. Das Repository enthält Quellcode und Spieldaten. Für den ersten Start musst du das Spiel kompilieren.

~~~sh
git clone https://github.com/lyrvex/ProjectSkyfront.git
cd ProjectSkyfront
~~~

### Windows

1. Installiere Unreal Engine 5.7.4, Visual Studio 2022 mit C++-Buildtools und das Windows SDK. Die Skripte erwarten Unreal unter `D:\GameDev\UnrealEngine\UE_5.7`.
2. Führe im Projektordner in PowerShell `.\Tools\BuildEditor.ps1` aus. Wiederhole den Build nach Änderungen am C++-Code.
3. Für den Schnellstart einmal im Projektordner in PowerShell `.\Tools\BuildGame.ps1` ausführen. Nach Änderungen am Spiel das Paket erneut bauen. Die Vorbereitung der Shader kann mehrere Minuten dauern.
4. Doppelklicke auf **Skyfront.cmd**. Bei fehlendem oder veraltetem Paket verwendet der Starter den bisherigen Unreal-Spielmodus. Mit `Skyfront.cmd -Intro` bleibt die Kamerafahrt verfügbar. Wähle im Hauptmenü oder in der Pause **Einstellungen** für Fenstergröße, randloses Vollbild und die [3D-Auflösung](Documentation/Flughandbuch.md).

### macOS · noch in Erprobung

Richte Unreal Engine 5.7.4 und Xcode ein. Öffne Xcode einmal. Doppelklicke dann im beschreibbaren Projektordner auf **Skyfront.command**. Das Terminal zeigt den Build an. Für die DMG gilt die [Mac-Anleitung](Documentation/Mac-Start.txt).

Fehlt das Ausführungsrecht, hilft `chmod +x Skyfront.command`. Bei einem eigenen Engine-Pfad starte das Spiel zum Beispiel mit `UE_ROOT="/Volumes/Spiele/Epic Games/UE_5.7" ./Skyfront.command`.

## Erster Flug

1. Überspringe das Intro mit **Enter** und wähle **Flug starten**.
2. Halte **W** bis zum vollen Schub. Bewege ab **270 km/h** die Maus nach oben. Sobald der Jet steigt, zentriere mit der **Leertaste**.
3. Rolle mit **A/D** in eine leichte Schräglage, lass die Taste los und ziehe die Maus für die Kurve nach oben.
4. Richte dich zur Landung entlang der Bahn aus. Nimm mit **S** Schub zurück und halte nach dem Aufsetzen **B** zum Bremsen.

**M** öffnet im Cockpit die [Einsatzkarte](Documentation/Flughandbuch.md#einsatzkarte-und-funk). Mit **1–8** auswählen und mit **Enter** annehmen. **V** öffnet den Funk. **R** setzt den Einsatz zurück.

Im freien Training erzeugt **T** eine Übungsdrohne. **Linke Maustaste** feuert die Bordkanone, **F** startet eine der sechs Raketen an den Flügelspitzen und unter den Tragflächen. [Waffentraining](Documentation/Flughandbuch.md#waffentraining)

Der Flug beginnt im Cockpit. **H** wechselt zwischen vollem, reduziertem und ausgeschaltetem Visier. **Bild auf / Bild ab** regeln die Helligkeit. **C** wechselt zur Außenansicht ohne Fluganzeigen, **Esc** pausiert den Flug und **R** setzt den Jet zurück. Die **Einstellungen** findest du im Hauptmenü und in der Pause. Nach einem Absturz kannst du die [freie Kamera](Documentation/Flughandbuch.md#hindernisse) mit Maus, WASD und Q/E steuern. Die Leertaste richtet den Blick auf das Wrack.

[Bekannte Probleme](KNOWN_ISSUES.md) · [Entwicklung und Tests](Documentation/Projektuebergabe.md) · [Spielkonzept](GAME_DESIGN.md)
