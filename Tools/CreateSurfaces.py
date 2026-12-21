import unreal as ue
from pathlib import Path
src=Path(__file__).resolve().parents[1]/"Assets/Materials"
lib=ue.MaterialEditingLibrary
assets=ue.EditorAssetLibrary
folder="/Game/Skyfront/Materials"
if not assets.does_directory_exist(folder):
    assets.make_directory(folder)
for stem,rough in [("Runway",.88),("Hills",.93),("Apron",.81),("Sea",.52),("Shutter",.51),("Cladding",.67),("Stripe",.91),("Lamp",.3)]:
    if ue.SystemLibrary.parse_param(ue.SystemLibrary.get_command_line(),"SeaOnly") and stem!="Sea":
        continue
    if ue.SystemLibrary.parse_param(ue.SystemLibrary.get_command_line(),"FieldOnly") and stem not in ("Apron","Runway","Shutter","Cladding","Stripe","Lamp"):
        continue
    if ue.SystemLibrary.parse_param(ue.SystemLibrary.get_command_line(),"HillsOnly") and stem!="Hills":
        continue
    if ue.SystemLibrary.parse_param(ue.SystemLibrary.get_command_line(),"GroundOnly") and stem not in ("Hills","Runway","Apron"):
        continue
    name="M_SF_"+stem
    path=folder+"/"+name
    m=assets.load_asset(path) if assets.does_asset_exist(path) else ue.AssetToolsHelpers.get_asset_tools().create_asset(name,folder,ue.Material,ue.MaterialFactoryNew())
    if not m: raise RuntimeError(path)
    if stem in ("Lamp","Stripe"):
        m.set_editor_property("used_with_instanced_static_meshes",True)
    lib.delete_all_material_expressions(m)
    pos=lib.create_material_expression(m,ue.MaterialExpressionWorldPosition,-920,-140)
    custom=lib.create_material_expression(m,ue.MaterialExpressionCustom,-480,-140)
    pin=ue.CustomInput()
    pin.set_editor_property("input_name","Pos")
    pins=[pin]
    if stem=="Hills":
        direction=ue.CustomInput()
        direction.set_editor_property("input_name","TerrainNormal")
        pins.append(direction)
    if stem=="Sea":
        for param in ("Clock","Eye","Bed"):
            data=ue.CustomInput()
            data.set_editor_property("input_name",param)
            pins.append(data)
    custom.set_editor_property("inputs",pins)
    custom.set_editor_property("output_type",ue.CustomMaterialOutputType.CMOT_FLOAT3)
    custom.set_editor_property("description","SF "+stem)
    custom.set_editor_property("code",(src/"Noise.ush").read_text()+"\n"+(src/(stem+".ush")).read_text())
    assert lib.connect_material_expressions(pos,"",custom,"Pos")
    assert lib.connect_material_property(custom,"",ue.MaterialProperty.MP_BASE_COLOR)
    if stem=="Hills":
        normal=lib.create_material_expression(m,ue.MaterialExpressionPixelNormalWS,-920,90)
        assert lib.connect_material_expressions(normal,"",custom,"TerrainNormal")
    if stem=="Lamp":
        assert lib.connect_material_property(custom,"",ue.MaterialProperty.MP_EMISSIVE_COLOR)
    scalar=lib.create_material_expression(m,ue.MaterialExpressionConstant,-390,240)
    scalar.set_editor_property("r",rough)
    assert lib.connect_material_property(scalar,"",ue.MaterialProperty.MP_ROUGHNESS)
    if stem=="Sea":
        time=lib.create_material_expression(m,ue.MaterialExpressionTime,-920,0)
        eye=lib.create_material_expression(m,ue.MaterialExpressionCameraVectorWS,-920,160)
        assert lib.connect_material_expressions(time,"",custom,"Clock")
        assert lib.connect_material_expressions(eye,"",custom,"Eye")
        bed=lib.create_material_expression(m,ue.MaterialExpressionTextureCoordinate,-920,310)
        assert lib.connect_material_expressions(bed,"",custom,"Bed")
        normal=lib.create_material_expression(m,ue.MaterialExpressionCustom,-480,510)
        normal.set_editor_property("inputs",pins[:2])
        normal.set_editor_property("output_type",ue.CustomMaterialOutputType.CMOT_FLOAT3)
        normal.set_editor_property("code",(src/"Noise.ush").read_text()+"\n"+(src/"SeaNormal.ush").read_text())
        assert lib.connect_material_expressions(pos,"",normal,"Pos")
        assert lib.connect_material_expressions(time,"",normal,"Clock")
        assert lib.connect_material_property(normal,"",ue.MaterialProperty.MP_NORMAL)
    else:
        spec=lib.create_material_expression(m,ue.MaterialExpressionConstant,-390,420)
        spec.set_editor_property("r",.12)
        assert lib.connect_material_property(spec,"",ue.MaterialProperty.MP_SPECULAR)
    lib.recompile_material(m)
    assert assets.save_loaded_asset(m,False)
    ue.log("SKYMAT saved "+path)

if ue.SystemLibrary.parse_param(ue.SystemLibrary.get_command_line(),"Vapour"):
    exec(Path(__file__).with_name("CreateVapour.py").read_text())
