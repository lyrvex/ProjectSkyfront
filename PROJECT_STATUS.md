# Projektstand · 20. Dezember 2026

**Skyfront 0.3** ist unter Windows als Unreal-Editor-Build spielbar. Auf der Inselkarte kann der Naval E starten, frei rollen, Loopings fliegen und landen. Über das Start- und Pausenmenü lassen sich Ton, Maus und Renderauflösung einstellen.

[Startanleitung](README.md) · [Flughandbuch](Documentation/Flughandbuch.md) · [Nächste Aufgaben](NEXT_TASKS.md)

## Übergabe an den Windows-PC

Die Flugänderungen aus [PR #17](https://github.com/lyrvex/ProjectSkyfront/pull/17) sind seit `11bea7b` in `main`. Der neue Windows-Starter prüft vor dem Start auf Updates und ruft den Unreal-Build auf. Der Git-Abgleich wurde mit lokalen Testkopien unter Linux geprüft, einschließlich Offlinebetrieb, eigenen Dateien, abweichenden Commits und anderen Branches. Die installierte Windows-Kopie und ihre Verknüpfung sind aus der Cloud nicht erreichbar. **Zuerst am PC** die [PC-Übergabe](Documentation/Projektuebergabe.md#erste-aufgabe-am-windows-pc) durchführen. Ein Windows-Build der Änderungen ist noch offen.

## Landetraining

[Anleitung](Documentation/Flughandbuch.md#landetraining) · [Menüentwurf](Documentation/PracticePreview.png)

Im Start- und Pausenmenü lassen sich freier Flug und zwei manuelle Endanflüge auswählen. R wiederholt den aktiven Modus. Die Auswertung erscheint nur in der Pause. Das Flug-HUD ist unverändert.

Unter Linux bestanden alle 14 portablen C++-Tests. Bei je drei simulierten Anflügen pro Richtung mit vorgegebenen Mausbewegungen setzte der Jet 192 bis 681 m hinter der Schwelle mit 2,54 bis 2,56 m/s auf und bremste auf der Bahn bis zum Stillstand. Ohne Eingabe überflog er die Schwelle in beiden Richtungen. Der Menütest mit nachgebildeten Unreal-Schnittstellen lief über 800 Frames einschließlich beider Anflüge und Wechsel zurück zum freien Flug. Klick, M, Bestätigen und Abbrechen wurden separat geprüft. Kamera, Kollisionen und tatsächliche Spielbarkeit im Windows-Build sind noch offen.

## Hauptmenü und Pause

[Hauptmenü](Documentation/MenuPreview.png) · [Einstellungen](Documentation/SettingsPreview.png) · [Steuerung](Documentation/ControlsPreview.png)

Die Vorschaubilder zeigen das Menülayout mit Ersatzschrift und dem in Blender gerenderten Projektmodell in einer Beispielumgebung. Die neue Kamera lässt sich vor dem Flug drehen und zoomen. Die Menükamera wurde mit simulierten Mausgesten geprüft. Der Layouttest deckt 960 × 540, 1280 × 720, 1280 × 1024, 1920 × 1080 und 3440 × 1440 ab. Der tatsächliche Unreal-Build, die Darstellung und der Test mit echter Maus sind noch offen.

## Prüfungen für den Windows-Build

Die sieben Szenarien aus `RunwayChecks.h` wurden mit dem Flugmodell durchgerechnet. PowerShell 7 akzeptierte ein simuliertes vollständiges Testprotokoll und lehnte ein Protokoll ohne den weichen Grasaufsetzer ab. Der tatsächliche Unreal-Durchlauf mit Hindernissen und Neustarts steht aus.

## Manueller Start und Anflug im Quellcode

Alle elf plattformunabhängigen C++-Tests liefen unter Linux mit GCC erfolgreich durch. Der Jet überrollte beide Bahnenden mit rund 229 m/s ohne Schaden. Beim Ziehen 250 m hinter der Bahn hob er nach weiteren 3,3 m ab. Beim Bremsen direkt nach dem Bahnende kam er nach rund 2.029 m zum Stehen. Bei 2,57 m/s Sinkgeschwindigkeit blieb das Fahrwerk auf beiden Oberflächen intakt, bei 5,06 m/s nur auf der Bahn und bei 8,06 m/s knickte es auf beiden ein.

Die Starttests nutzen simulierte Mausbewegungen. Mit simuliertem Ziehen ab 270 bzw. 324 km/h hob der Jet nach 379,8 bzw. 532,3 m ab. Ohne Ziehen blieb er auch mit Nachbrenner bis zum Bahnende am Boden. Der Startabbruch wurde ebenfalls geprüft. Für beide Anflugrichtungen lag der 3°-Gleitpfad an insgesamt 28.782 Geländestichproben mindestens 15,15 m über dem Boden. Unreal-Build, Bildprüfung und manuelle Eingaben für diese Änderungen stehen noch aus.

## Zuletzt geprüfte Spielstände

| Stand | Ergebnis |
| --- | --- |
| 20.12. · Bedienung | Sieben Menüaufnahmen, 20 HUD-Szenen und drei Heckansichten bei 1280 × 720 bestanden. Archiv `Builds/Visual/20261220-190211`. Normale Landung mit 2,54 m/s nach 1.832 m bestätigt. |
| 20.12. · Teilverlust | Win64-Build und DX11-Test bestanden. Zwei simulierte Baumkontakte verkürzten die rechte Halbspannweite von 6,85 auf 4,67 und 2,68 m. Rechts riss auch das Höhenruder ab. Der Jet blieb im Flug. Harte Landung, Hangartreffer, freie Kamera, Neustart und Sturzflug bestanden. |
| 20.12. · Zerstörung | Win64-Build und sechs Kollisionsproben bestanden. Beim Hangartreffer kamen alle 50 Teile zur Ruhe. Neustart und anschließender Sturzflug auf die Bahn bestanden. Der gewichtete Mittelpunkt der Trümmer bewegte sich 14,33 m vorwärts. Landetest mit 2,54 m/s und 1.832 m bestanden. |
| 20.12. · Kollisionen | Win64-Build, Audiotest und sechs Kollisionsprüfungen bestanden. Hangaraufprall und Neustart unter DX11 in 1280 × 720 geprüft. Im ersten Durchlauf fehlte der frühe Feuerball im Bild, im zweiten waren Explosion und Rauch sichtbar. Landetest erneut mit 2,54 m/s und 1.832 m bestanden. |
| 20.12. · Klappen und Seitenruder | Blender 5.2.3, Win64-Build und HUD-Test mit 20 Szenen und drei zusätzlichen Heckansichten bestanden. Bei simulierten 80 m/s zeigten die Klappen 16°, 0° und 32°, die Seitenruder −24,8°, 0° und +24,8°. Archiv `Builds/Visual/20261220-132542`. Landetest erneut mit 2,54 m/s und 1.832 m bestanden. |
| 20.12. · Außen-HUD | Win64-Build und 20 HUD-Szenen in 1280 × 720 bestanden. Neue Skalen, Vektorziffern, Rollwinkel und Bodenwarnung im Bild geprüft. |
| 20.12. · Menü | Win64-Build mit UE 5.7.4 erfolgreich. Sieben Aufnahmen unter DX11 in 1280 × 720, vom Intro bis zum fortgesetzten Flug. |
| 20.12. · Ton | Audiotest bestanden. Die Hörprobe umfasst 23 Sekunden mit 32 kHz in Mono. Unreal hat den ersten Audioblock abgerufen. |
| 20.12. · Landung | Automatischer Geradeausflug mit 2,54 m/s vertikaler Aufsetzgeschwindigkeit. Stillstand nach 1.832 m. |
| 20.12. · Mac-Paket | Alle 159 Projektdateien der DMG zu `55f8d6a` unter Windows entpackt und bytegenau verglichen. |
| 19.12. · Steuerung | Sechs C++-Tests und 20 HUD-Szenen in Full HD bestanden. Rollsequenz und bewegliche Flügelflächen geprüft. |

Die Tests simulieren Eingaben. Eine manuelle Platzrunde, ein echter Mac-Build und ein gepacktes Spiel stehen aus. Weitere Grenzen stehen in den [bekannten Problemen](KNOWN_ISSUES.md).

## Dokumentation

Die [Entwickleranleitung](Documentation/Projektuebergabe.md) enthält die Prüfbefehle und die Anleitung zur Wiederherstellung. Ältere Messreihen sind über die Git-Historie abrufbar.
