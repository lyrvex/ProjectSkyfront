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
