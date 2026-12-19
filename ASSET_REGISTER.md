Keine Fremdassets übernommen. Für jedes neue Modell Quelle, Autor, Rechte und Exportpfad erfassen.
SF22 v0.1 | Eigenentwurf für Skyfront, keine externen Assets | Blender/Scripts/ghost.py | Blender/Aircraft/SF22.blend | Assets/Models/SF22.glb | Lizenz nicht festgelegt.
Die UE-Geometrie der SF-22 wird mit Blender/Scripts/export_ghost.py als Ghost.inl erzeugt. Laufzeitmaterialien und Platzhalter verwenden UE BasicShapes.
0.2 · Eigenes prozedurales Gelände in Archipelago.h und SkyJet.cpp, Bäume und Bauten mit UE BasicShapes, keine externen Downloads.
UE-EngineSky m_SimpleVolumetricCloud_Inst aus installierter UE 5.7.4, Nutzung im UE-Projekt. Keine externen Assets.
19.12.2026 · M_SF_Runway, M_SF_Apron, M_SF_Hills und M_SF_Sea aus eigenem HLSL in Assets/Materials und Tools/CreateSurfaces.py. Mit UE 5.7 erzeugte lokale Materialien. Keine externen Texturen. Hangar- und Baumgeometrie auf Basis von UE BasicShapes.

19.12.2026 · SF22_v2.blend und SF22_v2.glb mit eigenem Fahrwerk, Düsenlamellen, Kanzelrahmen und Flügelkanten aus der projektspezifischen SF22.blend abgeleitet. Eigene prozedurale Materialien Slate, Carbon, Titanium und Visor einschließlich der Rautenmarkierung. Keine externen Texturen, Markenzeichen oder Modelle hinzugefügt. GLB enthält nur die Blender-Grundmaterialien.
19.12.2026 · Eigener Triebwerkseffekt mit Laufzeitgeometrie in SkyJet.cpp, Shader Assets/Materials/Exhaust.ush und Unreal-Material M_SF_Exhaust. Keine externen Effekte oder Texturen.
19.12.2026 · Eigene Fichte und Tanne in Blender/Environment/Conifers.blend aus Blender/Scripts/conifers.py. Spruce.fbx und Fir.fbx, zugehörige Unreal-Meshes und M_SF_Conifer aus eigenem Shader und eigenem Rauschen. Keine externen Texturen oder Modelle.
19.12.2026 · Eigene Küstenmaterialien überarbeitet. SeaNormal.ush berechnet die Wellennormalen aus lokalem Rauschen. Keine zusätzlichen Texturen oder sonstigen externen Inhalte.
19.12.2026 · Eigene Shader für Blechverkleidung, Schiebetore, Bahnmarkierungen und Leuchtflächen in Cladding.ush, Shutter.ush, Stripe.ush und Lamp.ush. Hallennummern aus selbst erzeugter Segmentgeometrie, keine Schriftdateien oder fremden Modelle.
19.12.2026 · SF22_v3.blend und SF22_v3.glb, neue Rumpfquerschnitte, Lufteinlässe, Kanzel und Innenraum aus eigener SF-22 v2 abgeleitet. Weiterentwicklung der eigenen Unreal-Materialien Slate und Visor. Die GLB-Datei enthält nur die Blender-Materialien.
19.12.2026 · Eigene prozedurale Felslagen, Grasvariationen, Mahdstreifen und Kiesrand in Hills.ush. Keine externen Texturen.

19.12.2026 · SF22_v4.blend und GLB aus der eigenen SF-22 v3 mit ghost_v4.py. Pilotensicht SF22_Station.blend aus station.py, eigene Geometrie in Station.bin nach Material gruppiert. Farben in Blender definiert. Unreal verwendet das BasicShapeMaterial der Engine. Felder, Straßen und Kondensation sind eigene prozedurale Shader (Hills.ush, Vapour.ush). Der Referenzclip dient nur zum Vergleich. Keine Modell-, Bild- oder Tondaten daraus eingebunden.

## 19.12.2026 · Naval E
Außenmodell, Cockpit, Abzeichen und Lackierung im Projekt erstellt. Als Anschauung dienten die Nutzerfotos, die [Maßangaben der US Navy](https://www.navy.mil/Resources/Fact-Files/Display-FactFiles/Article/2383479/fa-18a-d-hornet-and-fa-18ef-super-hornet-strike-fighter/), eine [Dreiseitenansicht](https://commons.wikimedia.org/wiki/File:F18_schem_02.gif) und ein [Cockpitfoto](https://commons.wikimedia.org/wiki/File:F-18E_cockpit_m02006112600499.jpg). Kein Bildmaterial oder 3D-Modell daraus eingebettet. Die Beschriftung NE 101 ist als Spielgestaltung gewählt und keiner konkreten Maschine zugeordnet. Vor Veröffentlichung Bezeichnung, Hoheitszeichen, Beschriftungen und Rechte prüfen. Lizenz noch offen.

- Blender/Scripts/naval_e.py mit naval_panels.py und naval_fit.py erzeugt Blender/Aircraft/Naval_E.blend, Assets/Models/Naval_E.glb und FlightData/NavalPaint.bin.
- Blender/Scripts/naval_station.py mit naval_instruments.py und eigenen Konsolenfunktionen erzeugt Blender/Aircraft/Naval_E_Cockpit.blend und FlightData/Station.bin.
- Tools/PaintNaval.py erzeugt Assets/Materials/NavalPaint.png mit 4096 × 4096 Pixeln. Unreal nutzt NavalPaint.uasset und die unter Tools/CreateLivery.py aufgebauten Materialien. Blender/Scripts/naval_preview.py erzeugt Studioansichten.

19.12.2026 · Ergänzung Naval E aus eigener Modellierung. Blender/Scripts/naval_wing.py erzeugt die Flügelprofile und getrennten Steuerflächen. Aktualisierte Exporte in Blender/Aircraft/Naval_E.blend, Assets/Models/Naval_E.glb und Unreal/Skyfront/Content/FlightData/NavalPaint.bin. Neutralstellung im Blender-Modell, Animation durch Unreal.

20.12.2026 · Sound und Musik für 0.3. Eigene prozedurale Synthese in Unreal/Skyfront/Source/Skyfront/SkySound.h. D-Moll-Motiv, Turbine, Strömung, Mechanik, Bodenlauf und Warntöne werden zur Laufzeit erzeugt. Keine externen Samples, Aufnahmen oder Musikdateien.
