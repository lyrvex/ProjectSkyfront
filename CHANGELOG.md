# Änderungen

## 27.12.2026 · Funk im Tal

Zweiter Funkkanal für regionale Patrouillen mit Rufzeichen, fünf Formationen, Deckung, Übergabe eines Luftkontakts, Rückkehr und Freigabe. Zusätzliche Flugprobe über Tools/TestStartup.ps1 -Radio.

## 27.12.2026 · Schnellstart und Startplatzwahl

Windows startet über das vorbereitete Spielpaket. Mehrfachstarts werden abgefangen. Der Geländeaufbau nutzt parallele Berechnung und vorhandene Höhen. Im Hangar öffnet F8 die größere Karte mit nummerierter Platzwahl und Startstatus. Skyfront-Performance.cmd bietet ein optionales Leistungsprofil.

## 27.12.2026 · Flugplätze, Versorgung und Höhenradar

31 regionale Blender-Module mit geöffneten Hallen, Feldlagern und Bergen als Radarstandorten eingebunden. Bodenservice, Munition, Produktion, Einsatzbereitschaft und Warnungen reagieren auf Gebäudeschäden. Geländekarte und WX-Diagramm neu erzeugt. Die Tests melden jetzt ausdrücklich das Ende des gesamten Prüflaufs. Die neue Sichtprobe umfasst beide Menüs, Stand und Abheben, WX, Vorfeld, Kurzplatz und Gipfel. Die Reichweitenkreise bleiben innerhalb der Karte und die MFD-Zeilen haben mehr Abstand.

## 27.12.2026 · Wetterradar und Sichtlinien

Wetterradar auf 320 × 320 Punkte erweitert. Anzeige auf F8 und im rechten MFD verbunden. Sichtlinien zwischen den Beteiligten, rotierenden Seitenwind, Blitze zwischen Wolken und Entfernung beim Donner berücksichtigt. Den Prüflauf um Wetter, Wetterradar, Felder, Flugzeugsysteme und Win64 ergänzt.

## 27.12.2026 · Rauchspur, Mündungsfeuer und Stereoton

Startblitz, Nachschwingen am Außenflügel, zeitabhängige Rauchspur und Kondensation verfeinert. Kanonentakt, Stereoposition und Tonhöhenänderung separat geprüft. Bei acht Bildraten zwischen 15 und 240 Hz ergaben sich jeweils 100 Schüsse und 20 Leuchtspuren in einer Sekunde.

## 27.12.2026 · Visier und Cockpitinstrumente

Neigungsleiter korrigiert, Flugwegmarker mit Drift versehen, Visier und MFD-Schrift als Vektoren gezeichnet. Begrenzung bei freiem Blick und in beiden Cockpits geprüft.

## 27.12.2026 · Luftverkehr im Flusstal

Regionalen Luftverkehr, F8-Status, MFD-Flugkontakte und Nachschub ergänzt. Startblockade und falsche Kartenfarben für die Ostseite behoben.

## 27.12.2026 · Wetter im Anflug und Hangar

Getrennte Freigaben für Start und Anflug, Steigflug nach Abbruch, Auswahl des Flugzeugtyps im Hangar, eindeutige Auftragswechsel und kurzer Menüton.

## 27.12.2026 · Resolute

Katapult und Fangseile, Anflughilfe, Moduswahl, gemischte Außenlasten, Konvoibegleitung, Geländedetails, Asche, USB-Option sowie ein kurzer Außenimpuls beim Überschallübergang ergänzt. Windows-Build und isolierte Tests erfolgreich.

## 26.12.2026 · Flugplätze und Nachschub

Sechs weitere Flugplätze, Straßen, drei zerstörbare Brücken, Konvois, Radar, Industrie, Hafen und fahrender Träger. F3 funktioniert auch in der Pause und speichert eine Beladung. F8 öffnet die Gebietsübersicht, F9 die Diagnose. Hinzu kommen Tastenbelegung, Gamepad-Stick, Rollhilfe, Grafikeinstellungen und bewegliche Sturmzentren über der Flussregion.


## 26.12.2026 · Flight Deck

F3 öffnet die Einsatzvorbereitung mit Central und West. Zusätzliche Einstellungsseiten, Wetterradar, Flares, F-16-Instrumente als lokale Option, 80-km-Gelände und Kartenexport ergänzt. Die Flugplatz-KI prüft das Wetter und bricht einen Endanflug bei belegter Bahn ab. Die Kanone simuliert 100 Schuss pro Sekunde, jede fünfte Patrone hat eine Leuchtspur. Unterflügelstationen zünden 120 ms nach dem Auslösen. Win64 und Simulationen bestanden. Kein Spielstart.


## 26.12.2026 · Gemeinsame Windows-Version

Der lokale Stand b6d0be3 mit Cockpitausbau, sechs Dart, Bordkanone, Wetter und Einsatzbetrieb enthält jetzt auch die Änderungen aus GitHub 8899e99 für das Hauptmenü, den manuellen Start und das Landetraining.


## 23. Dezember 2026

- Die Instrumentenhaube hat ein durchgehendes Profil. Seitenkonsolen, Bedieneinheiten und Displayrahmen wurden in Blender neu geformt.
- Optionale Einsätze mit drei Flugplätzen, KI-Verkehr, Funk, Luftkampf und Nachschub ergänzt. Der freie Trainingsflug bleibt separat.

## 22. Dezember 2026

- Cockpit als Startansicht mit einstellbarem Helmvisier, Außenansicht ohne Flug-HUD. Blender-Instrumente, Steuerknüppel, Schubhebel, Pilot und Träger überarbeitet. Vier zusätzliche Dart unter den Flügeln ergänzt.

- Die beiden Nachbrenner zeigen getrenntes Flackern, Glühringe und einen schubabhängigen Verlauf. Tiefes Rauschen und ein kurzer Druckanstieg ergänzen den Klang.

- Dart in Blender neu modelliert und mit eigener Beschriftung an die Flügelenden gesetzt. Verlust einer Spitze entfernt die dort verbliebene Rakete.
- Kanonenöffnung, Lichtblitz und Rauch auf dem Nasenrücken ergänzt. Der Raketenstart zeigt Beschleunigung, flackernden Abgasstrahl und eine abklingende Spur. Treffer werfen Funken und Rauch auf.
- Kanonensalven, Zündung und Antriebsgeräusch mit eigenem Cockpitfilter neu synthetisiert.

## 21. Dezember 2026

- Bordkanone, zwei Raketen, Übungsdrohne und vier synthetisierte Waffengeräusche ergänzt.

- Die gerade Feldreihe durch 36 verstreute Gruppen mit insgesamt 113 unterschiedlich großen und gedrehten Parzellen ersetzt. Das alte Feldraster aus der Grundfarbe der Wiesen entfernt.

- Gemischte Waldränder, Büsche, Felsgruppen, bewegte Grashalme und 40 Acker- und Weideparzellen südlich der Bahnen ergänzt.

- Stadtviertel mit geschlossenen Straßenfronten, Innenhöfen und Markt. Neue Blender-Modelle für Gebäude, Straßenmöbel, Autos, Bäume, Tower, Hangars und Landebahnen.

- Zwei zusätzliche Flugplätze, zwei Orte, Zufahrten und Baumreihen auf der Insel. Die Cockpitkarte zeigt drei Bahnen. Die Flugführung markiert die nächste Bahnmitte.

- Neue 4K-Fototexturen für Asphalt, Gras, Erde und Fels. Die Randstreifen der Landstraßen, Rollwege und Startbahn gehen über Schotter und Erde in die Wiesen über.
- Zwei kachelbare 4K-Texturen mit sechs Detailkanälen für die Insel, den Flugplatz, den Jet und die Effekte ergänzt. Die Karte behält ihre Größe.

- Räumlicher Niederschlag mit zwei Tiefenbereichen, Wasserperlen an der Kanzel und nassem Asphalt. Fenstergröße, Vollbild und 3D-Auflösung bis 200 % im Einstellungsmenü. Die Startdatei hat keine Auflösungsparameter mehr.
- Wetter und Tageszeit vor dem Start und in der Pause wählbar. Seitenwind, Böen, Niederschlag und Gewitter mit Donner ergänzt. Positionslichter, Landescheinwerfer und zusätzliche Bahnbefeuerung helfen im Dunkeln.

## 20. Dezember 2026

- Cockpit des Naval E mit Geländekarte, getrennten Tank- und Triebwerksanzeigen, Hydraulik- und Feuerwarnungen, automatischer Beleuchtung sowie beweglichem Steuerknüppel und Schubhebel. Der freie Blick reicht weiter nach unten. Die Cockpittasten bleiben ohne Funktion.

- Tiefe Flügeltreffer können Tanks, Hydraulik und einzelne Triebwerke beschädigen. Das HUD zeigt die betroffene Seite und den Restvorrat. An den Schnittkanten sind innere Stege sichtbar.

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
