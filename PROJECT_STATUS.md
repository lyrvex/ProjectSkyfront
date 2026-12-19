# Projektstand · 20. Dezember 2026

**Skyfront 0.3** ist unter Windows als Unreal-Editor-Build spielbar. Auf der Inselkarte kann der Naval E starten, frei rollen, Loopings fliegen und landen. Über das Start- und Pausenmenü lassen sich Ton, Maus und Renderauflösung einstellen.

[Startanleitung](README.md) · [Flughandbuch](Documentation/Flughandbuch.md) · [Nächste Aufgaben](NEXT_TASKS.md)

## Zuletzt geprüfte Spielstände

| Stand | Ergebnis |
| --- | --- |
| 20.12. · Außen-HUD | Win64-Build und 20 HUD-Szenen in 1280 × 720 bestanden. Neue Skalen, Vektorziffern, Rollwinkel und Bodenwarnung im Bild geprüft. |
| 20.12. · Menü | Win64-Build mit UE 5.7.4 erfolgreich. Sieben Aufnahmen unter DX11 in 1280 × 720, vom Intro bis zum fortgesetzten Flug. |
| 20.12. · Ton | Audiotest bestanden. Die Hörprobe umfasst 23 Sekunden mit 32 kHz in Mono. Unreal hat den ersten Audioblock abgerufen. |
| 20.12. · Landung | Automatischer Geradeausflug mit 2,54 m/s vertikaler Aufsetzgeschwindigkeit. Stillstand nach 1.832 m. |
| 20.12. · Mac-Paket | Alle 159 Projektdateien der DMG zu `55f8d6a` unter Windows entpackt und bytegenau verglichen. |
| 19.12. · Steuerung | Sechs C++-Tests und 20 HUD-Szenen in Full HD bestanden. Rollsequenz und bewegliche Flügelflächen geprüft. |

Die Tests simulieren Eingaben. Eine manuelle Platzrunde, ein echter Mac-Build und ein gepacktes Spiel stehen aus. Weitere Grenzen stehen in den [bekannten Problemen](KNOWN_ISSUES.md).

## Dokumentation

Die [Entwickleranleitung](Documentation/Projektuebergabe.md) enthält die Prüfbefehle und die Anleitung zur Wiederherstellung. Ältere Messreihen sind über die Git-Historie abrufbar.
