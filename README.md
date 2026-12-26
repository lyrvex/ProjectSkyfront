# Project Skyfront · 0.3

Fliege den **Naval E** über eine 30 × 30 km große Inselgruppe. Starte auf der 2,5 km langen Bahn, wechsle ins Cockpit und versuche, auf derselben Bahn wieder zu landen.

[Mac-Entwicklerpaket und Hörprobe](https://github.com/lyrvex/ProjectSkyfront/releases/tag/v0.3-dev) · [Flughandbuch](Documentation/Flughandbuch.md) · [Projektstand](PROJECT_STATUS.md)

![Entwurf des neuen Skyfront-Menüs](Documentation/MenuPreview.png)

*Menüvorschau mit dem Naval E aus dem Projekt. Modell und Beispielumgebung wurden in Blender gerendert. Die Oberfläche stammt aus dem Menücode mit Ersatzschrift. Der Unreal-Bildtest steht noch aus.*

Ziehe im Hauptmenü mit der linken Maustaste über den Jet, um ihn von allen Seiten anzusehen. Drehe das Mausrad zum Zoomen und drücke es zum Zurücksetzen. Unten rechts startest du den Flug. Mit **M** oder einem Klick auf **Freier Flug** unten links wählst du das [Landetraining](Documentation/Flughandbuch.md#landetraining). Mit **R** wiederholst du den gewählten Anflug.

Auf `main` sind bereits [Kollisionen mit Hangars, Tower und Bäumen](Documentation/Flughandbuch.md#hindernisse) eingebaut. Die DMG für 0.3 enthält diesen Schritt noch nicht.

## Spiel starten

Skyfront ist ein **Flugprototyp für Unreal Engine 5.7.4**. Das Repository enthält Quellcode und Spieldaten. Für den ersten Start musst du das Spiel kompilieren.

~~~sh
git clone https://github.com/lyrvex/ProjectSkyfront.git
cd ProjectSkyfront
~~~

### Windows

1. Installiere Git for Windows, Unreal Engine 5.7.4, Visual Studio 2022 mit C++-Buildtools und das Windows SDK. Der Starter sucht Unreal unter `D:\GameDev\UnrealEngine\UE_5.7` und danach unter `%ProgramFiles%\Epic Games\UE_5.7`. Für andere Installationen setze `UE_ROOT` auf den Engine-Ordner.
2. Doppelklicke auf **Skyfront.cmd** oder eine Verknüpfung zu dieser Datei. Der Starter übernimmt im sauberen offiziellen Git-Klon neue Änderungen von GitHub `main`, lässt Unreal die benötigten Module kompilieren und öffnet das Spiel. Der erste Build und die Shader können länger dauern.
3. Für einen Start ohne Abruf nutze `Skyfront.cmd --local`. Bei lokalen Änderungen oder fehlender Verbindung bleibt der lokale Quellstand erhalten.

**Schon installiert?** Ein älterer Starter muss einmal aktualisiert werden. Codex kann das am PC anhand der [PC-Übergabe](Documentation/Projektuebergabe.md#erste-aufgabe-am-windows-pc) erledigen. Eine Verknüpfung direkt zur Unreal-EXE umgeht den Starter.

### macOS · noch in Erprobung

Richte Unreal Engine 5.7.4 und Xcode ein. Öffne Xcode einmal. Doppelklicke dann im beschreibbaren Projektordner auf **Skyfront.command**. Das Terminal zeigt den Build an. Für die DMG gilt die [Mac-Anleitung](Documentation/Mac-Start.txt).

Fehlt das Ausführungsrecht, hilft `chmod +x Skyfront.command`. Bei einem eigenen Engine-Pfad starte das Spiel zum Beispiel mit `UE_ROOT="/Volumes/Spiele/Epic Games/UE_5.7" ./Skyfront.command`.

## Erster Flug

1. Überspringe das Intro mit **Enter** und wähle **Flug starten**.
2. Halte **W** bis zum vollen Schub. Zum Abheben ziehst du ab **270 km/h** die Maus nach oben. Mit neutralem Steuerknüppel bleibt der Jet auf der Bahn. Sobald der Jet steigt, zentriere mit der **Leertaste**.
3. Rolle mit **A/D** in eine leichte Schräglage, lass die Taste los und ziehe die Maus für die Kurve nach oben.
4. Richte dich zur Landung entlang der Bahn aus. Nimm mit **S** Schub zurück und halte nach dem Aufsetzen **B** zum Bremsen.

**C** wechselt die Ansicht, **Esc** pausiert den Flug und **R** setzt den Jet zurück. Die **Einstellungen** findest du im Hauptmenü und in der Pause. Nach einem Absturz kannst du die [freie Kamera](Documentation/Flughandbuch.md#hindernisse) mit Maus, WASD und Q/E steuern. Die Leertaste richtet den Blick auf das Wrack.

[Bekannte Probleme](KNOWN_ISSUES.md) · [Entwicklung und Tests](Documentation/Projektuebergabe.md) · [Spielkonzept](GAME_DESIGN.md)
