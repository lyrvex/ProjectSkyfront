# Bekannte Probleme

## Im Flug

- Die freie Kamera nach dem Absturz prüft die Geländehöhe. Sie kann durch Gebäude und Trümmer fliegen. Aus dem Cockpit kann der erste Blick durch Rauch verdeckt sein. Mit S zurückfliegen und die Leertaste drücken, um das Wrack wieder anzuvisieren.

- Beim ersten Grafiktest nach der Materialerstellung fehlte der frühe Feuerball. Beim zweiten Durchlauf war er sichtbar. Beim ersten Start auf einem anderen Rechner erneut prüfen.

- Die Kollisionsformen für Bäume, Hangars und Tower sind vereinfacht. Einzelne Äste und kleine Gebäudedetails können vom sichtbaren Umriss abweichen. Der Flügelschnitt hängt vom Treffer ab. Bei vollständigem Zerfall sind die Schnitte vorgegeben. Trümmer reagieren auf Gelände und Gebäude, können sich aber gegenseitig und Baumstämme durchdringen. An Hängen kann ein Teil über dem Boden schweben oder darin versinken. Die Auswirkungen auf die Flugeigenschaften sind angenähert. Der Schnitt am Flügel ist offen. Der Rumpf hat noch keine getrennten Systeme für Triebwerke, Tanks und Hydraulik. Beim Übergang zum Totalschaden verschwinden bereits abgetrennte lose Teile. Außerhalb der Bahn gilt für festen Boden ein vereinfachtes Grasmodell. Das Fahrwerk federt nur als Einheit. Die einzelnen Räder folgen Unebenheiten nicht separat. Wasser, heftige Bodenaufpralle und das Verlassen der Karte beenden den Versuch. Mit **R** neu starten.
- Die Flughilfe fängt den Jet vor dem Gelände nicht ab. Beim Wechsel durch die Senkrechte kann die Kursanzeige um 180° springen.
- Die Anflughilfe zeigt nur den geraden Endanflug. Sie prüft keine Hindernisse. Weiter als 3,5 km vor der Schwelle können Berge über den verlängerten Gleitpfad hinausragen.
- Cockpitschalter und Spiegel sind Attrappen. Bei schrägem Blick kann der projizierte Text auf den Anzeigen verzerrt wirken.

## Grenzen des Prototyps

- Das Flugmodell ist vereinfacht. Der Übergang vom freien Flug zum bodennahen Anflug braucht weitere Tests. Fahrwerk und Steuerflächen haben keine eigene Kraftberechnung.
- Beim Laden trat vor dem ersten Spielton einmal ein leerer Audiopuffer auf. Im restlichen Testprotokoll trat der Fehler nicht erneut auf.
- Die Pause hält die Flugbewegung an. Die Grafikkarte rendert die Szene weiter.
- Am Bergkamm und an der Küste ist das Geländeraster stellenweise sichtbar. Wellen und Brandung verändern nur das Material.
- Nach Materialänderungen waren beim ersten Laden vorübergehend Ersatzmaterialien sichtbar. Der Grafiktest wartet auf die Shader. Der normale Kaltstart ist noch zu prüfen.

## Ausstehende Prüfungen

Die bisherigen Tests belegen keine dauerhaft stabilen 60 FPS im normalen Spiel. Die Menütests simulieren die Auswahl und schreiben keine Einstellungen auf die Festplatte. Ein echter Mac-Test und die Prüfung eines gepackten Builds stehen aus.

[Offene Aufgaben](NEXT_TASKS.md) · [Bisherige Tests](PROJECT_STATUS.md)
