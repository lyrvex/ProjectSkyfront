import unreal as ue
from pathlib import Path
src=Path(__file__).resolve().parents[1]/"Assets/Materials"
lib=ue.MaterialEditingLibrary
assets=ue.EditorAssetLibrary
folder="/Game/Skyfront/Materials"
name="M_SF_Exhaust"
path=folder+"/"+name
m=assets.load_asset(path) if assets.does_asset_exist(path) else ue.AssetToolsHelpers.get_asset_tools().create_asset(name,folder,ue.Material,ue.MaterialFactoryNew())
lib.delete_all_material_expressions(m)
m.set_editor_property("blend_mode",ue.BlendMode.BLEND_ADDITIVE)
m.set_editor_property("shading_model",ue.MaterialShadingModel.MSM_UNLIT)
m.set_editor_property("two_sided",True)
custom=lib.create_material_expression(m,ue.MaterialExpressionCustom,-450,0)
pins=[]
for label in ("Profile","Boost","Power","Clock","Eye","Radial","NormalWS"):
    pin=ue.CustomInput()
    pin.set_editor_property("input_name",label)
    pins.append(pin)
custom.set_editor_property("inputs",pins)
custom.set_editor_property("output_type",ue.CustomMaterialOutputType.CMOT_FLOAT3)
custom.set_editor_property("code",(src/"Exhaust.ush").read_text())
for i,(label,kind) in enumerate([("Profile",ue.MaterialExpressionTextureCoordinate),("Boost",ue.MaterialExpressionScalarParameter),("Power",ue.MaterialExpressionScalarParameter),("Clock",ue.MaterialExpressionTime),("Eye",ue.MaterialExpressionCameraVectorWS),("Radial",ue.MaterialExpressionTextureCoordinate),("NormalWS",ue.MaterialExpressionPixelNormalWS)]):
    node=lib.create_material_expression(m,kind,-900,i*165)
    if label=="Radial":
        node.set_editor_property("coordinate_index",1)
    if i in (1,2):
        node.set_editor_property("parameter_name",label)
    assert lib.connect_material_expressions(node,"",custom,label)
assert lib.connect_material_property(custom,"",ue.MaterialProperty.MP_EMISSIVE_COLOR)
lib.recompile_material(m)
assert assets.save_loaded_asset(m,False)
ue.log("SKYMAT saved "+path)
