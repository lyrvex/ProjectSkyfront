import unreal as ue
from pathlib import Path
src=Path(__file__).resolve().parents[1]/"Assets/Materials"
lib=ue.MaterialEditingLibrary
assets=ue.EditorAssetLibrary
folder="/Game/Skyfront/Materials"
for stem,rough,metal in [("Slate",.74,.06),("Titanium",.35,.76),("Carbon",.83,.08),("Visor",.14,.18)]:
    name="M_SF_"+stem
    path=folder+"/"+name
    m=assets.load_asset(path) if assets.does_asset_exist(path) else ue.AssetToolsHelpers.get_asset_tools().create_asset(name,folder,ue.Material,ue.MaterialFactoryNew())
    if not m: raise RuntimeError(path)
    lib.delete_all_material_expressions(m)
    if stem=="Visor":
        m.set_editor_property("blend_mode",ue.BlendMode.BLEND_TRANSLUCENT)
        m.set_editor_property("translucency_lighting_mode",ue.TranslucencyLightingMode.TLM_SURFACE_PER_PIXEL_LIGHTING)
    custom=lib.create_material_expression(m,ue.MaterialExpressionCustom,-480,-140)
    pins=[]
    for label in ("XY","ZH","Edge"):
        pin=ue.CustomInput()
        pin.set_editor_property("input_name",label)
        pins.append(pin)
    custom.set_editor_property("inputs",pins)
    custom.set_editor_property("output_type",ue.CustomMaterialOutputType.CMOT_FLOAT3)
    custom.set_editor_property("description","SF-22 "+stem)
    custom.set_editor_property("code",(src/(stem+".ush")).read_text())
    for i,label in enumerate(("XY","ZH")):
        uv=lib.create_material_expression(m,ue.MaterialExpressionTextureCoordinate,-920,-260+i*130)
        uv.set_editor_property("coordinate_index",i)
        assert lib.connect_material_expressions(uv,"",custom,label)
    edge=lib.create_material_expression(m,ue.MaterialExpressionFresnel,-920,100)
    assert lib.connect_material_expressions(edge,"",custom,"Edge")
    assert lib.connect_material_property(custom,"",ue.MaterialProperty.MP_BASE_COLOR)
    for i,(prop,value) in enumerate([(ue.MaterialProperty.MP_ROUGHNESS,rough),(ue.MaterialProperty.MP_METALLIC,metal)]):
        scalar=lib.create_material_expression(m,ue.MaterialExpressionConstant,-390,240+i*160)
        scalar.set_editor_property("r",value)
        assert lib.connect_material_property(scalar,"",prop)
    if stem=="Visor":
        edge.set_editor_property("base_reflect_fraction",.59)
        edge.set_editor_property("exponent",2.4)
        assert lib.connect_material_property(edge,"",ue.MaterialProperty.MP_OPACITY)
    if stem=="Slate":
        spec=lib.create_material_expression(m,ue.MaterialExpressionConstant,-390,590)
        spec.set_editor_property("r",.14)
        assert lib.connect_material_property(spec,"",ue.MaterialProperty.MP_SPECULAR)
    lib.recompile_material(m)
    assert assets.save_loaded_asset(m,False)
    ue.log("SKYMAT saved "+path)
