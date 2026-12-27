# Projektstand · 27. Dezember 2026

## 27.12.2026 · Funk im Tal

Der Talverband hat einen eigenen Funkkanal. Im Cockpit eines laufenden Einsatzes öffnet V den Funk und 6 wechselt den Kanal. Die Patrouillen nehmen Aufträge an, prüfen Treibstoff, Zustand und Munition, weichen vorübergehend aus und schließen wieder auf. Die bisherigen Inselbefehle bleiben auf COM 1 verfügbar. Die Bedienung steht im [Flughandbuch](Documentation/Flughandbuch.md).

Die Windows-Builds für Spiel und Editor, die 29 Einzelprogramme, Einsatzsimulation und Exportprüfungen bestanden. Das erweiterte Programm RiverFlights prüfte danach zusätzlich fünf Kurvenflüge mit drei Begleitern über je 120 Sekunden einschließlich Ausweichen und Wiederaufschließen. In den geprüften stabilen Abschnitten lag der Abstand zum Sollpunkt unter 30 m und zu den anderen Begleitern über 60 m. Das ist keine Zusicherung für beliebige Manöver.

Im Test mit dem Spielpaket bestätigte Falke 2 die Formation. Zehn Bilder einschließlich Funkfenster wurden erstellt und der Test meldete Abheben nach 532,3 m. Die separate Startprobe meldete 5,2 s bis zur Menüanzeige ab Prozessaufruf. Der Waffenlauf bestand alle neun Prüfungen. Die Tests waren stumm und die Funkanforderung wurde automatisch ausgelöst.

## 27.12.2026 · Schnellstart und Startplatzwahl

Der Desktop-Starter Skyfront.cmd öffnet jetzt die geprüfte Windows-Version ohne Editor und ohne vorgeschaltete Kamerafahrt. Im Vergleich auf demselben PC mit HDD brauchte der bisherige Weg über den Editor mit Intro 181,321 s. Die drei direkten Läufe brauchten 5,297 s, 4,849 s und 4,822 s. Gemessen wurde vom Aufruf des Starters bis zum ersten Zeichnen des Hauptmenüs, mit sichtbarem Fenster und ohne Ton. Die Messreihe hatte keinen Neustart des PCs zwischen den Läufen. Caches und Plattenlast beeinflussen die Ergebnisse. Beide Wege verwendeten die neue Geländeberechnung.

Windows-Spiel und Editor wurden gebaut. Die 29 C++-Programme, Einsatzsimulation und Exportprüfungen liefen durch. Beim Versuch eines zweiten Starts erkannte der Starter die laufende Instanz. Im Paket bestanden alle neun Waffentests. Die Flugprobe erzeugte für beide Cockpits je neun Ansichten, darunter die [Startplatzkarte](Documentation/Startplatzwahl.png). Das simulierte Abheben blieb bei 532,3 m.

Bei der Ausgabe in Full HD wurden im Wettertest 48,4 FPS gemessen, mit dem optionalen Profil 58,6 FPS. Bei 3.840 × 2.160 waren es 15,2 bzw. 36,4 FPS. Das Profil verwendet 75 % der horizontalen und vertikalen 3D-Auflösung und reduziert Schatten- und Wolkendetails. Gemessen wurden kurze Renderabschnitte auf der GTX 1070 unter DirectX 11 ohne Ton und ohne sichtbares Fenster. Die Werte sind keine Garantie für längere Einsätze.

## 27.12.2026 · Flugplätze, Versorgung und Höhenradar

Die vier großen Talbasen haben jetzt je acht offene Hallen und Schutzbauten. Auf Reed und Slate stehen kleinere Feldwerkstätten, Funkcontainer, Zelte, ein Radarwagen und niedrige Treibstoffbehälter. Umspannwerk, Führung, Munitionslager, Flugabwehr und Radar sind einzeln ansprechbar. Ausfälle wirken sich auf die Einsatzbereitschaft und die Dauer des Bodenservice aus. In der Eroberung zeigt F8 zusätzlich vier Höhenstationen mit Reichweitenringen.

Der Blender-Export enthält 31 Module, 169 Materialabschnitte und 59.532 Dreiecke. 6.068 Geländepunkte unter den Höhenstationen und 60 einzeln abschaltbare Anlagen wurden geprüft. Der vollständige Lauf bestand 29 C++-Programme, die Einsatzsimulation und die Datenprüfungen. Beim Abhebetest mit Ziehen ab 75 m/s hob der Jet nach 379,8 m ab, bei 90 m/s nach 532,3 m. Die Startwerte sind Simulationsergebnisse.

Der Ordner Spiel verweist direkt auf das Projekt. Die Tastaturbelegung und die Bedienung von F2, F3, F8 und der WX-Anzeige stehen im [Flughandbuch](Documentation/Flughandbuch.md). Die neue Cockpitvariante bleibt lokal. Beim Wiederherstellen aus dem Repository steht das Naval-E-Cockpit zur Verfügung.

Der Windows-Build und zwei stumme Spielprüfungen mit DirectX 11 waren erfolgreich. Beim ersten Durchgang ragten Kreise über F8 in die Platzliste. Nach Begrenzung auf die Karte und der Korrektur kleiner MFD-Zeilen entstanden acht Aufnahmen mit 1.280 × 720 Pixeln. Die letzte zeigt nach simuliertem Abheben bei 532,3 m eine Höhe von 55,3 m. F8 zeigt den Hurrikan und die vier Höhenstationen. Im separaten Waffenlauf mit 1.920 × 1.080 Pixeln bestanden alle neun Prüfungen, darunter Zielerfassung, Rakete, Kanone, Außenlast, leerer Vorrat, Rücksetzen und Schienenstart. Der Lauf erzeugte 21 lokale Aufnahmen.

### Stand der sechs Bereiche

| Bereich | Umgesetzt | Offene Abnahme und Grenzen |
| --- | --- | --- |
| Cockpit | Lokaler Blender-Import, sechs Anker, zwei Cockpitvarianten, Glasbegrenzung und MFD-Karte | Lesbarkeit über alle Blickwinkel und Auflösungen prüfen. Die lokale Variante bleibt separat. |
| Effekte und Ton | Zwei Startfolgen, Rauch, Licht, Kondensation und eigene Stereo-Synthese | Bildbrechung der Abgase, ausführlicher Hörvergleich und Abnahme bei Nacht fehlen. |
| Einsatz | Insel- und Regionalflüge, Funk am Inselverband, Formationen, Ausweichplätze und Nachschub | Regionalpatrouillen haben einen eigenen vereinfachten Flugplan. Kollisionsfreiheit für alle Fälle ist offen. |
| Gelände | 80 × 80 km, Randbereich, neun Plätze, drei Brücken, Höhenstationen und Träger | Durchgängige Schienenverbindungen, Straßenkurven und zusätzliche Küstendetails fehlen. |
| Menü | F2, F3, vier Szenarien, Flugzeugwahl und sechs Stationen | Der Hangar fasst die Schritte auf einer Seite zusammen. Weitere Hardwareprofile und ein großer separater Kartenbildschirm bleiben offen. |
| Wetter | Elf Einstellungen, WX, Gefahren, Turbulenz und Sensorwirkung | Vollständige mehrschichtige Unwetter, Seegang und 4K-Leistung sind weiter zu prüfen und auszubauen. |

## 27.12.2026 · Wetterradar und Sichtlinien

Das rechte Instrument und F8 zeigen dieselbe farbige Wetterlage mit 250 m pro Bildpunkt. Die Zellen bewegen sich über das Tal. Im Hurrikan ist das Auge sichtbar, beim Tornado lässt sich der Haken verfolgen. Vulkanwolke und Triebwerkssimulation beginnen jetzt auf derselben Geländehöhe. Sensoren prüfen den Weg durch die Luft zwischen zwei Flugzeugen. Das wirkt auch auf KI und bodengebundene Flugabwehr. Blitz und Donner verwenden eine feste Position im Gelände.

Windows-Build, 28 separate Programme, Einsatzsimulation und Exportprüfungen erfolgreich. 64 wandernde Tornadokerne und Haken erkannt. 4.180 Sichtlinien, 72 Windrichtungen sowie elf Boden- und fünf Wolkenblitze geprüft. 5.940 Anflugproben ergaben 5.104 freie Anflüge und 242 reine Anflugsperren bei offener Startbahn. Die Karte im [Flughandbuch](Documentation/Flughandbuch.md) ist eine Testgrafik. Spiel und Editor blieben geschlossen.

## 27.12.2026 · Rauchspur, Mündungsfeuer und Stereoton

Beim Start folgen der kurze Lichtimpuls und der helle Kern der Düse. Nach der Trennung bleibt die Spur in der Luft, driftet mit dem Wind und reagiert auf Tageslicht und Regen. Die Kanone hat ein kurzes flackerndes Mündungsfeuer, abziehendes Gas und ein durchgehendes mechanisches Geräusch. Auslöser und Motor sind im Stereobild auf der Seite der Station zu hören. Die Tonhöhe folgt der relativen Bewegung. Die Flügelspitze schwingt nach dem Start kurz nach.

Windows-Build, 23 Einzelprogramme, Einsatzsimulation und beide Datenprüfungen erfolgreich. Der Test erzeugt eine neunsekündige Stereo-Hörprobe in Builds/FlightEffects.wav. Spiel und Editor blieben geschlossen.

## 27.12.2026 · Visier und Cockpitinstrumente

Die dünne Vektorschrift und alle HUD-Symbole laufen jetzt durch dieselbe Begrenzung auf dem Glas. Das gilt auch beim Blick zur Seite und für das mitgelieferte Naval-E-Cockpit. Die Neigungsleiter verwendet Grad, der Flugwegmarker berücksichtigt die seitliche Drift. Zielentfernung und Warnungen besitzen eigene Positionen. Auf den Instrumenten folgen Schrift und das gerasterte Kartenbild der Perspektive des Panels.

Die Prüfung des lokalen Blender-Exports bestätigte sechs Ankerpositionen und 1.089 Strahlen innerhalb der optischen Fläche. Der C++-Test deckt 7.068 Projektionen beider Cockpits in sechs Auflösungen und unterschiedlichen Blickrichtungen ab. 3.324 Ansichten zeichneten insgesamt 984.394 Striche innerhalb des Glases. 3.744 Ansichten lagen außerhalb oder waren zu schmal. Für die Standprobe im [Handbuch](Documentation/Flughandbuch.md) kamen die Striche direkt aus dem Test. Windows-Build und alle 22 Testprogramme bestanden. Keine Aufnahme aus dem Spiel.

## 27.12.2026 · Luftverkehr im Flusstal

Im Einsatz fliegen bis zu sechs Patrouillen und zwei Atlas-Transporter zwischen den sechs Regionalplätzen. Eine eigene Warteschlange koordiniert Start, Endanflug und Rollverkehr je Bahn. Die Transporte belasten den Abflugplatz und bringen Treibstoff, Munition und Teile zu den kurzen Bahnen. Die Ostseite kann auf eigenen Bahnen wieder Schub geben. Das MFD färbt Kontakte und Plätze aus Sicht des gewählten Teams ein.

Der Windows-Build und die 21 eigenständigen Programme einschließlich Einsatz- und Geometrieprüfungen liefen durch. Bei klarem Wetter ergaben 20 simulierte Minuten mit beiden Zeitschritten jeweils 15 Umläufe und zwei Lieferungen. Sechs Läufe mit wechselnden Wetterlagen, Schäden und Besitzwechseln ergaben 38 Umläufe, 55 Umleitungen und 13 abgebrochene Anflüge. 42 Übergaben an den Spieler wurden geprüft. Sichtprüfung bleibt offen.

## 27.12.2026 · Wetter im Endanflug und Flugzeugwahl

Die KI der drei Inselplätze prüft fünf Punkte im Endanflug. Bei Scherung, starkem Abwind oder einer gesperrten Anflugstrecke hält sie die Anflugfreigabe zurück. Bei einem Abbruch gibt sie die Bahn frei, steigt sechs Sekunden in Bahnrichtung und sucht nach Möglichkeit einen Ausweichplatz. In 5.940 Wetterproben waren 5.199 Anflüge frei, 192 nur für Landungen gesperrt und 549 Plätze insgesamt gesperrt. 36 Anflüge mit zwei Flugzeugtypen, beiden Windrichtungen und drei Zeitschritten erreichten den vorgesehenen Aufsetzpunkt.

Im Hangar gibt es eine direkte Flugzeugwahl. Die Eroberung zeigt keinen inaktiven Inselauftrag mehr. Geprüft wurden 36 Platz- und Flugzeugwahlen, 216 Auftragswechsel und die Dauer und Stummschaltung des kurzen Menütons. Der Windows-Build und die unabhängigen Tests liefen erfolgreich. Eine Prüfung von Bild und Ton im Spiel steht weiterhin aus.

## 27.12.2026 · Resolute und Flussregion

Der Windows-Build für SkyfrontEditor (UE 5.7.4, Development) ist erfolgreich. Das Spiel blieb geschlossen. Die folgenden Punkte unterscheiden implementierte Funktionen von noch ausstehenden Prüfungen.

| Teil | Im Projekt | Noch zu prüfen oder auszubauen |
|---|---|---|
| 1 · Cockpit | Lokaler F-16-Import, sechs Anker, HUD-Clipping, drei Anzeigen mit Live-Daten, WX und Trägeranflug | Sitzposition, Lesbarkeit und Glasgrenzen im laufenden Spiel. Eigenes Naval-E-Cockpit als Rückfall |
| 2 · Waffen und Ton | Sofortstart an der Spitze, verzögerte Zündung unter dem Flügel, 100 Schuss/s, vier weitere Außenlasten, synthetischer Außenknall und Kondensation | Sicht und Klang in Bewegung, Hitzeflimmern und Rauch. Keine gemessene Übereinstimmung mit den Videos |
| 3 · Einsätze | Drei Kernplätze mit Funk, KI-Flügen und Fracht. Sechs weitere Plätze mit eigener Versorgung und Eroberung. Spielerbetrieb auf der Resolute | Regionale KI-Flüge und KI-Trägerbetrieb fehlen. Übergänge zwischen Insel und Tal prüfen |
| 4 · Welt | 80 × 80 km plus Rand, 400 Geländekacheln mit drei Detailstufen, drei Brücken, Konvois, Tanker, Begleitschutz und Feldzentralen | Höhenraster verbleiben im Speicher. Sichtbare Übergänge, Bodenkontakt, Bahnverkehr und Bildzeiten prüfen |
| 5 · Menü | Vier Modi, Fraktion im Tal, Schwierigkeit, drehbare Vorschau, sechs Stationen, fünf Belegungsvorschläge, Gamepad und optionale USB-Achsen | Geräteprofile, Eingaben, Bildschirmgrößen und tatsächlicher Start aus der Karte im Spiel prüfen |
| 6 · Wetter | Elf Vorgaben, Aschebelastung, Vereisung, Staubfront, Sprühwasser, WX, Startverbote und Einfluss auf Konvois | Wellen, Wolken und Trichter sind Näherungen. Keine 4K-Leistungsmessung oder fotorealistische Abnahme |

**Prüflauf** mit Tools/VerifySortie.cmd einschließlich 20 eigenständiger C++-Programme, 14 KI-Umläufen, einem Frachtflug, zwei Umleitungen und beiden Geometrieprüfungen erfolgreich. Darunter 24 Schiffskurse, 72 Fangmanöver, 5.184 Belegungen sowie die Belastung und Erholung in der Aschewolke. Der Audiotest misst beim Druckimpuls ausschließlich außen eine Signaländerung. Blender hat die vier Außenlasten separat gerendert. Bedienung und Abbildungen stehen im [Flughandbuch](Documentation/Flughandbuch.md).

## Frühere Projektstände

## 26.12.2026 · Neun Plätze und Nachschub

Der lokale Windows-Stand enthält GitHub main 8899e99 und den zuvor gesicherten Ausbau mit Cockpit, Waffen und Funk. Hinzu kommen nach 7af4f20 vier Hauptbahnen, zwei kurze Pisten, ein Straßennetz mit drei zerstörbaren Brücken, sechs Kolonnen, regionale Bestände, Industrie, ein Hafen und ein fahrender Träger. F3 erlaubt den Wiedereinstieg aus der Pause, F8 zeigt die Region. Tasten, eine Beladung und weitere Optionen sind speicherbar. [Flughandbuch](Documentation/Flughandbuch.md) und [Grenzen](KNOWN_ISSUES.md).

Win64 Development unter Unreal 5.7.4 gebaut. Beim zweiten Durchgang meldete der Compiler einen Namenskonflikt im Testkameracode von Weapons.cpp. Nach Umbenennung erfolgreich kompiliert und verlinkt. Tools/VerifySortie.cmd bestand mit 17 C++-Tests und der Einsatzsimulation. Getestet wurden unter anderem zwölf Anflugrichtungen, 144.000 Fahrzeugpositionen, alle drei Sperren, Reparatur, Einnahme, Nachschub und verringerte Radarreichweite. Der Blender-Export hat zehn Module, 59 Farbgruppen und 28.208 Dreiecke. Alle neun Pistenmarkierungen sind in der Karte vorhanden. Keine Ausführung des Spiels. Die F-16-Konvertierung bleibt lokal und ist über das versionierte Skript reproduzierbar.


## 26.12.2026 · Flight Deck, erster Ausbau

Lokale F-16-Instrumente auf dem Naval E, projiziertes HUD, WX-Anzeige, Hangar und weitere Einstellungen, zwei Startsequenzen, neue Wettervorgaben und [80-km-Karte](Documentation/Theater.png). Die drei bestehenden Flugplätze und die bisherigen Modelle bleiben erhalten. Siehe [Bedienung](Documentation/Flughandbuch.md), [Quellen](ASSET_REGISTER.md) und [offene Aufgaben](NEXT_TASKS.md).

Win64 Development mit Unreal 5.7 erfolgreich kompiliert und abschließend als aktuell bestätigt. Das Spiel blieb geschlossen. 16 eigenständige C++-Tests und die Einsatzsimulation bestanden. Dazu gehörten 160.800 Höhenproben (höchster Messpunkt 2.688,1 m), 256 Beladungen, fünf Tonsignale, acht Bildraten für die Startsequenzen und die Trennung von Wettersperre und Bahnschaden. Die Wasserprobe bei 13/13 km schlug zunächst fehl und bestand nach dem Einbau der Bucht. Der Auslöseton war zunächst zu kurz und bestand nach längerer Abklingzeit.

Blender 5.2.3 hat das Cockpit geladen und als Arbeitsansicht gerendert. Sechs Anker, GLB-Datei, 19 Laufzeitabschnitte mit 218.989 Dreiecken sowie die Karte sind geprüft. Bild, Ton, tatsächliche FPS und Bedienung im Spiel bleiben offen. Die drei Videoverweise waren nicht zugänglich.


## 26.12.2026 · Gemeinsame Windows-Version

Der lokale Stand b6d0be3 mit Cockpitausbau, sechs Dart, Bordkanone, Wetter und Einsatzbetrieb enthält jetzt auch die Änderungen aus GitHub 8899e99 für das Hauptmenü, den manuellen Start und das Landetraining. Win64 Development erfolgreich gebaut. Der separate Einsatztest meldete OPS OK. Spielstart auf Wunsch beendet. Die gemeinsame Version wurde im Spiel noch nicht geprüft.


**Skyfront 0.3** ist unter Windows als Unreal-Editor-Build spielbar. Auf der Inselkarte kann der Naval E starten, frei rollen, Loopings fliegen und landen. Über das Start- und Pausenmenü lassen sich Wetter, Uhrzeit, Ton, Maus, Ausgabemodus und 3D-Auflösung einstellen.

[Startanleitung](README.md) · [Flughandbuch](Documentation/Flughandbuch.md) · [Nächste Aufgaben](NEXT_TASKS.md)

Die Insel, der Flugplatz und das Flugzeug verwenden jetzt [4K-Oberflächen](Documentation/Flughandbuch.md#boden-und-straßen). Das ursprüngliche 30 × 30 km große Kerngebiet enthält drei Flugplätze, zwei Orte mit zusammen 348 Häusern, Markthallen, Innenhöfen und Baumreihen. Cockpitkarte und Helmvisier führen zur nächstgelegenen Bahnmitte.

Die Landschaft enthält jetzt Mischwald an den Waldrändern, 113 Weizen- und Weideparzellen in 36 Gruppen auf beiden Seiten der Bahnen, Hecken, bewegte Gräser und Felsgruppen.

Mit **M** öffnet sich die [Einsatzkarte](Documentation/Flughandbuch.md#einsatzkarte-und-funk). Nach Annahme eines Auftrags beginnen die Flüge von Central, West und East. **V** ruft den Funk auf. **R** kehrt zum freien Training zurück. Das neue Blender-Cockpit hat eine durchgehend geschwungene Haube und geformte Konsolen.

## Zuletzt geprüfte Spielstände

| Stand | Ergebnis |
| --- | --- |
| 22.12. · Helmvisier und sechs Dart | Win64, neun Waffentests mit 21 Bildern und 25 Bilder im Flugtest mit DX11 in Full HD. Unterflügelstart, Verlust mehrerer Stationen, sechs Starts, Reset und alle Visierstufen geprüft. Bei PanelHUD zwei lange Frames. |
| 22.12. · Nachbrenner und Zündkern | Abschließender Win64-Build und acht Spieltests bestanden. 13 DX11-Bilder in 1920 × 1080, darunter fünf Düsenansichten. Zündkern direkt an der Schiene sichtbar. Audiotest mit 6,5 s Nachbrennerprobe und 11 s Waffenprobe bestanden. |
| 22.12. · Waffentraining | Win64 und acht DX11-Prüfungen mit acht Bildern in Full HD bestanden. Schienenausfall, Boden- und Hindernissperre, Erfassung, beide Treffer, leerer Vorrat und Reset geprüft. Helle Düse und graue Spur beim Abflug sichtbar, direkt beim Ablösen teils noch ausgeblendet. Vier Audiosignale und 11 s Hörvergleich geprüft. |
| 21.12. · Verteilte Felder | Win64, 614.629 Positionsproben und 18 DX11-Aufnahmen in 3840 × 2160 bestanden. Keine Rasterreste in der Draufsicht. Verlegte Tiefflugkamera 25,0 FPS über 82 Intervalle auf der GTX 1070. |
| 21.12. · Natur im Tal | Win64-Build und 17 DX11-Ansichten bei 3840 × 2160 bestanden. GTX 1070 im kurzen Tiefflug 29,7 FPS. Übergang zum flachen Weizen noch sichtbar. Kollision und automatische Landung (2,54 m/s nach 1.832 m) vor letzter Licht-, Reichweiten- und Ausrichtungsänderung geprüft. |
| 21.12. · Blender-Stadt und Flugplätze | Blender 5.2.3 erzeugte 32 Module. Win64-Build und 13 Ansichten bei 3840 × 2160 bestanden. Unreal meldet 348 Häuser in zwei Orten. Sechs Kollisionsproben, Schadensablauf und Neustart bestanden. Automatische Landung auf der Basis mit 2,54 m/s nach 1.832 m. Ein manueller Nachtflug und längere Leistungsmessungen stehen aus. |
| 21.12. · Insel und Flugplätze | Win64-Build und neun 4K-Ansichten erfolgreich. Unreal meldet drei Plätze, zwei Orte, 120 Wohnhäuser und 54.538 Bäume. Flight02 simulierte sechs Endanflüge ab 3 m Höhe und 80 m/s aus beiden Richtungen mit 2,05 m/s beim Aufsetzen und Stillstand nach 711,7 m. Automatische Unreal-Landung auf der Basis mit 2,54 m/s nach 1.832 m. Manuelle Landungen an den Nebenplätzen bleiben offen. |
| 21.12. · 4K-Oberflächen | Win64-Build und Prüfung der 20 Materialausgänge bestanden. Flight02 prüft fünf Längsschnitte am Flugplatz. Automatische Landung mit 2,54 m/s nach 1.832 m. Sieben Außenansichten vor der letzten Farbkorrektur, abschließend fünf Bodenansichten und neun Wetterszenen bei 3840 × 2160. Im Renderthread über je 87 Intervalle 38,6 FPS bei Regen am Boden, 35,0 im Gewitter und 29,8 beim Regenflug. Keine Langzeitmessung. |
| 21.12. · Grafikeinstellungen | Win64-Build und zwei Menüdurchläufe mit je sieben Bildern bestanden. Wechsel von 1600 × 900 auf 1280 × 720 im Flug und nach der Pause bestätigt. Automatische Landung mit 2,54 m/s nach 1.832 m. Der Menütest lässt die persönlichen Einstellungen unangetastet. Laden nach einem Neustart und 200 % im Vollbild sind noch manuell zu prüfen. |
| 21.12. · Wetter und UHD | Win64-Build, acht eigenständige C++-Tests und neun Bilder bei 3840 × 2160 mit 100 % Renderauflösung bestanden. Regenflug 32,8 FPS, seitlicher Cockpitblick 36,5 FPS im Renderthread über je 87 Intervalle. Automatische Landung bei ruhigem Wetter mit 2,54 m/s nach 1.832 m. Die manuelle Platzrunde mit Seitenwind und eine längere Leistungsmessung bleiben offen. |
| 20.12. · Cockpit | Win64-Build und DX11-Grafiktest mit 25 Aufnahmen bei 1280 × 720 bestanden. Archiv `Builds/Visual/20261220-193609`. [Karte und Systemanzeigen](Documentation/Flughandbuch.md) im Bild geprüft. Simulierter rechter Brand mit 62 % Tankinhalt, 35 % Gesamtschub und 5,9° seitlichem Knüppelausschlag. Automatische Landung mit 2,54 m/s nach 1.832 m bestanden. |
| 20.12. · Systeme | Sieben C++-Tests, Win64-Build und DX11-Kollisionstest bestanden. Nach zwei Treffern blieben rechts 2,67 m. [Triebwerksbrand](Documentation/EngineFire.png), Leck und Hydraulikschaden bei 35 % Restschub im Bild geprüft. Mit den Schäden aus dem Test aus 18 cm Höhe auf der Bahn aufgesetzt (2,85 m/s). Reparatur und normaler Landetest (2,54 m/s, 1.832 m) bestanden. Vollständiger einmotoriger Rückflug und Nahansicht der Stege offen. |
| 20.12. · Bedienung | Sieben Menüaufnahmen, 20 HUD-Szenen und drei Heckansichten bei 1280 × 720 bestanden. Archiv `Builds/Visual/20261220-190211`. Normale Landung mit 2,54 m/s nach 1.832 m bestätigt. |
| 20.12. · Teilverlust | Win64-Build und DX11-Test bestanden. Zwei simulierte Baumkontakte verkürzten die rechte Halbspannweite von 6,85 auf 4,67 und 2,68 m. Rechts riss auch das Höhenruder ab. Der Jet blieb im Flug. Harte Landung, Hangartreffer, freie Kamera, Neustart und Sturzflug bestanden. |
| 20.12. · Zerstörung | Win64-Build und sechs Kollisionsproben bestanden. Beim Hangartreffer kamen alle 50 Teile zur Ruhe. Neustart und anschließender Sturzflug auf die Bahn bestanden. Der gewichtete Mittelpunkt der Trümmer bewegte sich 14,33 m vorwärts. Landetest mit 2,54 m/s und 1.832 m bestanden. |
| 20.12. · Kollisionen | Win64-Build, Audiotest und sechs Kollisionsprüfungen bestanden. Hangaraufprall und Neustart unter DX11 in 1280 × 720 geprüft. Im ersten Durchlauf fehlte der frühe Feuerball im Bild, im zweiten waren Explosion und Rauch sichtbar. Landetest erneut mit 2,54 m/s und 1.832 m bestanden. |
| 20.12. · Klappen und Seitenruder | Blender 5.2.3, Win64-Build und HUD-Test mit 20 Szenen und drei zusätzlichen Heckansichten bestanden. Bei simulierten 80 m/s zeigten die Klappen 16°, 0° und 32°, die Seitenruder −24,8°, 0° und +24,8°. Archiv `Builds/Visual/20261220-132542`. Landetest erneut mit 2,54 m/s und 1.832 m bestanden. |
| 20.12. · Außen-HUD | Win64-Build und 20 HUD-Szenen in 1280 × 720 bestanden. Neue Skalen, Vektorziffern, Rollwinkel und Bodenwarnung im Bild geprüft. |
| 20.12. · Menü | Win64-Build mit UE 5.7.4 erfolgreich. Sieben Aufnahmen unter DX11 in 1280 × 720, vom Intro bis zum fortgesetzten Flug. |
| 20.12. · Ton | Audiotest bestanden. Die Hörprobe umfasst 23 Sekunden mit 32 kHz in Mono. Unreal hat den ersten Audioblock abgerufen. |
| 20.12. · Landung | Automatischer Geradeausflug mit 2,54 m/s vertikaler Aufsetzgeschwindigkeit. Stillstand nach 1.832 m. |
| 20.12. · Mac-Paket | Alle 159 Projektdateien der DMG zu `55f8d6a` unter Windows entpackt und bytegenau verglichen. |
| 19.12. · Steuerung | Sechs C++-Tests und 20 HUD-Szenen in Full HD bestanden. Rollsequenz und bewegliche Flügelflächen geprüft. |

Die Tests simulieren Eingaben. Eine manuelle Platzrunde, ein echter Mac-Build und ein gepacktes Spiel stehen aus. Weitere Grenzen stehen in den [bekannten Problemen](KNOWN_ISSUES.md).

## Dokumentation

Die [Entwickleranleitung](Documentation/Projektuebergabe.md) enthält die Prüfbefehle und die Anleitung zur Wiederherstellung. Ältere Messreihen sind über die Git-Historie abrufbar.
