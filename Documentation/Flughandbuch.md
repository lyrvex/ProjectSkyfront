# Flughandbuch für den Naval E

[Spiel starten und abheben](../README.md) · [Bekannte Probleme](../KNOWN_ISSUES.md)

Im Hauptmenü liegen **Steuerung**, **Einstellungen** und **Beenden** oben rechts. Über **Flug starten** unten rechts kommst du im freien Flug auf die Bahn. Wähle mit der Maus, den Pfeiltasten oder **W/S** und bestätige mit Enter, Leertaste oder Linksklick. Esc schließt die Untermenüs.

Ziehe mit der linken Maustaste über den Jet, um die Kamera zu drehen und ihre Höhe zu ändern. Zoome mit dem Mausrad. Drücke es über dem Jet, um die Ausgangsansicht wiederherzustellen. Die Karte unten links zeigt den Bereich um die Bahn. In der Pause bleibt das aktuelle Flugbild stehen.

[Menüvorschau](MenuPreview.png) · [Steuerungsübersicht](ControlsPreview.png)

## Ton, Maus und Grafik

Wähle im Hauptmenü oder in der Flugpause **Einstellungen**. Wechsle mit W/S die Zeile und ändere den Wert mit A/D, den Plus- und Minus-Schaltflächen oder durch Klicken und Ziehen auf dem Balken. **Esc** oder **Speichern** speichert deine Auswahl auf diesem Rechner.

- **Ton** – Regle Gesamtlautstärke, Menümusik und Fluggeräusche getrennt. Bei stummen Fluggeräuschen entfallen auch die Warntöne. Zwei kurze Töne pro Sekunde warnen vor dem Boden, eine schnellere Folge vor Strömungsabriss.
- **Maus** – Wenn du im Flug die Empfindlichkeit mit dem Mausrad änderst, kannst du diesen Wert hier speichern.
- **Renderauflösung** – Zwischen 60 und 100 % bleibt die Fenstergröße gleich. Ein kleinerer Wert entlastet die Grafikkarte.

![Vorschau der fünf Einstellungen](SettingsPreview.png)

Die Menübilder zeigen den Entwurf mit einer Blender-Szene und Ersatzschrift. Beleuchtung und Typografie können in Unreal abweichen.

## Steuerung im Flug

| Eingabe | Wirkung |
| --- | --- |
| W / S | Schub erhöhen oder senken. Beim Loslassen bleibt der Wert erhalten. |
| Shift halten | Bei mindestens 95 % Schub den Nachbrenner zuschalten |
| Maus hoch / runter | Nase heben oder senken |
| Maus seitlich oder A / D | Nach links oder rechts rollen |
| Q / E | Seitenruder, auch zum Lenken am Boden |
| Leertaste oder Mausrad drücken | Mauspfeil zentrieren |
| Mausrad drehen | Empfindlichkeit von 30 bis 200 % ändern |
| C | Zwischen Cockpit und Verfolgerkamera wechseln |
| Rechte Maustaste halten | Umsehen. In der Außenansicht regelt das Mausrad dabei den Abstand. |
| G | Fahrwerk in der Luft ein- oder ausfahren |
| B | Schub auf null setzen und am Boden bremsen |
| Esc | Flugpause öffnen oder fortsetzen |
| R | Jet, Mauspfeil und Fahrwerksautomatik zurücksetzen |

Der Ring markiert die Mitte des Steuerknüppels. Der Pfeil zeigt Richtung und Stärke deines Befehls. Er bleibt ausgelenkt, bis du ihn zurückbewegst oder zentrierst. Auch beim Umsehen bleibt der Befehl aktiv. **Zentrieren stoppt den Steuerbefehl.** Der Jet dreht noch kurz nach und kann in Rückenlage bleiben.

## Manöver üben

Beginne mit waagerechten Flügeln etwa 1.200 m über der Bahn. Achte beim Abfangen selbst auf das Gelände.

- **Rolle** – Halte bei rund 540 km/h A oder D. Lass kurz vor der gewünschten Lage los und zentriere. Steuere zum Korrigieren kurz gegen.
- **Kurve** – Rolle in Schräglage, nimm den seitlichen Ausschlag zurück und ziehe nach oben. In Rückenlage bewegt sich die Nase dabei zum Boden.
- **Looping** – Fliege mit rund 630 km/h, vollem Schub und Nachbrenner. Ziehe den Pfeil bis zum oberen Anschlag. Zentriere kurz bevor die Nase nach dem Abtauchen wieder den Horizont erreicht.

## Außenansicht ablesen

- **Links unten** steht die Geschwindigkeit in km/h. Darunter steht die Belastung in G.
- **Rechts unten** zeigt die große Zahl die Höhe über Grund (AGL). Ein negativer Wert in m/s darunter bedeutet Sinkflug.
- **Oben** stehen Kurs und Peilung. Im Flug zeigt der Bogen über dem Mauspfeil die Querneigung. Der Zahlenwert bleibt auch bei mehr als 60° ablesbar.
- **Unten links** siehst du Schub, Nachbrenner, Fahrwerk und Mausempfindlichkeit. Unten rechts zeigt der orange Pfeil zur Bahnmitte.

## Hindernisse

Halte beim Tiefflug auch mit den Flügelspitzen Abstand zu Bäumen, Hangars und dem Kontrollturm. Ein Streifkontakt kann die Spitze eines Flügels, ein Höhenruder oder ein Seitenleitwerk abreißen. Das HUD nennt die betroffene Seite. Die Prozentzahl bezeichnet den verlorenen Anteil des äußeren Flügels. Steuere gegen das Wegrollen zur beschädigten Seite und versuche eine flache Landung. Weitere Treffer können den Rest des Flügels kosten.

![Treffer an der rechten Tragfläche im Streifkontakt-Test](Graze.png)

![Zweiter Treffer am rechten Flügel und Höhenruder](SecondHit.png)

Du kannst auf freiem, ebenem Gras landen. Halte die Flügel waagerecht und achte auf Bäume und Gebäude. Auf ebenem Gras knickt das Fahrwerk bei mehr als **4 m/s** Sinkgeschwindigkeit ein, auf der Bahn bei mehr als **6 m/s**. Ein ansteigender Hang verstärkt den Aufprall. Bei mehr als **13 m/s** kommt es zum Absturz. Mit gebrochenem Fahrwerk rutscht der Jet aus und kann erst nach **R** wieder starten. Bei Rumpftreffern und schweren Abstürzen zerbricht die Maschine. Die Kamera bleibt beim Aufprall an ihrer letzten Position. Das HUD nennt die Ursache. Lass gedrückte Bewegungstasten kurz los und steuere dann die freie Kamera.

| Eingabe nach dem Absturz | Wirkung |
| --- | --- |
| Maus | Umsehen |
| W / S und A / D | Vorwärts, rückwärts und seitlich bewegen |
| Q / E | Sinken oder steigen |
| Shift | Schneller bewegen |
| Mausrad | Vorwärts oder rückwärts fahren |
| Leertaste | Den Blick einmal auf die Trümmer ausrichten |

Mit **R** startest du im freien Flug wieder auf der Bahn. Im Landetraining beginnst du den gewählten Anflug von vorn. Am Kartenrand endet der Versuch ohne Absturzsequenz.

![Rauch über dem Naval E nach einer Kollision mit dem Hangar](Impact.png)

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

## Anflug und Warnungen

Die orange Markierung im Kursband weist zur **Bahnmitte**. Richte den Jet vor dem Aufsetzen entlang der Bahn aus. Rechts im HUD siehst du die Höhe über Grund und die Steig- oder Sinkrate.

### Die Raute im Endanflug

Fliege mit Kurs **000°** oder **180°** auf ein Bahnende zu. Ab 3.500 m vor der Schwelle erscheint oben links die Anflughilfe, wenn du höchstens 200 m neben der verlängerten Mittellinie liegst und dein Kurs höchstens 30° abweicht. Die Entfernung neben **ANFLUG** gilt für den Bahnanfang. Der orange Pfeil unten rechts zeigt weiter zur Mitte.

- Liegt die Raute links, liegt auch die Mittellinie links von dir. Korrigiere vorsichtig und richte den Jet wieder parallel zur Bahn aus.
- Liegt die Raute oben, bist du unter dem 3°-Gleitpfad. Verringere die Sinkrate. Die ideale Höhe beträgt 1 km vor der Schwelle etwa 67 m über Bahnniveau, an der Schwelle 15 m.
- Halte die Raute im Kreis. Am Rand der Skala zeigen die Meterwerte die volle Abweichung. Beim freien Blick, bei Flugwarnungen und nach Überfliegen der Schwelle verschwindet die Anzeige.

Du steuerst den Jet selbst. Achte beim Eindrehen auf die Berge und beim Abfangen auf die Sinkrate.

### Fahrwerk und Klappen

Das Fahrwerk fährt im Steigflug über 35 m ein und im Sinkflug unter 60 m bei weniger als 486 km/h aus. Die Bewegung dauert zwei Sekunden. Nach **G** steuerst du es bis zur Landung selbst. In Bodennähe kann die Automatik es beim Sinken trotzdem ausfahren.

**Landeklappen** bewegen sich automatisch mit Fahrwerk und Geschwindigkeit. Bei ausgefahrenem Fahrwerk und bis zu 306 km/h beträgt der Ausschlag am Boden 18° und im Flug 32°. Ab 468 km/h oder mit eingefahrenem Fahrwerk fahren sie ganz ein. In der Außenansicht kannst du mit **Q** und **E** beide Seitenruder bewegen. Mit höherer Geschwindigkeit wird der Ausschlag kleiner. Die Animation ergänzt die bestehende Steuerung und verändert den Auftrieb nicht.

![Heckansicht im Modelltest mit ausgefahrenen Klappen und rechtem Seitenruderausschlag](RudderRight.png)

- **STRÖMUNGSABRISS** – Senke die Nase und erhöhe den Schub.
- **BODEN** – Unter 65 m über Grund sinkst du mit mehr als 6 m/s. Verringere die Sinkrate und richte die Flügel aus.
- **Kartenrand** – Kehre zur Insel zurück. Nach Verlassen der Karte oder einer missglückten Landung startest du mit **R** neu.
