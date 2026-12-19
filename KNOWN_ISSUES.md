# Bekannte Probleme

## Im Flug

- Bäume und Gebäude haben keine Kollision. Bodenkontakt außerhalb der Bahn und das Verlassen der Karte beenden den Versuch. Mit **R** neu starten.
- Die Flughilfe fängt den Jet vor dem Gelände nicht ab. Beim Wechsel durch die Senkrechte kann die Kursanzeige um 180° springen.
- Die Peilung zeigt zur Bahnmitte. Für eine Landung muss der Jet von Hand entlang der Bahn ausgerichtet werden.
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
