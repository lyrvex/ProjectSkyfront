# Project Skyfront · First Flight

Im Projektordner **Skyfront.cmd** doppelklicken. UE 5.7.4 startet ein 1280 × 720 großes Spielfenster mit DirectX 11. Beim ersten Start kann der Shader-Aufbau dauern. Ins Fenster klicken. Alt+F4 beendet das Spiel.

## Maussteuerung
Klicke ins Spielfenster. Der kleine Ring über dem Jet ist die Mitte. Bewege die Maus ohne gedrückte Taste. Die Linie zeigt die Richtung und die Stärke des Steuerausschlags. Der Pfeil bleibt stehen, bis du ihn zurückbewegst. Leertaste oder ein Klick auf das Mausrad zentriert den Pfeil. Die Flughilfe führt die Maschine dann bei ausreichender Geschwindigkeit allmählich wieder in den Geradeausflug.

1. W etwa 2,5 Sekunden halten, bis 100 % Schub erreicht sind. Der Schub bleibt beim Loslassen stehen.
2. Ab 270 km/h die Maus gerade nach oben bewegen, bis der Pfeil lang ist. Sobald der Jet steigt, mit Leertaste zentrieren.
3. In der Luft mit der Maus nach links oder rechts in die Kurve gehen. A/D bleiben als Alternative. Q/E steuern die Nase auch am Boden.
4. Zum Landen mit S Schub zurücknehmen und mit der Maus nach unten steuern. Bei geringer Höhe nur wenig ausschlagen. Nach dem Aufsetzen B halten, bis der Jet steht.
5. R setzt Jet und Pfeil zurück. Die Testfläche endet 15 km seitlich der Bahnmitte. Der Startpunkt liegt 50 m hinter der Schwelle der 2,5 km langen Bahn.

## Cockpit und Außenansicht
C wechselt zwischen Verfolgerkamera und Cockpit. Links stehen Geschwindigkeit, Schub und Lastvielfaches, in der Mitte Kurs und Fluglage, rechts Höhe über Grund, Steiggeschwindigkeit, Entfernung zur Bahnmitte und Fahrwerk. Die Anzeigen sind noch nicht anklickbar. Die Maussteuerung bleibt in beiden Ansichten gleich.

Halte die rechte Maustaste und bewege die Maus, um dich umzusehen. Außen dreht sich die Kamera frei um den Jet. Mit dem Mausrad veränderst du dabei den Abstand. Im Cockpit schaust du vom Pilotensitz aus zur Seite und nach oben oder unten. Der letzte Steuerbefehl bleibt währenddessen erhalten. Lasse die Taste los, um wieder nach vorn zu schauen.

## Looping
Ein erprobter Einstieg sind 1.200 m über der Bahn, etwa 630 km/h, waagerechte Tragflächen, voller Schub und Shift. Halte L und ziehe die Maus ganz nach oben. Der Jet fliegt über den Scheitelpunkt in Rückenlage und dann durch den Sturzflug wieder nach vorn. Kurz vor dem Horizont L loslassen und mit der Leertaste zentrieren. Die Höhe nach dem Manöver hängt von der Eintrittsgeschwindigkeit und vom Schub ab. Die Flughilfe prüft den Abstand zu Bergen beim Abfangen nicht.

## Steilflug und Kurven
Über 26 m Bodenabstand bei ausreichendem Tempo den Pfeil ganz nach oben ziehen und dort lassen. Der Jet geht bis 90° in den Senkrechtflug. Mit Shift bei vollem Schub hält er das Tempo länger. Leertaste zentriert den Pfeil und leitet das Ausrichten ein. Plane dafür mehrere Sekunden ein, besonders im Sturzflug. Für eine enge Kurve den Pfeil waagerecht nach rechts oder links ziehen. Die Kamera kippt mit dem Flugzeug. Ziehe in der Kurve zusätzlich nach oben, um enger zu drehen. Für eine steile Kurve kannst du A oder D halten und mit der Maus ziehen. Hohe Last kostet Geschwindigkeit. Kleine Ausschläge eignen sich für Kurskorrekturen.

## 0.2 · Inselkarte
Shift bei mindestens 95 % Schub halten, um den Nachbrenner zu nutzen. Das Mausrad regelt die Empfindlichkeit von 30 bis 200 % für diese Sitzung. Im HUD stehen die Höhe über Grund, das Lastvielfache und der Abstand zur Bahnmitte. Bei STALL die Nase senken und Schub erhöhen. Die Kamera folgt gedämpft. Die Karte ist 30 × 30 km groß. In den letzten 1,8 km vor dem Rand erscheint eine Warnung.

## Fahrwerk
Beim Steigen über 35 m fährt das Fahrwerk automatisch ein. Beim Sinken unter 60 m und weniger als 486 km/h fährt es automatisch aus. Mit G übernimmst du in der Luft die Steuerung des Fahrwerks bis zum nächsten Aufsetzen. Im bodennahen Sinkflug hilft die Automatik auch nach einem manuellen Befehl. Am Boden bleibt das Fahrwerk unten. R setzt auch die Automatik zurück. Die Bewegung dauert zwei Sekunden. Das Fahrwerk ist momentan eine optische Funktion ohne eigenen Einfluss auf die Flugphysik.

## Fluginstrumente
Links stehen Geschwindigkeit und Schub. Rechts zeigt die Anzeige die Höhe über Grund in Metern und die Steig- oder Sinkrate in Metern pro Sekunde. Das orange Zeichen am Kursband weist zur Bahnmitte. Oben rechts stehen Entfernung und Drehrichtung zur Bahnmitte. Der angezeigte Winkel führt direkt zur Mitte der Bahn und dient nur zur Orientierung. Für einen Anflug entlang der Bahn muss der Jet vorher ausgerichtet werden. Die Warnung „BODEN“ erscheint beim Sinken mit mehr als 6 m/s unter 65 m über Grund.

## Entwicklung
In PowerShell im Projektordner mit .\Tools\BuildEditor.ps1 neu kompilieren. Danach .\Tools\TestFlight.ps1 für einen automatischen Test ohne Grafik starten. Die Szene entsteht beim Spielstart auf der Entry-Karte. Beim Öffnen im Editor auf Play klicken.
Die aktuelle SF-22 liegt in Blender/Aircraft/SF22_v4.blend. Die Instrumentenkonsole liegt in Blender/Aircraft/SF22_Station.blend. Für eine Neuerzeugung aus der erhaltenen Vorversion im Projektordner folgenden Befehl ausführen. Dabei werden das v4-Modell, die Konsole, Station.bin, GLB und Ghost.inl neu geschrieben.

    C:\blender.exe -b Blender/Aircraft/SF22_v3.blend --python-exit-code 1 -P Blender/Scripts/ghost_v4.py
    C:\blender.exe -b --factory-startup --python-exit-code 1 -P Blender/Scripts/station.py

## Grafik prüfen
Mit .\Tools\TestVisual.ps1 die sieben Standardaufnahmen in 1280 × 720 erzeugen. Für Full HD und einen zusätzlichen 60-Sekunden-Rundflug folgenden Befehl nutzen.

    .\Tools\TestVisual.ps1 -Height 1080 -Orbit

Der Test öffnet ein eigenes Spielfenster und schließt es nach der letzten Aufnahme. Bilder und Messdaten liegen unter Builds/Visual im Ordner mit der Startzeit. Flyby verwendet die Flugphysik mit fester Schrittweite. Orbit bewegt die Kamera und den Jet für den Grafikvergleich entlang einer vorgegebenen Kreisbahn. Das Spiel muss für den Test geschlossen sein.

## Wiederherstellung
Mit git log --oneline einen Stand wählen. Mit git worktree add --detach D:\GameDev\SkyfrontRestore <Commit-ID> in einen freien Ordner auschecken. Lokale LFS-Objekte müssen vorhanden sein. Git ersetzt kein externes Backup.
