# First Flight · 19.12.2026
Phase 0 abgeschlossen. UE 5.7.4 und Win64-Editor-Build laufen. Der alte Installationswächter wurde nach manuellem Build beendet.
Phase 1 in Arbeit. Start per Skyfront.cmd. Flugzeug aus 16 Blender-Teilen, Tastatursteuerung, stabilisierter Steig- und Sinkflug, Verfolgerkamera, HUD, Reset und 2500 m Testbahn.
Automatisierter Geradeausflug über -SkyTest in Unreal ohne Grafik erfolgreich. Die SF-22 setzte mit 2,54 m/s auf und stand nach insgesamt 1831,6 m. Beleg in Builds/skytest.log, wiederholbar über Tools/TestFlight.ps1. Kein Nachweis einer vollständigen Platzrunde.
Grafischer Start mit DX11 in 1280x720 geprüft. Die SF-22 steht im Spielfenster auf der Bahn. HUD und Hilfetext sichtbar. Tastaturflug noch nicht manuell getestet.
Maussteuerung aktiviert. Tests/Mouse.cpp PASS. SkyTest mit MouseStick.Move und Center statt direkter Nickbefehle erfolgreich. 2,54 m/s, 1831,6 m. Startanleitung siehe README.
Grafischer Test am Boden: Pfeil nach oben, nach unten, diagonal und Zentrierung mit Leertaste geprüft. Bodensteuerung anschließend korrigiert, Standtest mit vollem Ausschlag und UE-Landeflug erneut bestanden.
