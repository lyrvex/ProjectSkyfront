# Bekannte Probleme

## 27.12.2026 · Funk im Tal

Die Talpatrouillen haben keine eigenen Sprachaufnahmen. Text und vorhandenes Funksignal begleiten ihre Aufträge. Die Zeit zum Spieler berücksichtigt keine Kurven, Hindernisse oder Geschwindigkeitsunterschiede. Schnelle Jets können einen Begleiter abhängen. Die Begleiter weichen Gefahren aus, eine lückenlose Kollisionsvermeidung ist nicht nachgewiesen. COM 2 übernimmt ausschließlich regionale Luftkontakte.

## 27.12.2026 · Schnellstart und Startplatzwahl

Ein veraltetes oder fehlendes Spielpaket führt weiterhin zum langsameren Start über den Editor. Bei einem Wechsel des Spielcodes auch das Editor-Modul neu bauen. Eine laufende Instanz wird nicht gewaltsam beendet. Die Ursache des früher beobachteten Hängers nach dem Schließen ist offen. Die Messungen ohne Ton decken keine Probleme bei der Initialisierung von Audiogeräten ab.

## 27.12.2026 · Flugplätze, Versorgung und Höhenradar

Die frühere Auswertung akzeptierte nur 18 Modelle. Mit dem größeren Paket musste auch der Lader auf 31 Module erweitert werden. Ein älterer Test für Reed nahm einen hohen Tank an. Er prüft nun sowohl das Passieren in acht Metern Höhe als auch den Treffer auf den flachen Behälter. Die höheren Hauptplatztanks bleiben in acht Metern Höhe erreichbar.

Die Kollisionskörper der geöffneten Hallen bilden Seitenwände, Rückwand und Dach vereinfacht ab. Kleine Geräte, Türen und Streben haben keine einzelnen Kontaktflächen. Die Reichweitenkreise auf F8 sind Maximalwerte. Wetter und Berge können den tatsächlichen Bereich verkleinern. Die Schäden haben keine dauerhafte Speicherung über eine neue Partie hinweg.

Vor diesem Build hielten drei ältere Spielprozesse nach dem Schließen ihrer Fenster die Moduldatei noch über eine Stunde offen. Die drei Protokolle zeigten jeweils die Beendigung des Spiels und das Herunterfahren der Wiedergabe. Die verbliebenen Prozesse wurden nach Prüfung der Prozessdaten beendet. Die genaue Ursache ist noch ungeklärt.

Beide eigenen Sichtläufe und der separate Waffentest wurden nacheinander ausgeführt und regulär beendet. Die Tests liefen ohne Ton und erlauben keine Aussage zur Klangqualität.

## 27.12.2026 · Wetterradar und Sichtlinien

Die bisherige 25 × 25-Abtastung konnte den kompletten Tornadokern zwischen zwei Punkten verlieren. Das neue Raster erfasste in 64 Durchläufen jedes Zentrum. Die Ascheberechnung nahm 1.800 m an. Die Höhe am tatsächlichen Austritt beträgt 2.364,2 m. Das erste Kompilieren stieß auf einen verdeckten Variablennamen und sechs Testaufrufe ohne Wetterdaten. Beides korrigiert und erneut geprüft.

WX ist eine Wettersimulation mit vereinfachter Rückstreuung. Die farbige Karte zeigt die ganze Luftsäule. Eine Wolke weit über dem Flugzeug kann danach auf der Karte sichtbar sein und die aktuelle Sichtlinie frei lassen. Die Wolkenschicht der Engine, die Laufzeit des Render-Uploads und die Wirkung bei 4K sind im Spiel noch nicht abgenommen.

## 27.12.2026 · Rauchspur, Mündungsfeuer und Stereoton

Die Spur nutzt gestaffelte transparente Flächen und eine Näherung für Sonnenlicht. Die Flamme hat einen flackernden Rand. Die optische Brechung des dahinterliegenden Bildes und ein volumetrischer Abgasstrahl sind noch offen. Das Spektrum der eigenen Synthese wurde separat gemessen. Aus den Referenzvideos ist keine Übereinstimmung der Lautstärke oder des Klangs ableitbar.

## 27.12.2026 · Visier und Cockpitinstrumente

Die alte Neigungsleiter wandelte den bereits im Bogenmaß vorliegenden Winkel nochmals ins Bogenmaß um. Die korrigierte Umrechnung wird bei ±30 und ±90 Grad geprüft. Die erste Sichtbarkeitsgrenze blendete das Naval-E-Visier bei 960 × 540 vollständig aus. Die Grenze wurde korrigiert und der Frontalblick aller sechs Testformate geprüft. Unreal verwendet nun StringCast für die Vektorschrift. Ein vorheriger Build scheiterte am nicht vorhandenen Typ FTCHARToANSI. Die reale Lesbarkeit und die Kosten der zusätzlichen Striche sind offen.

## 27.12.2026 · Luftverkehr im Flusstal

Die regionale KI hat einen eigenen Flugplan. Funkpartner im Inselverband verwenden weiterhin die drei Kernplätze. Patrouillen im Tal lösen kurze Begegnungen über simulierte Treffer auf. Transit, Kurven und Rückkehr folgen vereinfachten Wegpunkten. Die Stichproben zu Bodenabstand und Bahnvorrang garantieren keine Kollisionsfreiheit in allen Spielsituationen.

## 27.12.2026 · Geprüfte Übergänge

Der Hangar konnte einen Inselauftrag in der Eroberung markieren, ohne ihn zu starten. Die Auswahl wechselt nun ausdrücklich den Modus. Ein fehlender regionaler Modellexport sperrt den entsprechenden Start. Der KI-Anflug benutzt ein vereinfachtes Höhenprofil. Nach dem geraden Steigflug bleibt die Rückkehr zum Einflugpunkt kinematisch.

Der erste Build des neuen Menüs scheiterte mit C2065 an einer außerhalb des Hangars definierten Mausabfrage. Die Positionsabfrage sitzt jetzt direkt neben der Hangarbedienung.

## 27.12.2026 · Grenzen des geprüften Stands

Der Träger benutzt eine ebene Deckfläche mit automatischer Seilerkennung und ohne animierten Fanghaken. Schiffsgang bei hohem Seegang fehlt. Die regionale Eroberung und die drei Inselplätze haben getrennte Einsatzlogik. USB erfordert passende Achsen und wurde ohne angeschlossene Hardware gebaut. Wolkenbedeckung wird nach einem ungültigen Wurzelwert im Wettertest begrenzt. Alle elf Vorgaben bestehen den Wiederholungstest. Der Windows-Build belegt weder Bildqualität noch Eingabeverhalten.

## Bisherige Befunde

## 26.12.2026 · Regionale Simulation

Die sechs neuen Plätze haben eigene Bestände und vereinfachte Besitzwechsel. KI-Flugpläne, Funkziele und Frachtaufträge verwenden weiterhin die drei Inselplätze. Die Kolonnen folgen festen Straßen mit rechtwinkligen Abzweigungen. Schäden an einer Kolonne betreffen alle drei Fahrzeuge. Bei Neustart ohne ausreichenden Bestand am gewählten Außenplatz erfolgt der Rückfall auf Central. Die Karte M zeigt nur den Kernbereich, F8 zeigt die Region.

Träger und Hafen sind sichtbare Modelle. Deckbetrieb, alle Kollisionsflächen an den neuen Industriebauten und eine durchgehende Bahnlogistik fehlen. Die Gruppe mit 16 frei belegbaren Buchstabentasten und der linke Gamepad-Stick decken noch keine vollständige HOTAS-Steuerung ab. Das Wetter, die Auflösung und die Sichtbarkeit im Cockpit sind im Spiel ungeprüft.


## 26.12.2026 · Ungeprüfte Darstellung und Grenzen

Keine Spiel- oder Unreal-Bildtests nach dem Umbau. Sicht durch die HUD-Öffnung, Ablesbarkeit der kleinen Ziffern, Abdeckung durch die Blenden und Anzeigen im freien Blick kontrollieren. Die Arbeitsansicht in Blender zeigt keine Live-Instrumente. Keine Messung der 4K-Leistung oder der Ladezeit. 80 km bezeichnet den nutzbaren Raum. Die Hauptorte bleiben auf der Zentralinsel.

Die Wettermodelle nutzen parametrisierte Zellen, bestehende Unreal-Wolken, Nebel und Partikel. Tornadoschaden, Flugabwehr, Flares, Munitionsarten und akustische Annäherungen sind vereinfachte Spielregeln. Das Youtube-Material war für die Analyse nicht erreichbar. Kein Abgleich mit realen Tonspuren. Die erste Konvertierung und der Betrieb der Fremdmodelle bleiben lokal.


## Einsatzmodus am 23. Dezember

- Die KI verwendet vereinfachte Flugbahnen und Schadenswerte. Je Flugplatz erhält eine KI exklusiven Zugang zur Bahn. Es gibt keine allgemeine Kollisionsphysik zwischen Flugzeugen. Die Warteschlange berücksichtigt den Spieler am Boden bei der Vergabe, kann einen laufenden Anflug beim Einrollen aber nicht absichern.
- Die Funkantworten sind Text mit Quittungston. Die Karte zeigt die nächste Flugstrecke und begrenzt die Position am Rand. Die Missionsziele sind vorgegeben. Verbrauch und Reparaturen gelten für den laufenden Einsatz.
- Atlas und Texaco verwenden das neue Transportmodell. Der Spieler verwendet bei Lieferungen dasselbe Transporter-Außenmodell, aber weiter das Cockpit, Flugmodell und Kollisionsmodell des Naval E mit reduziertem Schub und ohne Nachbrenner oder Waffen. Die Frachtmissionen verwenden keine eigene Frachtflugphysik. STOL verwendet die beschädigte Westbahn. Es gibt keine gesonderte Schotterpiste, keine Beladungsanimation und keine Schlauchsimulation. Bodenfahrzeuge und Radar stehen stellvertretend für größere Verbände. Gebäudeschäden und dauerhafte Krater fehlen.

## Im Flug

- Waffentraining mit einer geradeaus fliegenden Drohne. Gegner-KI ist nur im Einsatzmodus aktiv. Die Kulisse bleibt intakt. Die Waffengeräusche sind synthetisch und bleiben trotz Cockpitfilter mono. Die Salve fasst schnelle Einzelimpulse akustisch zusammen. Der Zähler folgt den simulierten Schüssen. Rauch und Funken sind kurze grafische Effekte. Seitenwind verfrachtet den Rauch noch nicht. Nach dem Materialwechsel fehlten beim ersten Grafiklauf vorübergehend Start- und Trefferwolke. Mit warmem Cache waren beide sichtbar. Der zusätzliche Zündkern ist in der letzten Aufnahme schon an der Schiene sichtbar. Der durchscheinende Dunst kann verzögert einsetzen. Kaltstart an einem anderen PC prüfen.

- Die freie Kamera nach dem Absturz prüft die Geländehöhe. Sie kann durch Gebäude und Trümmer fliegen. Aus dem Cockpit kann der erste Blick durch Rauch verdeckt sein. Mit S zurückfliegen und die Leertaste drücken, um das Wrack wieder anzuvisieren.

- Beim ersten Grafiktest nach der Materialerstellung fehlte der frühe Feuerball. Beim zweiten Durchlauf war er sichtbar. Beim ersten Start auf einem anderen Rechner erneut prüfen.

- Die Kollisionsformen für Bäume, Hangars und Tower sind vereinfacht. Einzelne Äste und kleine Gebäudedetails können vom sichtbaren Umriss abweichen. Der Flügelschnitt hängt vom Treffer ab. Bei vollständigem Zerfall sind die Schnitte vorgegeben. Trümmer reagieren auf Gelände und Gebäude, können sich aber gegenseitig und Baumstämme durchdringen. An Hängen kann ein Teil über dem Boden schweben oder darin versinken. Die Auswirkungen auf die Flugeigenschaften sind angenähert. Die Bruchflächen am Flügel sind vereinfachte Stege. Spalten und Überlappungen an Scharnieren sind möglich. Die Restspannweite bestimmt Leck, Hydraulikschaden und Triebwerksausfall. Direkte Rumpftreffer führen weiter zum Totalschaden. Der Brand klingt von selbst ab. Eine Treibstoffleitung zwischen den beiden Seiten, eine Löschanlage und ein separates Hydrauliknetz fehlen. Bei einem Triebwerk ist der Nachbrenner gesperrt. Beim Übergang zum Totalschaden verschwinden bereits abgetrennte lose Teile. Graslandungen sind möglich. Auf Gras kann das Fahrwerk bereits über 4 m/s Sinkrate einknicken, auf Asphalt über 6 m/s. Mit **R** neu starten.
- Die Flughilfe fängt den Jet vor dem Gelände nicht ab. Beim Wechsel durch die Senkrechte kann die Kursanzeige um 180° springen.
- Die Peilung zeigt zur Bahnmitte. Für eine Landung muss der Jet von Hand entlang der Bahn ausgerichtet werden.
- Beim Grafiktest mit Bildaufnahme am 22.12. erreichte PanelHUD auf der GTX 1070 zweimal mehr als 33 ms pro Bild, maximal 426,70 ms in 39 Frames. Im freien Flug ohne Aufnahmen nachmessen.

- Der Pilot im Außenmodell hat eine feste Sitzhaltung. Hände und Kopf sind nicht animiert. Bei der ersten Einblendung des Cockpits erschien im Grafiktest kurz ein graues Ersatzmaterial. Beim Test wird die Sicht jetzt früher aktiviert. Den ersten Sichtwechsel auf weiterer Hardware prüfen.

- Die Karte im Cockpit zeigt eine vereinfachte Geländeübersicht. Kleine Hindernisse sind darauf nicht erkennbar. Schalter und Tasten sind bewusst ohne Funktion. Die Spiegel bleiben Attrappen. Bei schrägem Blick kann der projizierte Text auf den Anzeigen verzerrt wirken.

## Grenzen des Prototyps

- Wetter ist eine vereinfachte Simulation. Seitenwind verschiebt die Flugbahn, Böen verändern die Steiggeschwindigkeit. Regentropfen, Sterne und Blitz bestehen aus Geometrie im Spielraum. Die Regentropfen sind keine vollständige Flüssigkeitssimulation. Es gibt keine Einzelkollision für jeden Tropfen. Die Spritzer werden auf der Bahn erzeugt und die Tropfen auf der Kanzel folgen einer vereinfachten gewölbten Fläche. Die Bahn hat keine eigene Nassreibung.

- Das Flugmodell ist vereinfacht. Der Übergang vom freien Flug zum bodennahen Anflug braucht weitere Tests. Fahrwerk und Steuerflächen haben keine eigene Kraftberechnung.
- Beim Laden trat vor dem ersten Spielton einmal ein leerer Audiopuffer auf. Im restlichen Testprotokoll trat der Fehler nicht erneut auf.
- Die Pause hält die Flugbewegung an. Die Grafikkarte rendert die Szene weiter.
- Am Bergkamm und an der Küste ist das Geländeraster stellenweise sichtbar. Wellen und Brandung verändern nur das Material.
- Nach Materialänderungen waren beim ersten Laden vorübergehend Ersatzmaterialien sichtbar. Der Grafiktest wartet auf die Shader. Der normale Kaltstart ist noch zu prüfen.

## Ausstehende Prüfungen

Am 20.12. um 19.05 Uhr vor dem Systemumbau protokollierte Unreal eine SharedPointer-Assertion im Engine- und Slate-Aufrufpfad. Auslöser ungeklärt. Bei weiteren manuellen Menü- und Fensterwechseltests auf Wiederholung achten.

Die bisherigen Tests belegen keine dauerhaft stabilen 60 FPS im normalen Spiel. Die Menütests simulieren die Auswahl und schreiben keine Einstellungen auf die Festplatte. Ein echter Mac-Test und die Prüfung eines gepackten Builds stehen aus.

[Offene Aufgaben](NEXT_TASKS.md) · [Bisherige Tests](PROJECT_STATUS.md)
