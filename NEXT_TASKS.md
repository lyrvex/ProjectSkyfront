# Nächste Aufgaben

## Zuerst am Windows-PC

Vor weiteren Features [Spielkopie aktualisieren und Start prüfen](Documentation/Projektuebergabe.md#erste-aufgabe-am-windows-pc). Der neue Starter muss einmal in die bestehende Kopie gelangen. Danach den tatsächlich gebauten Commit, den Start über die Verknüpfung und das Ergebnis der Tests dokumentieren.

## Als Nächstes testen

Nach dem Windows-Build das Spiel schließen und `.\Tools\TestFlight.ps1` ausführen. Sieben erfolgreiche Bahn- und Geländetests sowie die abschließende Landung im Protokoll prüfen.

**Landetraining** – Bei `Tools/TestMenu.ps1` auch die neuen Aufnahmen `Practice`, `Approach000`, `Approach180` und `RunwayReset` prüfen. Beide Richtungen mit echter Maus fliegen. Nach dem Start und nach R müssen Kamera und Kurs zur Bahn zeigen. Auf Asphalt und auf Gras aufsetzen, mit Esc die Auswertung prüfen und nach R kontrollieren, dass die Werte gelöscht sind. In der Pause mit M wechseln, einmal mit Esc abbrechen, dann mit „Neu starten“ bestätigen. Den freien Flug wieder auf der Bahn beginnen.

**Bahnende und Graslandung** – Mit neutraler Maus und Nachbrenner über beide Bahnenden rollen. Bremsen und spätes Abheben getrennt prüfen. Auf einer freien Grasfläche bei 3 und 5 m/s Sinkgeschwindigkeit aufsetzen. Prüfen, ob beim zweiten Versuch das Fahrwerk einknickt, der Jet ausrutscht und nach R wieder bereit ist. Auf der Bahn müssen 5 m/s ohne Schaden bleiben.

**Manueller Start und Anflug** – Im Unreal-Editor mit echter Maus ab 270 km/h ziehen, einen zweiten Start später einleiten und einen Start mit Leertaste und B abbrechen. Im Cockpit und von außen prüfen, ob das Bugrad zuerst abhebt und die Nase beim Übergang ruhig bleibt. Beide Bahnenden mit Kurs 000° und 180° anfliegen. Raute und Meterwerte oberhalb, unterhalb und seitlich des Gleitpfads in 720p und Full HD prüfen. Freier Blick und Bodenwarnung sollen die Anzeige ausblenden.

1. **Menü** – `Tools/TestMenu.ps1` in 720p und Full HD ausführen. Die Vorschaubilder mit den echten Aufnahmen vergleichen. Im Hauptmenü mit der linken Maustaste um den Jet drehen, mit dem Mausrad zoomen und per Mittelklick zurücksetzen. Prüfen, dass Ziehen über die Schaltflächen keine Aktion auslöst und beim Flugstart die normale Farbdarstellung zurückkehrt. Mit echter Maus und Tastatur das Intro überspringen, die Hilfe öffnen, den Fensterfokus wechseln, pausieren, fortsetzen, neu starten und beenden. Auch die Balken per Klick verstellen und die freie Kamera nach einem Absturz aus dem Cockpit prüfen.
2. **Ton und Einstellungen** – Zwischen Cockpit und Außenansicht wechseln. Nachbrenner, Bodenwarnung und Landung anhören. Lautstärke, Maustempo und Renderauflösung ändern und nach einem Neustart kontrollieren.
3. **Platzrunde** – Start, Kurve und Landung in einer Sitzung fliegen. Die Ablesbarkeit der neuen Skalen bei tief stehender Sonne und beim Rollen prüfen. Kleine Ausschläge, den Wechsel in die Rückenlage, den freien Blick und das Abfangen bei geringer Geschwindigkeit beurteilen. Bei Änderungen am Nickverhalten die Szenen `BankEntry` bis `BankRecover` vergleichen.
4. **macOS** – Den aktuellen Stand von `main` mit Xcode und UE 5.7.4 kompilieren. Shader, Spielstart und Eingaben prüfen. Ergebnis in [Issue #1](https://github.com/lyrvex/ProjectSkyfront/issues/1) dokumentieren. Die DMG für 0.3 separat aus einer beschreibbaren Kopie testen.

## Danach

- Bei einer manuellen Platzrunde Klappenbewegung und Seitenruder mit freiem Blick prüfen. Cockpitbeschriftung, Flügelansätze und die Sichtbarkeit des Rettungspfeils prüfen.
- Streifkontakte an Baumkronen, Hangardächern und Tower manuell prüfen. Trümmer bei schrägem Einschlag, an Hängen und im Wasser prüfen. Gegensteuern nach einseitigem Flügelverlust erproben, getrennte Triebwerksschäden und Bruchflächen ergänzen. Leistung beim ersten Start und in einem längeren Flug mit HUD messen.
- Bei stabilem Flug eine erste KI-Platzrunde und eine Trainingsmission erproben.
- Vor einer Veröffentlichung beide Flugdatendateien und dynamisch geladene Materialien im Paket testen. Die offenen Rechte im [Asset-Register](ASSET_REGISTER.md) klären.

[Prüfbefehle](Documentation/Projektuebergabe.md) · [Roadmap](ROADMAP.md)
