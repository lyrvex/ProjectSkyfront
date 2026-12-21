"""Import Blender modules. One draw section per mesh, colours via four UV channels."""
from pathlib import Path
import unreal as ue
root=Path(__file__).resolve().parents[1]
folder='/Game/Skyfront/District'
assets=ue.EditorAssetLibrary
lib=ue.MaterialEditingLibrary
tools=ue.AssetToolsHelpers.get_asset_tools()
if not assets.does_directory_exist(folder): assets.make_directory(folder)
name='M_District'
m=assets.load_asset(folder+'/'+name) if assets.does_asset_exist(folder+'/'+name) else tools.create_asset(name,folder,ue.Material,ue.MaterialFactoryNew())
m.set_editor_property('used_with_instanced_static_meshes',True)
lib.delete_all_material_expressions(m)
def node(kind,x,y,**attrs):
    result=lib.create_material_expression(m,kind,x,y)
    for k,v in attrs.items(): result.set_editor_property(k,v)
    return result
coords={k:node(ue.MaterialExpressionTextureCoordinate,-1000,200*i,coordinate_index=i+1) for i,k in enumerate(['TintR','TintG','TintB','SurfaceType'])}
pos=node(ue.MaterialExpressionWorldPosition,-900,880)
tex=node(ue.MaterialExpressionTextureObject,-900,1120,texture=assets.load_asset('/Game/Skyfront/Materials/T_SF_Works4K'),sampler_type=ue.MaterialSamplerType.SAMPLERTYPE_MASKS)
def custom(inputs,code,slot,y,scalar=False):
    pins=[]
    for label in inputs:
        pin=ue.CustomInput()
        pin.set_editor_property('input_name',label)
        pins.append(pin)
    typ=ue.CustomMaterialOutputType
    c=node(ue.MaterialExpressionCustom,-350,y,inputs=pins,code=code,output_type=typ.CMOT_FLOAT1 if scalar else typ.CMOT_FLOAT3)
    for key,item in inputs.items(): assert lib.connect_material_expressions(item,'',c,key)
    assert lib.connect_material_property(c,'',slot)
P=ue.MaterialProperty
custom(dict(coords,Pos=pos,Grain=tex),"""
float3 base=float3(TintR.x,TintG.x,TintB.x);
float2 uv=(Pos.xy+Pos.z*float2(.37,.95))*.0016;
float3 d=Texture2DSample(Grain,GrainSampler,uv).rgb-.5;
float wear=SurfaceType.x<.3?d.g*.4+d.r*.12:d.b*.28;
return base*(1.+wear);
""",P.MP_BASE_COLOR,0)
custom({'Kind':coords['SurfaceType']},'return Kind.x>.9?.18:(Kind.x>.38?.43:.79);',P.MP_ROUGHNESS,430,True)
custom({'Kind':coords['SurfaceType']},'return float3(4.,3.4,2.4)*(1.-step(.08,abs(Kind.x-.75)));',P.MP_EMISSIVE_COLOR,670)
lib.recompile_material(m)
assert assets.save_loaded_asset(m,False)
for src in sorted((root/'Assets/Models/District').glob('*.fbx')):
    path=folder+'/'+src.stem
    if not assets.does_asset_exist(path) or ue.SystemLibrary.parse_param(ue.SystemLibrary.get_command_line(),'RefreshDistrict'):
        task=ue.AssetImportTask()
        task.filename=str(src)
        task.destination_path=folder
        task.destination_name=src.stem
        task.automated=True
        task.replace_existing=True
        task.save=True
        task.factory=ue.FbxFactory()
        opts=ue.FbxImportUI()
        opts.import_materials=False
        opts.import_textures=False
        opts.import_as_skeletal=False
        opts.static_mesh_import_data.set_editor_property('auto_generate_collision',False)
        opts.static_mesh_import_data.set_editor_property('generate_lightmap_u_vs',False)
        task.options=opts
        tools.import_asset_tasks([task])
    mesh=assets.load_asset(path)
    bounds=mesh.get_bounding_box()
    ext=bounds.max-bounds.min
    ue.log('DISTRICT %s %.1f %.1f %.1f'%(src.stem,ext.x,ext.y,ext.z))
    assert len(mesh.get_editor_property('static_materials'))==1,src.stem
    assert ext.x>0 and ext.y>0 and ext.z>0,src.stem
