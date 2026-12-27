# Projektentscheidungen

## 27.12.2026 · Eroberung

Die Eroberung ist ein eigener Modus. Ein Inselauftrag beendet ihn ausdrücklich. Die Atlas ist in Central wählbar. Cargo bleibt der direkte Weg zum Transportflug.

## 27.12.2026 · Träger und Welt

Die Resolute verwendet dasselbe Bewegungsmodell für Darstellung, Start und Landung. Der Fangvorgang erfolgt bei ausgefahrenem Fahrwerk automatisch. Gemeinsame Kachelränder erlauben lokale Detailwechsel im Gelände. USB-Steuerung bleibt wegen unterschiedlicher Gerätebelegungen optional.

## 26.12.2026 · Betrieb der Außenplätze

Die drei bisherigen Plätze behalten ihre Aufträge und KI-Warteschlangen. Sechs weitere Standorte haben eigene Bestände und Besitzverhältnisse innerhalb der laufenden Sitzung. Ein Neustart des Flugs lässt diese Gebietsdaten stehen. Die Gebietsansicht liegt auf F8, damit M im Menü und im Einsatz unverändert bleibt. Die Tastenbelegung und ein Beladungssatz werden in den lokalen Unreal-Benutzereinstellungen abgelegt.


## 26.12.2026 · Lokale Modellvariante

Die F-16-Instrumente werden durch einen versionierten Blender-Import lokal erzeugt. Die bisherigen Naval-E-Quellen und die bisherige Station.bin bleiben erhalten. Autorennachweise und GPL-Text liegen neben den heruntergeladenen Quellen. Keine externe Veröffentlichung der kombinierten Variante. Die drei Flugplätze bleiben an ihren bisherigen Orten, damit Start-, Missions- und Landetests vergleichbar bleiben.


- **Cockpitbedienung** – Die Tasten und Schalter im Modell bleiben ohne Funktion. Der Pilot steuert weiter mit Maus und Tastatur. Instrumente, Licht und Hebel reagieren automatisch.

- **Fluggefühl** – Maus und Tastatur sollen für alle Grundmanöver ausreichen. Zentrieren lässt die Drehung auslaufen. So bleibt auch Rückenflug möglich. Der Jet kann durch anhaltendes Ziehen einen Looping fliegen.
- **Flugzeug** – Der einsitzige Naval E orientiert sich an der F/A-18E. Außenmodell und Pilotensicht bleiben getrennt, damit feine Instrumentendetails nur im Cockpit gezeichnet werden müssen. Die frühere SF-22 bleibt mit ihren Quelldateien erhalten.
- **Grafik** – Das erste Windows-Profil nutzt DirectX 11 und konventionelle Schatten. Höhere Wolkenqualität, bis zu 2048 Pixel Schattenauflösung und Full HD bei 100 % sind der Ausgangspunkt auf dem Testrechner. Ausgabegröße und 3D-Auflösung werden im Spiel gewählt und lokal gespeichert. Ziel sind stabile 60 FPS in Full HD auf der [Testhardware](HARDWARE.md).
- **Werkzeuge** – Modelle bevorzugt lokal in Blender erstellen. Die Binärdateien liegen direkt in Git, damit sich das Projekt ohne zusätzliche LFS-Einrichtung klonen lässt.
- **Veröffentlichung** – Steam bleibt eine Option. Vor einer Entscheidung Kosten, Nutzungsrechte und einen Windows-Build auf einem sauberen System prüfen. Ausgaben und Veröffentlichung separat freigeben lassen.

## 22. Dezember 2026 · Übungsbewaffnung

Die Dart ist ein eigenes Übungsmodell. Ihre Position folgt den vorhandenen Endschienen des Naval E. Am Flugzeug ändert sich nur die Mündungsverkleidung vor dem Cockpit. Die Lackierung bleibt erhalten. Der schnelle Klang der Kanone entsteht unabhängig vom Bildtakt im Audiopuffer.

## 22. Dezember 2026 · Pilotensicht

Das Cockpit ist die Hauptansicht. Die Verfolgerkamera bleibt für freie Aufnahmen ohne Flug-HUD. In den Instrumenten bleiben Karten- und Systemdaten unabhängig vom Visier sichtbar. Das Visier verwendet die bisherigen metrischen Einheiten. Sechs Dart sind eine Spielkonfiguration. Der Pilot sitzt im Außenmodell mit geschlossenem Visier und angelegter Maske.

## 23. Dezember 2026 · Getrennter Einsatzmodus

Die Flugschule und die Übungsdrohne bleiben ohne KI-Verkehr verfügbar. Erst die Annahme eines Auftrags aktiviert die Simulation. Die Karte läuft in Echtzeit weiter. Die Flugbetriebslogik ist in C++ ohne Unreal-Abhängigkeiten testbar. Der neue Blendschutz folgt einem durchgehend geschwungenen Profil. Die Displayflächen bleiben an den bisherigen Projektionsebenen.
