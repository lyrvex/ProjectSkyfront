# Project Skyfront · First Flight

Im Projektordner **Skyfront.cmd** doppelklicken. UE 5.7.4 startet ein 1280 × 720 großes Spielfenster mit DirectX 11. Beim ersten Start kann der Shader-Aufbau dauern. Ins Fenster klicken. Alt+F4 beendet das Spiel.

## Erster kurzer Testflug
1. W etwa 2,5 Sekunden halten, bis 100 % Schub erreicht sind. Der Schub bleibt beim Loslassen stehen.
2. Ab 270 km/h die Pfeiltaste nach unten kurz halten, bis die Maschine steigt. Loslassen stabilisiert den Flug.
3. Für einen kurzen Sprung über der Bahn Schub mit S zurücknehmen. Mit Pfeil hoch sinken. Unter 14 m begrenzt die Hilfe den gewünschten Sinkflug. Vor dem Aufsetzen loslassen.
4. Nach Bodenkontakt B bis zum Stillstand halten. Die Bremse nimmt den Schub ganz zurück.
5. A/D rollen, Q/E steuern die Richtung. R setzt sofort zurück. Die Testfläche endet 2,5 km seitlich der Bahnmitte. Der Startpunkt liegt 50 m hinter der Schwelle der 2,5 km langen Bahn.

## Entwicklung
In PowerShell im Projektordner mit .\Tools\BuildEditor.ps1 neu kompilieren. Danach .\Tools\TestFlight.ps1 für einen automatischen Test ohne Grafik starten. Die Szene entsteht beim Spielstart auf der Entry-Karte. Beim Öffnen im Editor auf Play klicken.
Die Form kommt aus Blender/Aircraft/SF22.blend. Mit Blender im Hintergrund und Blender/Scripts/export_ghost.py lässt sich Ghost.inl neu erzeugen.

## Wiederherstellung
Mit git log --oneline einen Stand wählen. Mit git worktree add --detach D:\GameDev\SkyfrontRestore <Commit-ID> in einen freien Ordner auschecken. Lokale LFS-Objekte müssen vorhanden sein. Git ersetzt kein externes Backup.
