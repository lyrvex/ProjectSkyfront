# Project Skyfront · First Flight

[Skyfront 0.3 · Mac-Entwicklerpaket und Hörprobe](https://github.com/lyrvex/ProjectSkyfront/releases/tag/v0.3-dev)

## Willkommen bei Skyfront, nodearray!

Stell dir vor, du startest von einer Insel. Neben dir setzt ein anderer Jet zur Landung an. Als du später zurückkommst, ist die Bahn beschädigt und du musst einen anderen Flugplatz finden. Das ist unsere Vision für Skyfront. In dieser Welt läuft der Konflikt auch ohne dich weiter. Du entscheidest, welche Einsätze du fliegst. Die Steuerung soll mit der Maus leicht zu lernen sein, und in engen Kurven sollst du Gewicht und Tempo des Jets spüren.

**Heute spielbar auf Windows** ist der Flugprototyp mit dem einsitzigen Naval E, einer 30 × 30 km großen Inselkarte, Cockpit, Außenkamera, Nachbrenner und beweglichen Steuerflächen. Du kannst starten, Rollen fliegen und landen. KI-Verkehr, dynamische Fronten und Einsätze sind Zukunftspläne. Mehr im [Spielkonzept](GAME_DESIGN.md).

### Dein Einstieg am Mac

1. Für die Zusammenarbeit installiere Git oder GitHub Desktop und klone das öffentliche Repository. Zum Hochladen brauchst du Schreibrechte. Für das Terminal mit installiertem Git kannst du diese Befehle verwenden.

~~~sh
git clone https://github.com/lyrvex/ProjectSkyfront.git
cd ProjectSkyfront
~~~

2. Öffne den Ordner ProjectSkyfront in Codex. Für Spielkonzept, Dokumentation und die Arbeit an vorhandenen Blender-Dateien brauchst du keinen Unreal-Build. Für Blender-Dateien brauchst du Blender.
3. Installiere Unreal Engine 5.7.4 und Xcode. Öffne Xcode einmal und schließe die Einrichtung ab.

### Skyfront auf dem Mac starten

Falls du die DMG verwendest, kopiere zuerst ProjectSkyfront nach Dokumente und wirf die DMG aus. Siehe [Mac-Anleitung](Documentation/Mac-Start.txt). Doppelklicke im lokalen Projektordner auf **Skyfront.command**. Beim ersten Start kann das Kompilieren und Laden der Shader länger dauern. Das Terminal zeigt den Fortschritt. Der Starter prüft bei jedem Start den Build und startet nach erfolgreicher Kompilierung das Spiel im Fenster mit Ton.

Falls die Datei kein Ausführungsrecht hat, im Projektordner im Terminal ausführen:

~~~sh
chmod +x Skyfront.command
./Skyfront.command
~~~

Bei einer eigenen Engine-Installation den Pfad zum Ordner mit dem Unterordner Engine anpassen:

~~~sh
UE_ROOT="/Volumes/Spiele/Epic Games/UE_5.7" ./Skyfront.command
~~~

Der Ablauf ist mit simulierten Werkzeugen geprüft. Ein echter Mac-Test steht aus. Bitte das Ergebnis in [Aufgabe 1](https://github.com/lyrvex/ProjectSkyfront/issues/1) festhalten.

**Erster Auftrag für dein Codex**

> Lies AGENTS.md, PROJECT_STATUS.md, NEXT_TASKS.md und KNOWN_ISSUES.md. Ich bin nodearray und arbeite auf macOS. Prüfe meine lokalen Werkzeuge und die Plattformabhängigkeiten von Skyfront. Erkläre mir, was für einen ersten Mac-Build fehlt. Ändere dabei noch keine Dateien.

### So arbeiten wir zusammen

Wählt vor dem Start eine Aufgabe in GitHub Issues und tragt dort ein, wer sie übernimmt. Aktualisiert main und erstellt pro Aufgabe einen eigenen Branch. Sprecht euch ab, bevor ihr dieselbe Blender-Datei, Unreal-Map oder dasselbe Material bearbeitet. Schickt Änderungen als Pull Request mit einer kurzen Testnotiz. Nach der Prüfung führt ihr sie in main zusammen.

## Windows-Start

Im Projektordner **Skyfront.cmd** doppelklicken. UE 5.7.4 startet ein 1280 × 720 großes Spielfenster mit DirectX 11. Beim ersten Start kann der Shader-Aufbau dauern. Ins Fenster klicken. Alt+F4 beendet das Spiel.

## Intro und Hauptmenü

![Startmenü mit Naval E auf der Startbahn](Documentation/StartMenu.png)

Beim Start fährt die Kamera fünf Sekunden um den Jet. Mit Enter, Leertaste, Esc oder Linksklick springst du direkt zum Menü. Wähle mit der Maus, den Pfeiltasten oder W und S. Bestätige mit Enter, Leertaste oder Linksklick.

- **Flug starten** bringt dich auf die Startbahn. Halte W für Schub und bewege die Maus ab 270 km/h nach oben.
- **Steuerung** zeigt die wichtigsten Tasten. Mit Esc kommst du zurück.
- **Esc im Flug** hält die Flugbewegung an. Wähle Weiterfliegen, Steuerung, Einstellungen, Neu starten oder Beenden. Ein zweites Esc setzt den Flug fort.

Für Entwicklung und Tests überspringt der Startparameter `-SkyQuickStart` Intro und Menü. Unter Windows erzeugt `Tools/TestMenu.ps1` sieben Vergleichsbilder in `Builds/Menu`.

## Sound und Einstellungen · 0.3

![Einstellungen im Spiel](Documentation/Settings.png)

Im Startmenü und in der Flugpause öffnest du **Einstellungen**. Mit W/S oder den Pfeiltasten wechselst du die Zeile. Mit A/D, Links/Rechts oder den Minus- und Plus-Schaltflächen änderst du den Wert. Esc oder **Speichern und zurück** übernimmt die Auswahl für den nächsten Start auf diesem Rechner.

- **Gesamtlautstärke**, **Menümusik** und **Fluggeräusche** steuern den Ton. Die Fluggeräusche umfassen auch die Warnsignale. Null schaltet den jeweiligen Kanal stumm.
- **Mausempfindlichkeit** lässt sich zwischen 30 und 200 % einstellen.
- **Renderauflösung** skaliert das 3D-Bild von 60 bis 100 %. Kleinere Werte können die Grafikkarte entlasten. Die Fenstergröße bleibt gleich.

Im Flug verändert sich der Turbinenklang mit dem Schub. Halte bei Vollgas Shift für den Nachbrenner. Mit C hörst du den Unterschied zwischen Außenansicht und Cockpit. Wind, Fahrwerk, Bodenlauf und Aufsetzen reagieren auf den Flugzustand. Zwei kurze Töne pro Sekunde warnen beim schnellen Sinken in Bodennähe. Eine schnellere Tonfolge begleitet die Stall-Warnung. Das Pausenmenü blendet die Fluggeräusche aus.

In der Developer PowerShell von Visual Studio erzeugt `Tools/TestAudio.ps1` eine 23-sekündige Hörprobe unter `Builds/Skyfront-Audio.wav`. Die Probe enthält synthetische Testmanöver und endet mit Pause und Stummschaltung.

## Maussteuerung
Klicke ins Spielfenster. Der kleine Ring über dem Jet ist die Mitte. Bewege die Maus ohne gedrückte Taste. Die Linie zeigt die Richtung und die Stärke des Steuerausschlags. Der Pfeil folgt schnellen Bewegungen mit leichtem Widerstand. Bei vollem Ausschlag aus der Mitte erreicht er nach 0,1 s etwa 72 % und nach 0,2 s etwa 95 %. Die Flugsteuerung folgt dem sichtbaren Pfeil. Danach bleibt der Pfeil stehen, bis du ihn zurückbewegst. Leertaste oder ein Klick auf das Mausrad zentriert den Pfeil. Das Zentrieren bremst die Drehbewegung ab. Die Flughilfe stabilisiert die Flugbahn, die Schräglage steuerst du selbst.

1. W etwa 2,5 Sekunden halten, bis 100 % Schub erreicht sind. Der Schub bleibt beim Loslassen stehen.
2. Ab 270 km/h die Maus gerade nach oben bewegen, bis der Pfeil lang ist. Sobald der Jet steigt, mit Leertaste zentrieren.
3. In der Luft mit der Maus nach links oder rechts in die Kurve gehen. A/D bleiben als Alternative. Q/E steuern die Nase auch am Boden.
4. Zum Landen mit S Schub zurücknehmen und mit der Maus nach unten steuern. Bei geringer Höhe nur wenig ausschlagen. Nach dem Aufsetzen B halten, bis der Jet steht.
5. R setzt Jet und Pfeil zurück. Die Testfläche endet 15 km seitlich der Bahnmitte. Der Startpunkt liegt 50 m hinter der Schwelle der 2,5 km langen Bahn.

## Cockpit und Außenansicht
C wechselt zwischen Verfolgerkamera und Cockpit. Links stehen Geschwindigkeit, Schub und Lastvielfaches, in der Mitte Kurs und Fluglage, rechts Höhe über Grund, Steiggeschwindigkeit, Entfernung zur Bahnmitte und Fahrwerk. Die Anzeigen sind noch nicht anklickbar. Die Maussteuerung bleibt in beiden Ansichten gleich.

Halte die rechte Maustaste und bewege die Maus, um dich umzusehen. Außen dreht sich die Kamera frei um den Jet. Mit dem Mausrad veränderst du dabei den Abstand. Im Cockpit schaust du vom Pilotensitz aus zur Seite und nach oben oder unten. Der letzte Steuerbefehl bleibt währenddessen erhalten. Lasse die Taste los, um wieder nach vorn zu schauen.

## Looping mit der Maus
Beginne etwa 1.200 m über der Bahn, mit waagerechten Flügeln, rund 630 km/h, vollem Schub und gehaltenem Shift für den Nachbrenner. Ziehe den Pfeil gerade bis an den oberen Anschlag und lasse ihn dort. Die Nase steigt über die Senkrechte, der Jet fliegt in Rückenlage und taucht wieder ab. Nimm kurz vor dem Horizont den Ausschlag zurück oder zentriere mit der Leertaste. Das Flugzeug dreht noch etwas nach. Wenn du weiter voll ziehst, beginnt der nächste Looping. Die Flughilfe prüft den Abstand zu Bergen beim Abfangen nicht.

## Rollen, Rückenflug und Kurven
1. Steige zum Üben auf etwa 1.200 m über der Bahn und fliege mit rund 540 km/h geradeaus. Zentriere die Maus.
2. Halte A für eine Rolle nach links oder D für eine Rolle nach rechts. Du kannst auch den Mauspfeil seitlich ausschlagen. Je weiter er außen steht, desto schneller rollt der Jet. Solange du steuerst, rollt der Jet über 360° hinaus.
3. Nimm kurz vor der gewünschten Lage den Ausschlag zurück. Bei vollem Ausschlag und mittlerem Tempo rollt der Jet noch ungefähr 24° weiter. Lasse A oder D los und zentriere den Mauszeiger mit der Leertaste. Zum Korrigieren kurz gegensteuern.
4. Zum Kurvenflug zunächst in Schräglage rollen. Dann den seitlichen Ausschlag zurücknehmen und mit der Maus nach oben ziehen. In Rückenlage führt Ziehen die Nase nach unten. Drücken hebt sie an. Q und E steuern das Seitenruder. Die Kamera und das Cockpit folgen auch bei einer vollständigen Rolle. Die äußeren Querruder schlagen beim Rollen gegensinnig aus. Die Vorflügel senken sich bei geringem Tempo und hohem Anstellwinkel.

Die Rollgeschwindigkeit nimmt bei niedrigem Tempo und bei hohem Luftwiderstand ab. Rollen, Seitenruderausschlag und hohe Last kosten Fahrt. In Bodennähe können die Flügel den Boden berühren.

## 0.2 · Inselkarte
Shift bei mindestens 95 % Schub halten, um den Nachbrenner zu nutzen. Das Mausrad regelt die Empfindlichkeit von 30 bis 200 % für diese Sitzung. Beim Speichern im Einstellungsmenü wird der aktuelle Wert übernommen. Im HUD stehen die Höhe über Grund, das Lastvielfache und der Abstand zur Bahnmitte. Bei STALL die Nase senken und Schub erhöhen. Die Kamera folgt gedämpft. Die Karte ist 30 × 30 km groß. In den letzten 1,8 km vor dem Rand erscheint eine Warnung.

## Fahrwerk
Beim Steigen über 35 m fährt das Fahrwerk automatisch ein. Beim Sinken unter 60 m und weniger als 486 km/h fährt es automatisch aus. Mit G übernimmst du in der Luft die Steuerung des Fahrwerks bis zum nächsten Aufsetzen. Im bodennahen Sinkflug hilft die Automatik auch nach einem manuellen Befehl. Am Boden bleibt das Fahrwerk unten. R setzt auch die Automatik zurück. Die Bewegung dauert zwei Sekunden. Das Fahrwerk ist momentan eine optische Funktion ohne eigenen Einfluss auf die Flugphysik.

## Fluginstrumente
Links stehen Geschwindigkeit und Schub. Rechts zeigt die Anzeige die Höhe über Grund in Metern und die Steig- oder Sinkrate in Metern pro Sekunde. Das orange Zeichen am Kursband weist zur Bahnmitte. Oben rechts stehen Entfernung und Drehrichtung zur Bahnmitte. Der angezeigte Winkel führt direkt zur Mitte der Bahn und dient nur zur Orientierung. Für einen Anflug entlang der Bahn muss der Jet vorher ausgerichtet werden. Die Warnung „BODEN“ erscheint beim Sinken mit mehr als 6 m/s unter 65 m über Grund.

## Entwicklung
In PowerShell im Projektordner mit .\Tools\BuildEditor.ps1 neu kompilieren. Danach .\Tools\TestFlight.ps1 für einen automatischen Test ohne Grafik starten. Die Szene entsteht beim Spielstart auf der Entry-Karte. Beim Öffnen im Editor auf Play klicken.
Das spielbare Modell liegt in Blender/Aircraft/Naval_E.blend, die Pilotensicht in Blender/Aircraft/Naval_E_Cockpit.blend. Die vorherige SF-22 bleibt im Projekt erhalten. Folgende Befehle erzeugen die Modelle und die Laufzeitdaten neu. Unreal während des Exports schließen.

    C:\blender.exe -b --factory-startup --python-exit-code 1 -P Blender/Scripts/naval_e.py
    C:\blender.exe -b --factory-startup --python-exit-code 1 -P Blender/Scripts/naval_station.py
    C:\blender.exe -b Blender/Aircraft/Naval_E.blend --python-exit-code 1 -P Blender/Scripts/naval_preview.py

Tools/PaintNaval.py erzeugt bei Bedarf die 4K-Textur mit Pillow. Nach einer Änderung die PNG in Unreal unter /Game/Skyfront/Materials/NavalPaint reimportieren und speichern. Tools/CreateLivery.ps1 baut mit dem gespeicherten Asset die vier Materialien auf. Bei einer geänderten PNG auch das Außenmodell neu exportieren.

## Grafik prüfen
Mit .\Tools\TestVisual.ps1 -Hud -Height 1080 die 20 Szenen für Steuerung, Anzeigen und Fahrwerk prüfen. Mit -RollMovie eine vollständige Rolle in Builds/RollMovie aufzeichnen. Mit -BankMovie zusätzlich 180 Bilder der Steilkurve für eine Wiedergabe mit 30 Bildern pro Sekunde nach Builds/BankMovie schreiben. Mit .\Tools\TestVisual.ps1 die sieben Standardaufnahmen in 1280 × 720 erzeugen. Für Full HD und einen zusätzlichen 60-Sekunden-Rundflug folgenden Befehl nutzen.

    .\Tools\TestVisual.ps1 -Height 1080 -Orbit

Der Test öffnet ein eigenes Spielfenster und schließt es nach der letzten Aufnahme. Bilder und Messdaten liegen unter Builds/Visual im Ordner mit der Startzeit. Flyby verwendet die Flugphysik mit fester Schrittweite. Orbit bewegt die Kamera und den Jet für den Grafikvergleich entlang einer vorgegebenen Kreisbahn. Das Spiel muss für den Test geschlossen sein.

## Wiederherstellung
Mit git log --oneline einen Stand wählen. Mit git worktree add --detach D:\GameDev\SkyfrontRestore <Commit-ID> in einen freien Ordner auschecken. Lokale LFS-Objekte müssen vorhanden sein. Git ersetzt kein externes Backup.
