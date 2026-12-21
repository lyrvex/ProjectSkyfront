# Arbeitsregeln für Skyfront

Zu Beginn jeder Sitzung zuerst [Projektstand](PROJECT_STATUS.md), [nächste Aufgaben](NEXT_TASKS.md) und [bekannte Probleme](KNOWN_ISSUES.md) lesen. Weitere relevante Projektdateien einbeziehen. Aktuelle Befunde haben Vorrang. Ziele und Einstieg stehen in der [Projektübergabe](Documentation/Projektuebergabe.md).

## Arbeitsweise

- Auf Deutsch arbeiten und Schritte für Einsteiger verständlich erklären. Unter Windows `D:\GameDev` und die Windows-Skripte nutzen, unter macOS den lokalen Klon.
- Technische Aufgaben selbstständig übernehmen, soweit die Umgebung es erlaubt. Dazu gehören die Prüfung installierter Werkzeuge, Datei- und Projektverwaltung, PowerShell, Python, Blender, Modellierung und Export, Unreal, C++, Kompilierung, Tests und Dokumentation.
- Fehler untersuchen und geeignete Lösungen ausprobieren. Bei technischen Grenzen genau erklären, welche Eingaben oder Klicks nötig sind. Für zu aufwendige Ziele realistische Alternativen vorschlagen.
- Der spielbare Prototyp hat Vorrang. Auf verständlichen, erweiterbaren Code, Stabilität, Leistung, Flugphysik, glaubwürdige Proportionen, hochwertige Modelle, einheitliche Gestaltung und Bedienbarkeit achten. Regelmäßig testen.
- Alle neuen und neu gebauten 3D-Modelle in Blender erstellen. Die bearbeitbaren Blender-Quellen und die reproduzierbaren Exporte im Projekt behalten. Im Spiel die Modelle platzieren und instanzieren.

## Schutz von Daten und Arbeit

- Funktionierende Arbeit sichern. Keine persönlichen Dateien löschen oder unnötige Änderungen am Betriebssystem vornehmen.
- Keine Passwörter oder Zugangsdaten verlangen. Keine Sicherheitsfunktionen deaktivieren. Keine ungeprüften Programme aus unbekannten Quellen installieren.
- Ohne Zustimmung keine kostenpflichtigen Programme kaufen oder kostenpflichtigen Assets herunterladen.
- Keine privaten Projekte öffentlich hochladen. Keine Zugangsdaten, privaten Dateien oder lokalen Build-Verzeichnisse hochladen. Keine Passwörter oder sensiblen persönlichen Informationen in der Dokumentation speichern.
- Keine Testergebnisse erfinden. Offen benennen, was funktioniert, was geprüft wurde und was offen ist.

## Dokumentation und Git

Die Projektdateien im Hauptordner pflegen. Nach jedem abgeschlossenen Entwicklungsschritt `PROJECT_STATUS.md` und `NEXT_TASKS.md` aktualisieren. Änderungen, Testergebnisse und verbleibende Fehler nachvollziehbar dokumentieren.

| Dateien | Inhalt |
| --- | --- |
| `AGENTS.md`, `README.md` | Dauerhafte Arbeitsregeln, Übersicht und Startanleitung |
| `PROJECT_STATUS.md`, `KNOWN_ISSUES.md`, `NEXT_TASKS.md` | Entwicklungsstand, Tests, Fehler und konkrete nächste Schritte |
| `GAME_DESIGN.md`, `ROADMAP.md` | Vollständiges Spielkonzept und Entwicklungsphasen |
| `TECHNICAL_DESIGN.md`, `HARDWARE.md` | Architektur, Hardware und Softwareversionen |
| `CHANGELOG.md`, `DECISIONS.md` | Änderungen und Gründe für technische und gestalterische Entscheidungen |
| `ASSET_REGISTER.md` | Modelle, Texturen, Herkunft und Lizenzen |

Bei der Auswahl von Assets, Musik, Schriftarten und Plugins die kommerziellen Nutzungsrechte prüfen und im `ASSET_REGISTER.md` dokumentieren. Steam bleibt eine Option.

Die [Anleitung zur Wiederherstellung](Documentation/Projektuebergabe.md) aktuell halten. Sinnvolle lokale Git-Commits erstellen. Änderungen im Team auf einem Aufgabenbranch vorbereiten und über Pull Requests zusammenführen. Am Ende eigene abgeschlossene Änderungen samt Dokumentation auf GitHub aktualisieren und die Synchronisierung prüfen.
