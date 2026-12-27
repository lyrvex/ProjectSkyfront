# Flughandbuch für den Naval E

## 27.12.2026 · Funk im Tal

Im Cockpit während eines aktiven Einsatzes **V** für Funk drücken und mit **6** zwischen Inseln (COM 1) und Tal (COM 2) wechseln. **Tab** schaltet die eigenen Patrouillen im Anflug auf ihr Gebiet oder im Patrouillenflug durch. Sind noch alle am Boden, nach dem Start der KI erneut Tab drücken. Die Transporter bleiben im Versorgungsdienst.

| Taste | Auftrag im Tal |
| --- | --- |
| 1 | Aufschließen. Mit Y zwischen linker und rechter Staffel, Finger Four, Linie und Kolonne wechseln. |
| 2 | Deckung. Die Maschine folgt weiter hinten und höher. |
| 3 | Das zuletzt erfasste regionale Luftziel verfolgen. Vor dem Öffnen des Funkmenüs vollständig erfassen. Der Kontakt verfällt nach acht Sekunden. |
| 4 | Rückkehr zum Platz. Bei einer Sperre sucht die KI eine Alternative. |
| 5 | Freigeben und die eigene Patrouille fortsetzen. |
| 6 | Zurück zu COM 1. |

Das Panel zeigt Rufzeichen, Entfernung, verbleibenden Treibstoff, Munition und Zustand. Die Zeitangabe schätzt den direkten Weg zum Spieler bei Reisegeschwindigkeit. Zwischen normalen Aufträgen liegen drei Sekunden Funkpause. Rückkehr und Freigabe bleiben sofort möglich. Nach dem Ausweichen schließt die Maschine wieder auf. Bei verlorenen Luftzielen geht sie in Deckung über.

## 27.12.2026 · Schnellstart und Startplatzwahl

**F3** öffnet den Hangar. Drücke dort **F8** oder klicke auf **Startplatz / Karte**. Wähle einen verfügbaren Ort direkt auf der Karte oder über die nummerierte Zeile rechts. Die Liste zeigt Wetter- und Bahnsperren, gegnerische Plätze und Vorräte. Ein Strich steht für fehlende Mengenangaben. EAST ist zur Orientierung eingezeichnet. **Esc** führt ohne Wechsel zurück. Im Flug öffnet F8 weiterhin die Einsatzkarte.

![Nummerierte Startplätze und Vorräte im Hangar](Startplatzwahl.png)

Der normale Windows-Start springt direkt ins Hauptmenü. Die bisherige Kamerafahrt bleibt über `Skyfront.cmd -Intro` verfügbar.

**Skyfront-Performance.cmd** startet das Spiel mit weniger aufwendigen Schatten, Wolken und 75 % 3D-Auflösung. Die Oberfläche bleibt in der gewählten Ausgabeauflösung. Für die eigenen Grafikwerte wieder Skyfront.cmd verwenden.

## 27.12.2026 · Flugplätze, Versorgung und Höhenradar

**F8** zeigt in der Eroberung zusätzlich die vier Bergstationen. EWR bezeichnet eine aktive Antenne, OFF einen Ausfall. Der Kreis gibt die maximale Reichweite der zugehörigen Flugabwehr an. Gelände und Wetter schränken sie ein. Mit **F9** lassen sich die Bereiche auch räumlich prüfen.

Ein einsatzbereiter Regionalplatz versorgt den stehenden Jet in sechs Sekunden. Bei Schäden zeigt F8 die verlängerte Zeit an. Sind Vorräte erschöpft oder ist die Bahn gesperrt, wechsle den Platz. Die großen Hallen haben offene Einfahrten. Halte den Rollweg bei Betrieb frei.

![Vorfeld mit Naval E, Wartungshallen, Schutzbau und Tower in Blender](Apron.png)

Die Kurzplätze Reed und Slate verwenden kleinere Werkstätten und einen mobilen Radarmast. Die folgenden Blender-Ansichten zeigen die Bauteile in kompakten Gruppen.

![Feldlager mit flexiblen Behältern, Radarwagen und Werkstatt](Outpost.png)

![Höhenradar mit drehbarer Antenne und Nahverteidigung](Summit.png)

## 27.12.2026 · Wetterradar und Sichtlinien

**X** schaltet die Wetterlage auf dem rechten Bildschirm und auf **F8** ein. Die Taste ist unter Steuerung als Wetterradar änderbar. In den Einstellungen muss das Wetterradar verfügbar sein. Grün, Gelb, Rot und Magenta stehen für zunehmende Intensität. Das dunkle Auge im Hurrikan kann ruhig sein, die gegenüberliegende Wand bleibt gefährlich. ROT steht am Drehzentrum des Tornados. ASH markiert die Quelle der Aschefahne.

Bei ausgewähltem Ziel zeigt WX unten den Verlust der optischen Reichweite (IR) und den Anteil von Radarstörungen (CLT) in Prozent. Ein Gewitter zwischen zwei Flugzeugen kann einen Kontakt unterbrechen, auch wenn am eigenen Flugzeug gerade gute Sicht herrscht. Bei dichtem Staub bleibt das Radar verfügbar.

![Vier Wetterlagen der Simulation mit vergrößerten Ausschnitten](Radar.png)

## 27.12.2026 · Rauchspur, Mündungsfeuer und Stereoton

Außen ist der Abgang links oder rechts am besten zu hören. An der Spitze zündet der Motor sofort, unter dem Flügel folgt er dem Trennimpuls nach 0,12 Sekunden. Im Cockpit klingt die Folge gedämpfter. Der Regler für Waffen beeinflusst beide Ereignisse. Beim Dauerfeuer ist jeder fünfte Schuss als Leuchtspur sichtbar.

## 27.12.2026 · Visier und Cockpitinstrumente

**Links** stehen F für den restlichen Treibstoff in Prozent, die Geschwindigkeit und die G-Belastung. **Rechts** stehen T für den Schubhebel, die Höhe über Grund und die Steig- oder Sinkrate. Die kleine Spitze unter dem Kursband weist zum nächsten Platz. Das Visier bleibt beim freien Blick am Glas.

**T** vor der Entfernung bedeutet Zielkontakt, **L** bestätigt die Erfassung. Der Kreis mit den kurzen Flügeln zeigt die Bewegungsrichtung. Die Raute hilft beim Anflug. **DN** zeigt das ausgefahrene Fahrwerk. Im Reiter Flug lassen sich Knoten und Fuß wählen. Die bisherige große Anzeige ist über den optionalen Startparameter `-LegacyVisor` weiter erreichbar.

![Vergrößerte Vektorprobe mit simulierten Daten für Zielverfolgung und Endanflug](Glass.png)

## 27.12.2026 · Luftverkehr im Flusstal

Im laufenden Einsatz zeigt **F8** den Verkehr über dem Tal. Kleine Kreise mit Richtungstrich stehen für Patrouillen, größere für Transporter. Bei belegten Bahnen steht der Flugabschnitt unter dem Platznamen. „Anflug gesperrt“ lässt Starts zu. Ein naher Spieler im Landeanflug mit ausgefahrenem Fahrwerk bekommt Vorrang. Bei einem neuen Einsatz gibt die KI den gewählten Platz frei.

Reed und Slate erhalten bei Bedarf Atlas-Lieferungen von den großen Regionalplätzen. Beobachte Treibstoff, Munition und Flugzeugzahl auf F8. Unterbrechungen durch Wetter, Schäden oder einen Platzwechsel können die Ankunft verzögern. Mit Luftkampfbelegung und T sind gegnerische Luftkontakte im Tal auswählbar.

## Flugzeug und Auftrag wählen

Wähle in **F3** zuerst den Startplatz und dann oben links **Naval E** oder in Central auch **Atlas**. Atlas aktiviert Logistik, Cargo wechselt direkt nach Central. Die Jet-Belegung bleibt erhalten. In der Eroberung gibt es keinen vorausgewählten Inselauftrag. Ein Klick auf Frei oder einen konkreten Auftrag verlässt die Eroberung. Bei einem Wechsel von der Ostseite führt diese Auswahl zurück nach Central.

Bei schlechtem Wetter kann ein KI-Flug durchstarten, obwohl die Bahn für Starts frei bleibt. Im Endanflug gleicht die KI Seitenwind aus und richtet die Nase vor dem Aufsetzen wieder in Bahnrichtung aus.

## 27.12.2026 · Einsatz vorbereiten

**F3** öffnet den Hangar. Oben zwischen Freiflug, Gefecht, Eroberung und Logistik wechseln und die Schwierigkeit wählen. Für die Eroberung West oder Ost bestimmen. Die Frachtmission startet mit der unbewaffneten Atlas in Central. Im Startmenü die rechte Maustaste für die drehbare Vorschau halten. Wetter und Zeit vorher über **F2** wählen. Asche kann die Triebwerksleistung senken. Verlasse die Wolke, damit sich die Triebwerke erholen.

**Auf die Resolute** – Auf der Karte CV wählen, Bremse lösen und mit W mindestens 97 Prozent Schub geben. Bei freiem Deck beginnt der Katapultlauf. Umschalt aktiviert bei hohem Schub den Nachbrenner. F8 zeigt den Anflug. Für die Rückkehr Fahrwerk ausfahren, auf die um 9 Grad gedrehte Landebahn einfliegen und der 3,5-Grad-Hilfe folgen. Das Spiel erkennt drei Fangseile automatisch. Nach dem Stillstand dauert es fünf Sekunden bis zum Umsetzen. Nachschub setzt ausreichende Vorräte voraus.

**Außenlasten** – An den Spitzen zwischen Luftkampfrakete und leer wechseln. Unter den Flügeln schaltet ein Klick durch Luftkampf, Bodenrakete, Bombe, Raketenbehälter, Tank und leer. Luft, Boden, SEAD, Fähre und Leer sind Vorlagen. Rücktaste wechselt die ausgewählte belegte Station. T wählt mit Bodenbewaffnung im Einsatz ein regionales Ziel, F löst aus. Ein Behälter hat sieben Schuss. Z wirft Flares aus, Einfügen setzt Düppel frei. Unter Details lassen sich USB-Achsen zuschalten. Erwartet werden Roll-, Nick- und Schubachse in dieser Reihenfolge.

![Vier Außenlasten in Blender von oben nach unten – Bodenrakete, Bombe, Raketenbehälter und Tank](Stations.png)

## Neun Flugplätze und die Flussregion

Öffne **F3** im Hauptmenü oder in der Pause. Neben Central und West stehen auf der Karte Kestrel, Reed und Cape zur Auswahl. Ridge, Slate und Delta liegen anfangs in gegnerischer Hand. Klicke einen Kreis an, um Bahnzustand, Treibstoff, Munition und verfügbare Jets zu prüfen. Reed und Slate haben je 1.050 m Bahn. Wähle für den ersten Versuch einen der vier neuen Plätze mit 2.600 m Bahn.

**Set speichern** merkt sich die sechs Stationen, Tankfüllung und Flares. **Set laden** holt diese Werte zurück. Esc verwirft Änderungen an der laufenden Auswahl. Ein Einsatzstart aus der Pause ersetzt den bisherigen Flug.

- **F8** öffnet im Cockpit die Gebietskarte. Gold markiert die eigene Position, Rot gegnerische Plätze und gesperrte Brücken. **M** öffnet weiterhin die Aufträge der drei Inselplätze. **F9** zeigt die Anfluglinien, Rollwege, Brückenverbindungen und Radarradien der neuen Plätze.
- Auf einer befreundeten neuen Bahn nach der Landung unter 2 m/s abbremsen. Bei ausreichenden Vorräten erfolgt der Service nach sechs Sekunden. Bei beschädigter Industrie dauert er 18 Sekunden. Ab 72 Prozent Bahnzustand ist die Piste einsatzbereit. Die Regionalbestände überstehen einen Flugneustart bis zum Beenden.
- Sechs Kolonnen mit je drei Fahrzeugen fahren zwischen den gegenüberliegenden Stützpunkten. Ein Brückentreffer unterbricht die Route. Treffer auf Tanklager, Werk oder Radar beeinflussen Treibstoff, Munition, Reparatur und Luftabwehr. Im freien Flug bleibt T die Übungsdrohne. Die regionalen Bodenziele reagieren auf direkte Treffer.
- Im Reiter **Tasten** eine Aktion anklicken und einen Buchstaben drücken. R und Y bleiben reserviert. Bei Doppelbelegung tauschen die Aktionen ihre Tasten. **Details** bietet Sichtweite, Schatten, Kantenglättung, Rückstoß der Cockpitkamera, G-Effekte, Rollhilfe und Empfindlichkeit des linken Gamepad-Sticks.

![Blender-Modellstudie von Hafen und Träger, für die Ansicht nebeneinander angeordnet](Quay.png)



## 26.12.2026 · Vom Hangar in den Flug

**F3** oder **Hangar** öffnet die Einsatzvorbereitung. Wähle Central oder West in der Liste oder einen eigenen Platz auf der Karte. Rot kennzeichnet Gegner. Bei Wettersperre ist der Start im Hangar blockiert. Die aktuelle Stationsbelegung ist oben beschrieben. Die Tankfüllung wechselt in Viertelschritten, der Flare-Vorrat in Zehnerschritten. Die Werte für Masse und Schub sind Spielparameter. Cargo startet in Central und sperrt die Bewaffnung.

Wähle Frei, CAP, CAS, Strike, SEAD oder Cargo und bestätige mit Enter. Der direkte Flugstart im Hauptmenü nutzt die Standardbeladung. R wiederholt den Start mit den gewählten Vorgaben und setzt den laufenden Einsatz zurück. Die Bestände der drei Inselplätze gelten für einen Durchgang.

- **X** schaltet die Wetteranzeige auf der rechten Karte um. **Z** löst im Flug einen Täuschkörper aus.
- **F** startet erst an den Spitzen, dann unter dem Flügel. Die beiden Raketenarten verwenden das Dart-Außenmodell. Ein L im neuen Visier zeigt die Zielerfassung, die Zahl daneben die Entfernung in Kilometern.
- **Tab** oder Klick in den Einstellungen wechselt zwischen Basis, Grafik, Audio, Flug, Visier, Tasten und Details. Die Einheitenauswahl gilt für Geschwindigkeit, Höhe und Steigrate im neuen HUD. In der imperialen Einstellung sind dies Knoten, Fuß und Fuß pro Minute.
- **F2** öffnet die Wetterwahl. Hurrikan, Tornado, Sandsturm, Blizzard, Asche und Dynamisch ergänzen die fünf bisherigen Vorgaben. Die Wetterdarstellung ist experimentell.

![Höhen und Küsten des 80-km-Fluggebiets](Theater.png)


Im Hauptmenü den Jet mit gedrückter linker Maustaste drehen, mit dem Mausrad zoomen und per Mittelklick zurücksetzen. F2 öffnet Wetter und Zeit.

## Selbst abheben

Halte **W**, um Schub aufzubauen. Ab etwa **270 km/h** ziehst du mit der Maus nach oben. Das Bugrad hebt sich zuerst. Wie früh du ziehst, bestimmt zusammen mit dem Tempo, wann die Haupträder den Boden verlassen. Zentriere mit der **Leertaste**, sobald du steigst. Zum Abbrechen auf der Bahn zentrierst du und hältst **B**, solange noch genug Bremsweg bleibt.

Rollst du über das Bahnende oder seitlich auf Gras, bleibt das Fahrwerk beim Übergang intakt. Der Jet rollt mit höherem Widerstand weiter. Mit **B** bremst du, mit **Q/E** lenkst du. Bei ausreichender Geschwindigkeit kannst du mit der Maus noch abheben. Achte auf den Bremsweg, Hindernisse und das Gelände.

## Landetraining

Drücke im Hauptmenü **M** oder klicke unten links auf **Freier Flug**. Jedes Mal wechselst du zum nächsten Modus. Auf **Anflug 000°** folgt **Anflug 180°**, dann wieder **Freier Flug**. Bestätige mit **Flug starten**.

![Menüentwurf mit ausgewähltem Anflug 000°](PracticePreview.png)

1. Du beginnst 1.600 m vor der Schwelle mit 360 km/h, ausgefahrenem Fahrwerk und 4 % Schub. Die Maschine liegt auf dem 3°-Gleitpfad, rund 99 m über Bahnniveau.
2. Steuere selbst. Bei zentrierter Maus flacht der Sinkflug ab. Bewege die Maus nach etwa einer Sekunde leicht nach unten und beobachte die [Raute](#die-raute-im-endanflug). Korrigiere in kleinen Schritten. An der Schwelle solltest du etwa 15 m hoch sein.
3. Halte die Flügel waagerecht und beobachte die Sinkrate. Zentriere nach dem Aufsetzen mit der Leertaste und bremse mit **B**.
4. Öffne mit **Esc** die Pause. Dort siehst du die Sinkrate beim letzten Aufsetzen und den Fahrwerkszustand. Auf der Bahn kommen die Strecke ab der gewählten Schwelle und der Abstand zur Mittellinie hinzu. Abseits der Bahn steht dort **Gelände**.

Mit **R** wiederholst du im Flug denselben Versuch. In der Pause wählst du mit **M** einen anderen Modus und bestätigst mit **Neu starten**. **Fortsetzen** oder **Esc** verwirft den Wechsel. Beim Neustart wird der Landewert gelöscht.

### Die Raute im Endanflug

Beim Anflug auf die Hauptbahn zeigt die Raute im Helmvisier die Abweichung von der Achse und dem 3°-Gleitpfad.


[Spiel starten und abheben](../README.md) · [Bekannte Probleme](../KNOWN_ISSUES.md)

Im Menü wählst du mit der Maus, den Pfeiltasten oder **W/S**. Bestätige mit Enter, Leertaste oder Linksklick. Mit Esc gehst du zurück.

## Einsatzkarte und Funk

Im Cockpit öffnet **M** die Karte. Der freie Flug bleibt Training, bis du mit den **Ziffern 1 bis 8** einen Auftrag wählst und mit **Enter** annimmst. Während die Karte offen ist, läuft der Flug weiter. Mit **M** schließt du die Karte. **R** setzt den gesamten Einsatz zurück. Die Auswahl wechselt den Auftrag innerhalb des laufenden Einsatzes.

**Central** und **West** sind verbündet, **East** ist gegnerisch. Auf der Karte stehen RWY für Bahnzustand, JET für Reserveflugzeuge, F für Treibstoff, A für Waffen und REP für Reparaturvorrat. HOLD sperrt den regulären KI-Betrieb. Weiße Markierung für dich, Gold für den Auftrag, Grün für Verbündete und Orange für Gegner. Die Karte zeigt die Positionen schematisch und begrenzt weit entfernte Ziele am Rand.

| Taste | Auftrag | Abschluss |
| --- | --- | --- |
| 1 | CAP | Den markierten Sektor 18 Sekunden sichern oder ein feindliches Flugzeug abschießen. |
| 2 | CAS | Den gegnerischen Versorgungskonvoi stoppen. |
| 3 | Strike | Die Bahn von East beschädigen. |
| 4 | SEAD | Die Radarstellung von East ausschalten. Bei HOT zuerst diesen Auftrag wählen. |
| 5 | Cargo | Auf Central im Stand annehmen, auf der regulären Westbahn landen und anhalten. |
| 6 | Drop | Auf Central laden. West im Tiefflug unter 155 m im Umkreis von 350 m um die Abwurfmarke überfliegen. Der kleinere Vorrat landet am Fallschirm. |
| 7 | Tanker | Texaco 1 während seiner Einsatzphase drei Sekunden lang in höchstens 220 m Entfernung begleiten. |
| 8 | STOL | Auf Central laden und in West auch bei eingeschränkter Bahn ab 25 Prozent Zustand anhalten. |

Bei den Aufträgen 5, 6 und 8 fliegst du den Transporter mit weniger Schub. Das Cockpit ist gleich, Waffen und Nachbrenner sind gesperrt. Wähle im Stand einen Kampfauftrag, um wieder zum Jet zu wechseln. Beim Wechsel zu einem Kampfauftrag am Boden wird die noch nicht ausgelieferte Fracht zurückgebucht.

Im Einsatz wählt **T** ein gegnerisches Ziel in Blickrichtung. Das Visier meldet LOCK, wenn die Erfassung abgeschlossen ist. **F** und die linke Maustaste bleiben für Dart und Kanone reserviert. Auf einem versorgten eigenen Platz nach einem Flug acht Sekunden stillstehen, um die Maschine warten zu lassen.

**V** öffnet im Cockpit den Funk. **Tab** schaltet die vier verbündeten Kampfpiloten durch. Reichweite, Treibstoff, Munition und geschätzte Anflugzeit erscheinen vor dem Befehl. **Y** wechselt zwischen Staffel links und rechts, Finger Four, Linie und Kolonne. Mit **1** aufschließen lassen, **2** Deckung rufen, **3** Angriff auf das erfasste Ziel oder das gewählte Einsatzziel, **4** Rückkehr, **5** selbstständigen Auftrag wieder aufnehmen. Im HOT-Bereich greift die Unterstützung zuerst die Luftabwehr an. Nach dem Quittungston die Textantwort lesen. Bei wiederholten Anfragen während der Sperrzeit verlängert sich die Pause. **V** schließt den Funk.

## Waffentraining

Im freien Training ohne aktiven Einsatz gilt die folgende Bedienung. Starte und fliege mit freier Sicht geradeaus. **T** setzt eine Übungsdrohne etwa 560 m vor den Jet. Sie fliegt geradeaus. Mit **T** kannst du sie wieder entfernen. Bei blockierter Flugbahn erst steigen oder abdrehen.

- **Linke Maustaste** feuert die Bordkanone. Halten für Dauerfeuer. Die feste Marke im Helmvisier zeigt die Nasenrichtung. Der geflügelte Kreis zeigt die Flugbahn. Bei seitlicher Bewegung vorhalten.
- **F** startet bei der reinen Luftkampfbelegung eine von sechs Dart. Zuerst feuern die Flügelspitzen, dann die äußeren und zuletzt die mittleren Unterflügelträger. Jedes Paar startet links vor rechts. Abgerissene Stationen werden übersprungen. Halte die Drohne kurz im vorderen Sichtfeld. Sobald LOCK erscheint und der Bestätigungston erklingt, folgt die nächste Rakete dem Ziel. Ohne Erfassung fliegt sie geradeaus.
- **R** startet den Flug neu und lädt 240 Schuss und die gewählten Raketen nach. Am Boden sind beide Waffen gesperrt.

Nach einem Treffer verschwindet die Drohne. Drücke erneut **T** für das nächste Ziel. Bäume, Gebäude, Boden und Wasser stoppen Geschosse. Die Umgebung bleibt intakt. Unter **Einstellungen → Fluggeräusche** regelst du auch die Waffenlautstärke.

## Wetter und Uhrzeit

Öffne **Wetter & Zeit** im Hauptmenü oder in der Pause. W/S wählt die Zeile, A/D ändert den Wert. Du kannst auch auf die Minus- und Pluszeichen klicken. Esc übernimmt die Auswahl.

- **Sonnig** und **Nebel** haben keinen Seitenwind. Im Nebel helfen die Lichter an der Bahn bei der Orientierung.
- **Bewölkt**, **Regen** und **Gewitter** bringen zunehmende Böen von der linken Bahnseite. Achte beim Anflug auf seitlichen Versatz. Gewitter enthalten Blitzlicht und verzögerten Donner.
- **Uhrzeit** stellt die volle Stunde ein. Der Zeitverlauf kann stehen bleiben, in Echtzeit laufen oder mit 120-facher Geschwindigkeit voranschreiten. Bei 120× dauert ein Tag zwölf Flugminuten. In der Pause bleibt die Uhr stehen.
- Bei Dunkelheit und schlechter Sicht schaltet sich der Landescheinwerfer mit dem Fahrwerk ein. Die Positionslichter sitzen an den Flügelspitzen.

![Sonnenuntergang auf der Startbahn](SkyfrontAbend.png)

Die Regentropfen bewegen sich im Raum. Bei höherem Tempo ziehen sie am Jet vorbei. Auf der Kanzel laufen kleinere Tropfen mit dem Fahrtwind. Auf der Bahn verändern Pfützen und Wellenringe den Glanz des Asphalts.

![Flug durch Regen über der Insel](SkyfrontRegen.png)

![Lichter der Bahn und Positionslichter bei Nacht](SkyfrontNacht.png)

## Ton, Maus und Grafik

Wähle im Hauptmenü oder in der Flugpause **Einstellungen**. Wechsle mit W/S die Zeile und ändere den Wert mit A/D, den Plus- und Minus-Schaltflächen oder per Klick auf den Balken. **Esc** oder **Speichern und zurück** speichert deine Auswahl auf diesem Rechner.

- **Ton** – Regle Gesamtlautstärke, Menümusik und Fluggeräusche getrennt. Bei stummen Fluggeräuschen entfallen auch die Warntöne. Zwei kurze Töne pro Sekunde warnen vor dem Boden, eine schnellere Folge vor Strömungsabriss.
- **Maus** – Wenn du im Flug die Empfindlichkeit mit dem Mausrad änderst, kannst du diesen Wert hier speichern.
- **Fenster oder Vollbild** – Wähle mit A/D oder den Pfeilen eine Fenstergröße oder randloses Vollbild in der Desktopauflösung.
- **3D-Auflösung** – Der Regler von 60 bis 200 % zeigt die geplante Pixelzahl der Spielwelt. Beginne mit 100 %. Für mehr Bilder pro Sekunde senke den Wert. Für 3840 × 2160 wähle auf einem UHD-Desktop 100 % im Vollbild. Auf einem Full-HD-Desktop berechnet Skyfront bei 200 % dieselbe Pixelzahl und verkleinert das Bild für die Anzeige. Das kostet deutlich mehr Grafikleistung.

![Die sechs Einstellungen im Spiel](Settings.png)

## Drei Flugplätze auf der Insel

Du startest auf der **Basis**. Alle Bahnen sind 60 Meter breit und verlaufen parallel. Ihre Mittelpunkte liegen jeweils 3,9 Kilometer auseinander.

| Anzeige | Länge | Anflug ab der Basis |
| --- | ---: | --- |
| BASIS | 2.500 m | Startpunkt und längste Bahn |
| OST | 1.800 m | In Startrichtung weiterfliegen, Kurs 000° |
| WEST | 1.800 m | In Gegenrichtung anfliegen, Kurs 180° |

Die Namen OST und WEST bezeichnen die Lage entlang der Kartenachse. Die Kursanzeige im Spiel beginnt in Startrichtung bei 000°. Die Führung springt zur nächstgelegenen Bahnmitte. Nach dem Überflug wechselt die Peilmarke zur Seite der Rückflugrichtung. Orientiere dich beim Endanflug an den weißen Schwellenmarkierungen und der Mittellinie.

Die beiden Orte liegen auf verschiedenen Seiten der Basis. Von der Hauptbahn aus erkennst du die Dächer, Straßen und Baumreihen am besten bei einem seitlichen Überflug. Wohnhäuser, Türme und Hangars sind Hindernisse. Rollwege und Vorfelder sind weiterhin keine zulässigen Landeflächen.

Die Schwellen tragen die Nummern **36** in Startrichtung und **18** in Gegenrichtung. An der Basis stehen sechs gewölbte Hangars und ein Tower mit umlaufender Galerie. Bei einem Überflug der beiden Orte kannst du dich an den Uhrtürmen der Markthallen orientieren.

![Anflug auf Bahn 36 mit Hangars und Tower](SkyfrontBahn36.png)

![Häuserzeilen und Innenhöfe im Nordviertel](SkyfrontNord.png)

![Kontrollturm der Basis](SkyfrontTower.png)

![Hangars am Vorfeld](SkyfrontHallen.png)

<details>
<summary>Frühere Vergleichsbilder vor dem Blender-Umbau</summary>

![Früherer Flugplatz Ost](SkyfrontOst.png)

![Früherer südlicher Ort](SkyfrontOrt.png)

</details>

## Felder im Tal

Auf beiden Seiten der Flugplätze liegen 59 Weizenfelder und 54 Weiden. Die 36 Gruppen sind bei jedem Flug an derselben Stelle und eignen sich als Orientierungspunkte. Hecken und Bäume markieren die Feldgrenzen. In Bodennähe siehst du die einzelnen Büschel. Bei größerem Abstand übernimmt die Bodentextur. Halte beim Tiefflug Abstand zu Baumkronen und Felsen.

![Feldgruppen rund um die Basis](SkyfrontFeldgruppen.png)

![Tiefflug über Felder und Hecken](SkyfrontTalflug.png)

![Weizen vor der Basis](SkyfrontWeizen.png)

## Boden und Straßen

Die Texturen der Spielwelt bleiben bei jeder Bildschirmauflösung verfügbar. Unreal wählt die Detailstufe abhängig von Entfernung und Blickwinkel. An den Straßenrändern gehen Asphalt, Schotter und Bewuchs ineinander über. Die gelben Linien zeigen die Rollwege am Flugplatz.

![Übergang von der Fahrbahn ins Gras](SkyfrontLandstrasse.png)

![Abzweigung von der Startbahn zum Rollweg](SkyfrontAbzweig.png)

## Steuerung im Flug

| Eingabe | Wirkung |
| --- | --- |
| W / S | Schub erhöhen oder senken. Beim Loslassen bleibt der Wert erhalten. |
| Shift halten | Bei mindestens 95 % Schub den Nachbrenner zuschalten |
| Maus hoch / runter | Nase heben oder senken |
| Maus seitlich oder A / D | Nach links oder rechts rollen |
| Q / E | Seitenruder, auch zum Lenken am Boden |
| Leertaste oder Mausrad drücken | Mausbefehl zentrieren |
| Mausrad drehen | Empfindlichkeit von 30 bis 200 % ändern |
| C | Zwischen Cockpit und Verfolgerkamera ohne Fluganzeigen wechseln |
| H | Helmvisier voll, reduziert oder aus |
| Bild auf / Bild ab | Helligkeit des Visiers einstellen |
| Rechte Maustaste halten | Umsehen. In der Außenansicht regelt das Mausrad dabei den Abstand. |
| G | Fahrwerk in der Luft ein- oder ausfahren |
| B | Schub auf null setzen und am Boden bremsen |
| Esc | Flugpause öffnen oder fortsetzen |
| R | Jet, Mausbefehl und Fahrwerksautomatik zurücksetzen |

Ein kleiner beweglicher Ring zeigt im vollen Visier den Ausschlag des Steuerknüppels. Er bleibt ausgelenkt, bis du ihn zurückbewegst oder zentrierst. Auch beim Umsehen bleibt der Befehl aktiv. **Zentrieren stoppt den Steuerbefehl.** Der Jet dreht noch kurz nach und kann in Rückenlage bleiben.

## Instrumente im Cockpit

![Naval E mit aktiver Inselkarte und beiden Tankanzeigen](NavalVisor.png)

Der Flug beginnt im Cockpit. Halte die **rechte Maustaste** und schau nach unten. Beim Blick auf die Konsolen blendet sich das Helmvisier automatisch aus. Der Steuerknüppel folgt dem Mausbefehl und A/D. Links bewegt sich der Schubhebel mit W/S. Zentriere vor dem Umsehen bei Bedarf mit der Leertaste. Die Tasten und Schalter im Modell sind nicht bedienbar.

- **Links** siehst du Fluglage, Geschwindigkeit, G-Last, Höhe und verfügbaren Gesamtschub.
- **Rechts** zeigt die Karte das 30 km breite Fluggebiet. Oben ist Kurs 000°. Der weiße Pfeil zeigt Position und Flugrichtung. Orange markiert die nächste Bahn, die beiden anderen sind weiß. Ab mehr als 2,5 km Entfernung verbindet eine Linie den Jet mit der Bahnmitte. RWY zeigt die Entfernung in Kilometern.
- **Unten** stehen die linke und rechte Seite nebeneinander. FUEL zeigt den Tankinhalt in Prozent, ENG die Schubhebelstellung des laufenden Triebwerks. OFF bedeutet ausgefallen oder Tank leer. FIRE zeigt einen Brand an, HYD LOW einen Hydraulikschaden und LEAK ein Leck. Bei einem Brand wechselt das Licht im Cockpit auf Rot.

![Simulierter Brand am rechten Triebwerk mit Tankleck und Hydraulikschaden](NavalSystems.png)

Bei 70 % Hebelstellung und einem ausgefallenen Triebwerk zeigt das funktionierende Triebwerk ENG 70. Links stehen dann 35 % verfügbarer Gesamtschub.

![Blick auf Steuerknüppel und Schubhebel](NavalControls.png)

## Manöver üben

Beginne mit waagerechten Flügeln etwa 1.200 m über der Bahn. Achte beim Abfangen selbst auf das Gelände.

- **Rolle** – Halte bei rund 540 km/h A oder D. Lass kurz vor der gewünschten Lage los und zentriere. Steuere zum Korrigieren kurz gegen.
- **Kurve** – Rolle in Schräglage, nimm den seitlichen Ausschlag zurück und ziehe nach oben. In Rückenlage bewegt sich die Nase dabei zum Boden.
- **Looping** – Fliege mit rund 630 km/h, vollem Schub und Nachbrenner. Ziehe den Steuerknüppel bis zum oberen Anschlag. Zentriere kurz bevor die Nase nach dem Abtauchen wieder den Horizont erreicht.

## Helmvisier

**H** schaltet die Anzeige um. Helligkeit und Stufe bleiben beim Neustart erhalten. Auch mit ausgeschaltetem Visier kannst du die Instrumente im Cockpit ablesen.

- **Links** stehen Geschwindigkeit in km/h, G-Last, Schub und Fahrwerk. AB bedeutet Nachbrenner.
- **Rechts** stehen Höhe über Grund, Steig- oder Sinkrate in m/s und Entfernung zur nächsten Bahnmitte.
- **Oben** stehen Kurs und Peilung. In der Mitte folgt die Leiter der Fluglage. Gestrichelte Linien markieren negative Winkel.
- **GUN und DART** zeigen den Vorrat. Die sechs Stationen liegen in drei Paaren. Die äußeren Markierungen stehen für die Spitzen.
- **C** schaltet zur Außenansicht ohne Flugdaten und Zielmarken. Für den Anflug und das Waffentraining wieder ins Cockpit wechseln.

## Hindernisse

Halte beim Tiefflug auch mit den Flügelspitzen Abstand zu Bäumen, Hangars und dem Kontrollturm. Ein Streifkontakt kann die Spitze eines Flügels, ein Höhenruder oder ein Seitenleitwerk abreißen. CHECK SYS weist auf Schäden hin. Prüfe beide Seiten am unteren Display. Die älteren Schadensbilder zeigen das damalige Außen-HUD. Steuere gegen das Wegrollen zur beschädigten Seite und versuche eine flache Landung. Weitere Treffer können den Rest des Flügels kosten.

![Treffer an der rechten Tragfläche im Streifkontakt-Test](Graze.png)

![Zweiter Treffer am rechten Flügel und Höhenruder](SecondHit.png)

### Mit einem Triebwerk zurück zur Bahn

![Rechte Düse in Brand und 35 Prozent Restschub im Systemtest](EngineFire.png)

- **LECK** zeigt den verbleibenden Vorrat auf der getroffenen Seite. Unter 15 % erscheint auch ohne Leck eine Tankwarnung. Jede Seite versorgt ein Triebwerk.
- **HYD** bedeutet, dass die Ruder schwächer reagieren. Steuere mit A/D gegen das Rollen und mit Q/E gegen den seitlichen Zug. Beginne früh mit dem Ausrichten.
- **BRAND** bedeutet, dass das betroffene Triebwerk bereits ausgefallen ist. Das Feuer erlischt nach spätestens zwölf Sekunden. Das Triebwerk bleibt aus. Bei Vollgas bleiben höchstens 50 % Schub ohne Nachbrenner.
- Richte den Jet über der Bahn aus und halte die Flügel möglichst waagerecht. Verringere die Sinkrate rechtzeitig. Nach dem Aufsetzen mit **B** bremsen. **R** repariert die Maschine und füllt beide Tanks.

Bei geradem Aufsetzen auf der Bahn mit mehr als 6 bis einschließlich 13 m/s Sinkgeschwindigkeit kann das Fahrwerk einknicken. Der Jet rutscht aus und kann erst nach **R** wieder starten. Bei Rumpftreffern und schweren Abstürzen zerbricht die Maschine. Die Kamera bleibt beim Aufprall an ihrer letzten Position. Das HUD nennt die Ursache. Lass gedrückte Bewegungstasten kurz los und steuere dann die freie Kamera.

| Eingabe nach dem Absturz | Wirkung |
| --- | --- |
| Maus | Umsehen |
| W / S und A / D | Vorwärts, rückwärts und seitlich bewegen |
| Q / E | Sinken oder steigen |
| Shift | Schneller bewegen |
| Mausrad | Vorwärts oder rückwärts fahren |
| Leertaste | Den Blick einmal auf die Trümmer ausrichten |

Mit **R** startest du wieder auf der Bahn. Am Kartenrand endet der Versuch ohne Absturzsequenz.

![Rauch über dem Naval E nach einer Kollision mit dem Hangar](Impact.png)

## Anflug und Warnungen

Die kleine Peilmarke unter dem Kursband weist zur **nächsten Bahnmitte**. Richte den Jet vor dem Aufsetzen entlang der Bahn aus. Rechts im HUD siehst du die Höhe über Grund und die Steig- oder Sinkrate.

Das Fahrwerk fährt im Steigflug über 35 m ein und im Sinkflug unter 60 m bei weniger als 486 km/h aus. Die Bewegung dauert zwei Sekunden. Nach **G** steuerst du es bis zur Landung selbst. In Bodennähe kann die Automatik es beim Sinken trotzdem ausfahren.

**Landeklappen** bewegen sich automatisch mit Fahrwerk und Geschwindigkeit. Bei ausgefahrenem Fahrwerk und bis zu 306 km/h beträgt der Ausschlag am Boden 18° und im Flug 32°. Ab 468 km/h oder mit eingefahrenem Fahrwerk fahren sie ganz ein. In der Außenansicht kannst du mit **Q** und **E** beide Seitenruder bewegen. Mit höherer Geschwindigkeit wird der Ausschlag kleiner. Die Animation ergänzt die bestehende Steuerung und verändert den Auftrieb nicht.

![Heckansicht im Modelltest mit ausgefahrenen Klappen und rechtem Seitenruderausschlag](RudderRight.png)

- **STALL** – Senke die Nase und erhöhe den Schub.
- **PULL UP** – Unter 65 m über Grund sinkst du mit mehr als 6 m/s. Verringere die Sinkrate und richte die Flügel aus.
- **TURN BACK** – Kehre zur Insel zurück. Nach Verlassen der Karte oder einer missglückten Landung startest du mit **R** neu.
