# Skyfront 0.2 · Nachtarbeit 19.12.2026
Stand bei jedem Lauf zuerst prüfen. Keine parallelen Builds. Projekt auf D, Tools/BuildEditor.ps1 und Tools/TestFlight.ps1 nutzen. Nur die eigene für Tests gestartete Spielinstanz nach der Prüfung schließen. UE-Live-Coding kann sonst die nächste Kompilierung blockieren. Im Spiel keine fremden Sitzungen beenden. Das Ende der Nachtarbeit ist 11:00 Uhr Europe/Berlin.

1. Vorrang bis 11:00 hat realistischere Grafik mit Nuclear Option als visueller Referenz. Erst Himmel, Licht, Schatten, Oberflächen, Bäume, Meer und SF-22 verbessern. Szenen am Boden und im Flug vergleichen, FPS messen. Sound und KI erst nach der Grafik. Flug und Karte überprüfen. Auch automatischen Kurvenflug, Höhenwarnung, Orientierung zur Startbahn und Kamera testen. Grafikprofil auf GTX 1070 messen.
2. SF-22 aus Blender weiterentwickeln. Fahrwerk mit G und Landebedingungen, bewegliche Steuerflächen, Nachbrennerdarstellung und Kondensstreifen. Modell vor Änderungen sichern. Boden- und Objektkollision prüfen.
3. Landschaft mit Küstendetails, Wolken und besseren Materialien ausbauen. Performance vergleichen.
4. Eigenen Triebwerks- und Windton entwickeln, Startskript erst nach Test auf Ton umstellen. Cockpitansicht per C mit Flugdaten.
5. Wenn der Flug stabil bleibt, erste friedliche KI-Platzrunde und Trainingsmission. Details in Documentation/Projektuebergabe.md. Offene Aufgaben nach Priorität abarbeiten. Vor dem Ende geprüfte Änderungen, Grenzen und nächsten Einstieg dokumentieren.

Grafikstartpunkt Builds/Light01. Zuerst eine eigene Asphaltoberfläche mit dezenten Gebrauchsspuren, geglättete Geländenormalen und Vegetationsdetails. Vergleichstest per Tools/TestVisual.ps1. Testmodus HUD ausblenden und keine Mauseingaben übernehmen, für echte Grafikmessung Rendering-Framezeiten prüfen.
