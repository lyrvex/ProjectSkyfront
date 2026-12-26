# Änderungen

## In Entwicklung

- Im Landetraining kannst du beide Bahnenden mit Kurs 000° oder 180° anfliegen. M wechselt den Modus im Menü, R wiederholt den Anflug. Die Pause zeigt Sinkrate, Aufsetzpunkt und Fahrwerkszustand.

- Das neue Hauptmenü zeigt den Naval E über die volle Breite. Ziehen, Mausrad und Mittelklick steuern die Kamera. Oben liegt die Navigation, unten die Geländekarte und der Start. Intro, Pause, zweispaltige Hilfe und ziehbare Einstellungsregler verwenden das neue Design. Das Flug-HUD bleibt unverändert.
- Der Windows-Flugtest prüft beide Bahnenden mit Bremsen und spätem Abheben, Landungen auf Gras und Asphalt sowie den Neustart nach einem Fahrwerksschaden.
- Unter Windows sucht `Skyfront.cmd` vor dem Spielstart im sauberen offiziellen Git-Klon nach neuen Ständen von `main` und startet den Unreal-Build. Mit `--local` entfällt der Abruf.
- Der Jet kann über das Bahnende und die Seitenränder rollen, bremsen und wieder abheben. Auf ebenem Gras sind Landungen bis 4 m/s Sinkgeschwindigkeit mit intaktem Fahrwerk möglich. Auf der Bahn bleibt die Grenze bei 6 m/s.
- Zum Abheben muss der Pilot ziehen, auch mit vollem Nachbrenner. Die Nase dreht sich um die Hauptfahrwerksachse und geht beim Abheben fließend in die Fluglage über.
- Eine Raute im HUD zeigt beim Anflug auf beide Bahnenden die Abweichung von der Mittellinie und vom 3°-Gleitpfad. Der Pilot steuert weiterhin selbst.

## 20. Dezember 2026

- Lokale Schäden an Tragflächen und Leitwerken mit Folgen für Steuerung und Geschwindigkeit. Bei harten Landungen kann das Fahrwerk brechen.
- Freie Kamera nach dem Absturz mit Maus, WASD, Q/E und Mausrad. Die Leertaste richtet die Sicht auf das Wrack. Neue Gestaltung für Intro, Menüs und Fluganzeigen mit anklickbaren Einstellbalken.
- Bei einem Absturz zerbricht der Naval E in 50 Teile. Die Flugrichtung und das Tempo vor dem Treffer bestimmen, wo die Teile landen. Auf den Funkenflug folgen glühende Bruchkanten. Nach dem Abkühlen bleiben verformte Bleche, Lackreste und Brandspuren sichtbar.
- Auf dem Weg zu 0.4 erkennt der Jet Zusammenstöße mit Bäumen, Hangars und Kontrollturm. Nach einem Aufprall zeigt die Außenkamera Trümmer, Feuer und Rauch. Das HUD nennt die Ursache. **R** setzt den Jet zurück.
- Der Naval E hat zwei automatische Landeklappen und zwei über Q/E bewegliche Seitenruder. Die Flächen drehen um eigene Scharniere. Drei zusätzliche Heckansichten ergänzen den Grafiktest.

- Außenansicht mit beweglichen Skalen für Tempo und Höhe, Rollanzeige, Schubsegmenten und Richtungspfeil zur Bahn. Die Tastenhilfe bleibt im Menü verfügbar.
- **0.3** bringt Menümusik, Fluggeräusche und Warntöne. Lautstärke, Mausempfindlichkeit und Renderauflösung lassen sich im Menü einstellen.
- Die Kamera zeigt den Jet vor dem Start. Das Intro lässt sich überspringen. Das Hauptmenü bietet Flugstart und Steuerungshilfe. Esc öffnet die Flugpause.
- Anleitung, Flughandbuch und Entwicklerhinweise getrennt. Überholte Aufgaben, doppelte Testberichte, leere Platzhalter und den einmaligen Installationswächter entfernt.
- Der automatische Landetest verwendet die Arbeitskopie, aus der er aufgerufen wird.

## 19. Dezember 2026

- Erster spielbarer Win64-Prototyp mit der SF-22. Die Inselkarte umfasst Flugplatz, Küste, Wälder und Gebirge.
- Naval E als spielbarer Jet mit eigenem Cockpit, 4K-Lackierung, Fahrwerk und beweglichen Steuerflächen ergänzt.
- Maussteuerung gedämpft. Freie Rollen, Loopings, Rückenflug, Seitenruder und freier Blick sind verfügbar.
- Automatische Tests für Flug, Landung, HUD, Manöver und Grafik ergänzt.
- Mac-Startskript und DMG für die Entwicklung hinzugefügt. Binärdateien liegen direkt in Git.

[Aktueller Stand](PROJECT_STATUS.md) · [Tests wiederholen](Documentation/Projektuebergabe.md)
