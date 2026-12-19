Phase 0 begonnen. System geprüft, Projektbaum, Arbeitsregeln und Designunterlagen aus der Übergabe erstellt.
UE-Grundprojekt mit Build-Skript angelegt.
SF-22 Testmodell und C++-Test ergänzt.
Ersten Längsflugtest bestanden. Einmaligen Build nach Epic-Registrierung vorbereitet.
Steam als mögliche Plattform in Arbeitsregeln und Roadmap aufgenommen.
Werkzeugwahl für 3D-Modelle flexibel gehalten.
19.12.2026 · UE 5.7.4 kompiliert das Modul. Platzhalter-Flugfeld, SF-22, HUD und Steuerung integriert. C++-Test und automatischer UE-Landeflug erfolgreich.
Grafischer Start und HUD auf der Startbahn geprüft.
19.12.2026 · Maussteuerung mit Richtungspfeil ersetzt Nicken per Pfeiltaste. Neigung der Flügel für Rechts- und Linkskurven korrigiert. Tests/Mouse.cpp und automatischer UE-Start samt Landung mit simuliertem Maus-Stick bestanden.
Nickwirkung im Stand deaktiviert und Darstellung von Heck und Flügeln in Bodennähe begrenzt.
19.12.2026 · 0.2 Flugmodell und Inselkarte integriert. Regressionstest in UE bestanden.
19.12.2026 · Wärmere tief stehende Sonne, Himmelslicht, Wolken und Dunst. Vergleichstest für Boden und Küste.
19.12.2026 · 4 prozedurale Materialien, geglättetes Gelände, gestaffelte Baumkronen, Satteldächer, neue Turmverglasung und Aufsetzzonen. Vergleichstest ohne HUD, Renderthread-Messung mit Median und p95.
19.12.2026 · SF-22 v2 mit 36 Düsenlamellen, Fahrwerk, gefasten Flächen, getönter Haube und vier eigenen Materialien. Fahrwerk vorläufig unter 25 m über Grund sichtbar. Flugmodell unverändert.
19.12.2026 · Schubabhängiges Glühen der Düsen und Nachbrenner. Zwei zusätzliche Testkameras mit Blick auf die Räder und einem simulierten Kurvenflug. Frühere Vergleichsperspektiven beibehalten.
19.12.2026 · Zwei eigene Blender-Nadelbäume, gemischte Haine und Einzelbäume mit variierenden Abmessungen, Nadelfarben und Astkonturen. TestVisual archiviert Baumzahlen.
19.12.2026 · Wassertiefe aus dem Geländeraster, Wellennormalen, Schaum, Sand und Dunst überarbeitet. TestVisual.ps1 sichert eine fünfte Kamera an der Küste.
19.12.2026 · Vorfeld und Bahn mit Oberflächenabrieb, Leitlinien und Randfeuern. Sechs nummerierte Hangars mit dreieckigen Giebeln, Blechfassaden, Fenstern, Türen und Pollern. Eigene Vergleichskamera für das Vorfeld.
19.12.2026 · SF-22 v3 mit neuem Rumpfprofil, Lufteinlässen, transparenter Kanzel, Sitz, Instrumentenattrappen und weiteren Fahrwerksteilen. Kamera Canopy ergänzt.
19.12.2026 · Full-HD-Grafikprüfung mit PNG-Größenkontrolle, längerer Kreisbahn und Auswertung langsamer Einzelbilder ergänzt. Sichtbare Farbgrenzen der Geländedreiecke korrigiert, Fels, Gras und Bahnrand verfeinert. README auf SF-22 v3 aktualisiert.
19.12.2026 · Skalierbare Instrumente für Kurs, Richtung zur Bahnmitte, Geschwindigkeit, Höhe, Schub und Sinkrate. Höhenwarnung und zusätzliche Grafikprüfungen mit aktivem HUD.
19.12.2026 · Fahrwerk animiert. Maussteuerung mit Senkrechtflug, direkteren Kurven, mitrollender Kamera und Gesamtgeschwindigkeit im HUD. Zwei neue Manöver im Grafiktest.
19.12.2026 · Ziehen in Schräglage verstärkt die Kurve und erhöht bei hoher Last den Geschwindigkeitsverlust. C wechselt zwischen Außenansicht und einem ersten 3D-Cockpit mit drei Live-Anzeigen.

19.12.2026 · SF-22 v4 mit detaillierteren Flügeln, Einlässen und Leitwerken. Eigene Blender-Innenansicht mit drei aktualisierten Displays, grüner Kurs- und Fluglageanzeige, gewölbtem Rahmen und Konsolen. Freier Blick mit rechter Maustaste und einstellbare Entfernung außen. L erlaubt kontinuierliches Nicken durch den Scheitelpunkt. Bergkämme, Waldverteilung, Felder, Straßen und Kondensation über den Tragflächen ergänzt. Automatische Tests um freie Sicht, Rückenflug und Abfangen erweitert.

19.12.2026 · Naval E mit neuem Blender-Außenmodell, 4K-Lackierung, Pilot, Cockpit, beweglichen Höhenleitwerken, separaten Rädern und Trägern unter den Flügeln. Sonnenlicht und Haubenreflexion angepasst. Looping per Maus, gedämpfter Kurvenwechsel und gleichzeitiges Drücken und Rollen. Tests für die unteren Diagonalen und durchgehenden Looping hinzugefügt.

19.12.2026 · Nickbefehl von seitlicher Last getrennt. Der Jet kann in einer bereits geflogenen Steilkurve sichtbar die Nase senken. Verfolgerkamera, Lageanzeige und Empfindlichkeit am seitlichen Anschlag angepasst. Regressionstests für kurze Eingaben und Gegensteuern ergänzt.

19.12.2026 · Die bisherige Rollgrenze entfällt. Maus und A/D steuern die Drehgeschwindigkeit. Volle Rollen, Rückenflug, positive und negative Loopings sowie kombinierte Manöver sind möglich. Q/E wirken in der Luft als Seitenruder. Luftwiderstand, Nachlauf, Kamera, Bodenkontakt und die automatische Manöverprüfung wurden angepasst.

19.12.2026 · Mauspfeil und Steuereingabe gedämpft. Sofortige Zentrierung beibehalten. Bewegliche Querruder und Vorflügel eingebaut. Zeitverlauf, gegensinnige Steuerbefehle und Wing-Export im visuellen Test ergänzt.

20.12.2026 · Überspringbares Intro, Startmenü, Steuerungshilfe und Flugpause mit Rückkehr zum HUD ergänzt.

20.12.2026 · 0.3 · Prozeduraler Sound mit eigener Menümusik, Triebwerk, Nachbrenner, Fahrtwind, Fahrwerk, Bodenlauf, Aufsetzen und Warnsignalen. Einstellungen für drei Lautstärken, Maus und Renderauflösung. Ton in beiden Startdateien aktiv.
