import unreal as ue
from pathlib import Path
src=Path(__file__).resolve().parents[1]/"Assets"
lib=ue.MaterialEditingLibrary
assets=ue.EditorAssetLibrary
tools=ue.AssetToolsHelpers.get_asset_tools()
folder="/Game/Skyfront/Forest"
if not assets.does_directory_exist(folder):
    assets.make_directory(folder)
for stem in ("Spruce","Fir"):
    if not assets.does_asset_exist(folder+"/"+stem):
        task=ue.AssetImportTask()
        task.filename=str(src/"Models"/(stem+".fbx"))
        task.destination_path=folder
        task.destination_name=stem
        task.automated=True
        task.save=True
        task.factory=ue.FbxFactory()
        opts=ue.FbxImportUI()
        opts.import_materials=False
        opts.import_textures=False
        opts.import_as_skeletal=False
        opts.static_mesh_import_data.set_editor_property("auto_generate_collision",False)
        opts.static_mesh_import_data.set_editor_property("generate_lightmap_u_vs",False)
        task.options=opts
        tools.import_asset_tasks([task])
        ue.log("SKYTREE "+str(task.imported_object_paths))
    mesh=assets.load_asset(folder+"/"+stem)
    size=mesh.get_bounding_box().max.z
    ue.log("SKYTREE "+stem+" height "+str(size))
    assert 1550<size<1650
name="M_SF_Conifer"
folder="/Game/Skyfront/Materials"
path=folder+"/"+name
m=assets.load_asset(path) if assets.does_asset_exist(path) else tools.create_asset(name,folder,ue.Material,ue.MaterialFactoryNew())
lib.delete_all_material_expressions(m)
m.set_editor_property("used_with_instanced_static_meshes",True)
custom=lib.create_material_expression(m,ue.MaterialExpressionCustom,-440,0)
pins=[]
nodes=[("Pos",ue.MaterialExpressionWorldPosition),("Shade",ue.MaterialExpressionTextureCoordinate),("Tint",ue.MaterialExpressionPerInstanceRandom)]
for label,kind in nodes:
    pin=ue.CustomInput()
    pin.set_editor_property("input_name",label)
    pins.append(pin)
custom.set_editor_property("inputs",pins)
custom.set_editor_property("output_type",ue.CustomMaterialOutputType.CMOT_FLOAT3)
custom.set_editor_property("code",(src/"Materials/Noise.ush").read_text()+"\n"+(src/"Materials/Conifer.ush").read_text())
for i,(label,kind) in enumerate(nodes):
    node=lib.create_material_expression(m,kind,-900,i*145)
    assert lib.connect_material_expressions(node,"",custom,label)
assert lib.connect_material_property(custom,"",ue.MaterialProperty.MP_BASE_COLOR)
for i,(prop,value) in enumerate([(ue.MaterialProperty.MP_ROUGHNESS,.94),(ue.MaterialProperty.MP_SPECULAR,.11)]):
    scalar=lib.create_material_expression(m,ue.MaterialExpressionConstant,-390,240+i*160)
    scalar.set_editor_property("r",value)
    assert lib.connect_material_property(scalar,"",prop)
lib.recompile_material(m)
assert assets.save_loaded_asset(m,False)
ue.log("SKYTREE saved "+path)
