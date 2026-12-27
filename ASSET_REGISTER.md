# Asset-Register

## 27.12.2026 · Schnellstart und Startplatzwahl

Documentation/Startplatzwahl.png zeigt die eigene Einsatzkarte im Windows-Spiel. Die separat bezogenen Cockpitdaten verbleiben lokal im Projekt und in der privaten Spielkopie. Der Ordner Builds ist kein Distributionspaket.

## 27.12.2026 · Flugplätze, Versorgung und Höhenradar

Die 13 zusätzlichen Module der bearbeitbaren Blender/Environment/Theater.blend stammen aus dem eigenen Skript Blender/Scripts/theater.py. Die drei Ansichten Apron.png, Outpost.png und Summit.png entstanden mit Blender/Scripts/airfield_view.py aus eigenen Modellen. Die Ansicht des Vorfelds enthält auch den bestehenden Naval E und den Kontrollturm. Die beiden anderen Bilder zeigen die Teile für den Größenvergleich enger zusammengestellt. Das Gelände wird auf diesen Studioansichten durch eine Ebene ersetzt.

## 27.12.2026 · Wetterradar und Sichtlinien

Documentation/Radar.png stammt aus den vier eigenen Testrasterbildern von Tests/WeatherRadar.cpp und der Geländekarte Theater.bgra. Tools/PreviewRadar.ps1 setzt diese Daten zu einem Diagramm zusammen. Die Ausschnitte unten zeigen jeweils 18 × 10 km.

## 27.12.2026 · Rauchspur, Mündungsfeuer und Stereoton

Die Stereo-Hörprobe entsteht aus der eigenen Synthese in SkySound.h mit Tests/FlightEffects.cpp. Es wurden keine Ausschnitte der Referenzvideos oder fremden Tonaufnahmen übernommen. Die WAV-Datei ist ein lokales Testergebnis.

## 27.12.2026 · Visier und Cockpitinstrumente

Die Linienzeichen in Combiner.h sind im Projekt gezeichnet. Glass.png zeigt zwei Simulationen des C++-Zeichenstroms. Sie enthält weder Modellgeometrie noch Videomaterial.

## 27.12.2026 · Außenlasten und Fahrzeuge

Theater.blend enthält zusätzlich Kite, Stone, Cluster, Ferry, Begleitfahrzeug, Tankwagen, Schutzstellung und Feldzentrale. Eigene Blender-Modelle aus theater.py. Der Export enthält insgesamt 18 Module, 96 Abschnitte und 35.252 Dreiecke. Stations.png zeigt vier davon als separate Blender-Studie.

Am 27.12. waren Ausschnitte der drei zuvor gesperrten Referenzen abrufbar. Beim [Start ab 8:06](https://www.youtube.com/watch?v=IG9ZcOvxM_c&t=486s) steigt ein heller Ton im breiten Triebwerksgeräusch an. Das [Nachtkatapult ab 0:09](https://www.youtube.com/watch?v=BjKY9kYL57Y&t=9s) zeigt einen schmalen hellen Kern im warmen Decklicht. Dieser Ausschnitt belegt keinen Raketenstart. Beim [Vorbeiflug ab 0:15](https://www.youtube.com/watch?v=SOJ6yApmujg&t=15s) folgt auf einen kurzen Impuls ein abklingendes Rauschen. Nur als visuelle und akustische Orientierung genutzt. Keine fremden Bild- oder Tonspuren übernommen.

## 26.12.2026 · Infrastruktur an Fluss und Küste

Eigene Modelle für Skyfront. Blender/Environment/Theater.blend enthält zwei Flugplatzvarianten, Straße, Fachwerkbrücke, Tanklager, Fabrik mit Gleisen, Radar, Lkw, Kai und den Träger Resolute. Die bearbeitbaren Objekte und 59 Farbgruppen in Unreal/Skyfront/Content/FlightData/Theater.bin entstehen mit Blender/Scripts/theater.py. Die [Modellansicht](Documentation/Quay.png) stammt aus theater_view.py. Die [Geländekarte](Documentation/Theater.png) zeigt das Raster mit Straßen und neun Pisten. Die Übersicht und die Modellansicht enthalten keine importierten Cockpitteile.


## 26. Dezember 2026 · Lokale F-16-Variante und Karte

Die lokale Cockpitvariante kombiniert das eigene Naval-E-Cockpit mit Teilen des [FlightGear F-16](https://github.com/NikolaiVChr/f16/tree/01fbeda944e8630af447296100650b1bec729a9d). © 2023 Erik Hofman und [Mitwirkende](https://github.com/NikolaiVChr/f16/blob/01fbeda944e8630af447296100650b1bec729a9d/authors.txt), [GPL 2 oder später](https://github.com/NikolaiVChr/f16/blob/01fbeda944e8630af447296100650b1bec729a9d/copyright.txt). Bezogen wurden die AC3D-Modelle cockpit, f16_war_hud, mfd und beide MLU-Seitenkonsolen. Blender importiert ausgewählte Teile, ordnet Achsen und Materialien zu und richtet die drei MFDs und das HUD auf den bestehenden Sitz aus. Rahmen, Bug, Schubhebel und Steuerknüppel des Naval E bleiben erhalten. Die drei MFDs sind eine eigene Anordnung.

Blender/Aircraft/FalconLocal enthält die Originale, LICENSE, copyright.txt, authors.txt, Falcon.blend und FlightDeck.glb. Der GLB enthält die importierten Teile. Die lokale Station.bin liegt in Unreal/Skyfront/Saved/Falcon. Diese Dateien sind von Git ausgenommen. Keine Weitergabe der Kombination mit Unreal vor Lizenzprüfung. Das eigene Cockpit in Content bleibt unverändert. Theater.bgra und Documentation/Theater.png stammen aus der Skyfront-Höhenfunktion. Die Audiodaten werden synthetisiert. Aus den YouTube-Referenzen wurden keine Aufnahmen übernommen.


Die eigenen Inhalte entstanden im Skyfront-Projekt. Ihre Lizenz ist noch offen. Bei neuen Inhalten Quelle, Urheber, Nutzungsrechte und Exportpfad ergänzen.

## Waffentraining

Eigene Modelle Dart, Scout und Flare in Blender 5.2.3. Bearbeitbar unter Blender/Environment/Weapons.blend. Blender/Scripts/weapons.py exportiert nach Assets/Models/Weapons. Unreal-Import unter Content/Skyfront/Weapons. Eigene Synthese in SkySound.h für Kanone, Erfassung, Antrieb und Treffer. Keine externen Samples.

## Naval E

| Bestandteil | Quelle und Ausgabe |
| --- | --- |
| Außenmodell und Steuerflächen | [naval_e.py](Blender/Scripts/naval_e.py) nutzt `naval_pilot.py`, `naval_panels.py`, `naval_fit.py` und `naval_wing.py`. Daraus entstehen [Naval_E.blend](Blender/Aircraft/Naval_E.blend), [Naval_E.glb](Assets/Models/Naval_E.glb) und `FlightData/NavalPaint.bin`. |
| Cockpit | [naval_station.py](Blender/Scripts/naval_station.py) nutzt `station.py`, `naval_controls.py`, `naval_pack.py` und `naval_instruments.py` für [Naval_E_Cockpit.blend](Blender/Aircraft/Naval_E_Cockpit.blend) und `FlightData/Station.bin`. |
| Geländedetails und Oberflächen | [BakeDetail.py](Tools/BakeDetail.py) erzeugt aus mathematischen Funktionen und einem festen Zufallsstartwert zwei eigene Maskentexturen mit je 4096 × 4096 Pixeln. T_SF_Land4K enthält Gras, Fels und Sand. T_SF_Works4K enthält Asphaltkörnung, Beton und gebürstetes Metall. Keine externen Bildvorlagen. |
| Lackierung und Abzeichen | [PaintNaval.py](Tools/PaintNaval.py) erzeugt [NavalPaint.png](Assets/Materials/NavalPaint.png) in 4096 × 4096 Pixeln. Unreal nutzt `NavalPaint.uasset` mit den Materialien aus `CreateLivery.py`. |

Als visuelle Referenzen dienten Fotos, [Maßangaben der US Navy](https://www.navy.mil/Resources/Fact-Files/Display-FactFiles/Article/2383479/fa-18a-d-hornet-and-fa-18ef-super-hornet-strike-fighter/), eine [Dreiseitenansicht](https://commons.wikimedia.org/wiki/File:F18_schem_02.gif) und ein [Cockpitfoto](https://commons.wikimedia.org/wiki/File:F-18E_cockpit_m02006112600499.jpg). Weitere Bildreferenzen sind die [Pilotenausrüstung](https://www.airlant.usff.navy.mil/Press-Room/News-Stories/Article/3503575/vfa-83-conducts-airborne-change-of-command/) und [Unterflügelträger](https://www.twz.com/air/navy-ea-18g-growlers-get-aim-9x-super-hornets-can-now-carry-more-sidewinders). Daraus wurden keine Bilder oder Modelle eingebettet.

**Vor einer Veröffentlichung prüfen** – Bezeichnung, Hoheitszeichen, Beschriftungen und kommerzielle Nutzungsrechte. Die Kennung NE 101 ist für das Spiel gewählt und keiner konkreten Maschine zugeordnet.

## Welt, Effekte und Ton

- **Wetter** – Eigene räumliche Niederschlags-, Blitz- und Sterngeometrie in Weather.cpp. Die Shader Precip.ush und WetRunway.ush werden mit Tools/CreateWeather.py in M_SF_Precip und M_SF_WetRunway übersetzt. Eigener synthetischer Regen und Donner. Die vorhandenen Unreal-Wolken und das Bahnlichtmaterial werden weiterverwendet.

- **Fototexturen für den Boden** – Quelle [Poly Haven](https://polyhaven.com/license), CC0, kommerzielle Nutzung erlaubt. Am 21.12.2026 in 4096 × 4096 importiert. [Clean Asphalt](https://polyhaven.com/a/clean_asphalt) von Dimitrios Savva und [Leafy Grass](https://polyhaven.com/a/leafy_grass) von Charlotte Baglioni liefern Farbe und DirectX-Normalen. Die Farbkarten [Aerial Asphalt 01](https://polyhaven.com/a/aerial_asphalt_01) und [Aerial Grass Rock](https://polyhaven.com/a/aerial_grass_rock) stammen von Rob Tuytel, [Sparse Grass](https://polyhaven.com/a/sparse_grass) von Amal Kumar. [FetchGround.py](Tools/FetchGround.py) bezieht die Originale und prüft die Prüfsummen aus dem Anbieter-Katalog.
- **Stadt und Flugplätze** – 32 eigene Module aus [District.blend](Blender/Environment/District.blend), erzeugt mit [district.py](Blender/Scripts/district.py). Zwölf Hausvarianten, Markthalle, Straßenmöbel, Fahrzeuge, Linden, Tower, zwei Hangarvarianten, Bahnbeläge, Markierungen und Leuchten. Die [FBX-Dateien](Assets/Models/District) verwenden eigene Farbwerte und vorhandene Skyfront-Materialien. Keine neuen Fremdassets.
- **Natur im Tal** – [Nature.blend](Blender/Environment/Nature.blend) enthält 15 eigene Modelle aus [nature.py](Blender/Scripts/nature.py). Eiche, Birke, Buche, zwei Kiefern, drei Sträucher, drei Felsgruppen, drei Grasbüschel und Weizen. Die [FBX-Exporte](Assets/Models/Nature) verwenden die eigene Detailmaske T_SF_Land4K sowie [TuftMasks.png](Assets/Materials/TuftMasks.png) aus [BakeStems.py](Tools/BakeStems.py). Keine neuen Fremdassets.
- **Landschaft und Flugplatz** – Eigene Geometrie in `Archipelago.h` und `SkyJet.cpp`. Eigene [Shader](Assets/Materials) für Gelände, Wasser, Gebäude, Bahn, Lackierung, Düsen und Kondensation. Unreal-Materialien liegen unter `Content/Skyfront/Materials`.
- **Menü und HUD** – Eigene Vektorgrafik in `FlightUI.h`. Die Schrift stammt aus Unreals mitgelieferter Slate-Standardschriftfamilie Roboto. Es wurden keine externen Schriftdateien hinzugefügt.
- **Absturz** – Eigener [Shader](Assets/Materials/Impact.ush) für Rauch und Feuer. [CreateImpact.py](Tools/CreateImpact.py) erzeugt das Material `M_SF_Impact`. Das Wrack nutzt den eigenen Lackatlas, die Geometrie des Naval E und den [Schadensshader](Assets/Materials/Wreck.ush) aus [CreateWreck.py](Tools/CreateWreck.py). Triebwerksbrände verwenden dasselbe Aufprallmaterial, die inneren Flügelstege das abgekühlte Wrackmaterial. Der Knall entsteht in `SkySound.h` ohne Fremdaufnahmen.
- **Wald** – [conifers.py](Blender/Scripts/conifers.py) erzeugt [Conifers.blend](Blender/Environment/Conifers.blend) sowie `Spruce.fbx` und `Fir.fbx` in [Assets/Models](Assets/Models). Unreal-Meshes unter `Content/Skyfront/Forest`.
- **Cockpitbedienelemente** – Steuerknüppel und Schubhebel stammen aus dem eigenen Blender-Modell. Cockpit.cpp animiert beide Gruppen. Das Material M_SF_Cockpit kombiniert die vorhandene Works4K-Oberfläche mit den Farben der Bauteile. Die Karte nutzt das eigene Höhenfeld.
- **Engine-Inhalte** – BasicShapes, BasicShapeMaterial und `m_SimpleVolumetricCloud_Inst` stammen aus Unreal Engine 5.7.4.
- **Musik und Fluggeräusche** – [SkySound.h](Unreal/Skyfront/Source/Skyfront/SkySound.h) erzeugt das D-Moll-Motiv, Turbine, Fahrtwind, Mechanik, Bodenlauf und Warnsignale zur Laufzeit. Keine externen Samples.

## Frühere SF-22

Die eigenen Versionen 1 bis 4 und die Pilotensicht bleiben unter [Blender/Aircraft](Blender/Aircraft) erhalten. Die Generatoren `ghost*.py`, `export_ghost.py` und `station.py` liegen in [Blender/Scripts](Blender/Scripts). Die GLB-Exporte enthalten Blender-Materialien. `Ghost.inl` gehört zum früheren Geometrieexport.

[Modelle und Materialien neu erzeugen](TECHNICAL_DESIGN.md)

22.12.2026 · Eigene Dart-Fassung mit 2.024 Blender-Punkten, vier hinteren und vier vorderen Flächen, Sucherkappe und Übungsstreifen. Die eigene Textur DartWrap.png (4096 × 512) entsteht mit Tools/PaintDart.py und der Pillow-Standardschrift. Rauheit und feine Unebenheiten im Farbauftrag nutzen die vorhandene Works4K-Maske. Die Blender-Fläche VapourCard verwendet M_SF_Impact. Die Kanonenöffnung in Naval_E.blend entsteht in naval_fit.py.

Als visuelle Orientierung dienten die [Bugkanone der F/A-18E/F bei General Dynamics](https://www.gdots.com/wp-content/uploads/2025/11/400003005-20mm-F-A-18-E-F-Gatling-Gun-System-ARMAMENT.pdf) und die [Flügelspitzenbelegung im Super-Hornet-Handbuch, S. 11](https://downloads.justflight.com/products/JFF003245/FA-18%20Super%20Hornet%20Manual.pdf#page=11). Keine fremden Modelle, Fotos oder Tonaufnahmen übernommen.

22.12.2026 · Eigener Nachbrenner-Shader in Assets/Materials/Exhaust.ush auf der bestehenden Geometrie. Tools/CreateExhaust.ps1 erzeugt M_SF_Exhaust. Eigene Synthese und Hörprobe ohne fremde Samples.

22.12.2026 · Eigene Blender-Geometrie für Helmschale, Visier, Maske, sitzenden Piloten, Schienen, Träger und Bedienelemente. M_SF_Cockpit verwendet die vorhandene Projektmaske T_SF_Works4K. Das Foto der US Navy zur VFA-83 diente als visuelle Referenz für Haltung und Ausrüstung. Keine fremden Modelle, Audio- oder Bilddaten eingebettet.

## Einsatzmodus am 23. Dezember 2026

- `naval_trim.py` erzeugt die geformten Cockpitbauteile über `naval_station.py`. Eigenmodell.
- `Blender/Scripts/operations.py` erzeugt Transporter, Fahrwerk, Fahrzeug, Radar und Fallschirm als Eigenmodelle in `Blender/Aircraft/Operations.blend` sowie `FlightData/Operations.bin`. Für die KI werden das eigene Naval-E-Modell und die Dart wiederverwendet.
- `FlightData/Radio.wav` ist ein mit OpenAI Sound für Skyfront erzeugter Funkquittungston, 0,7 s, 48 kHz, Stereo, PCM16. Eine Arbeitskopie und die Fortsetzungsdatei bleiben lokal unter Builds. Vor kommerzieller Veröffentlichung Nutzungsbedingungen erneut prüfen.
