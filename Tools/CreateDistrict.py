"""Import Blender modules. One draw section per mesh, colours via four UV channels."""
from pathlib import Path
import unreal as ue
root=Path(__file__).resolve().parents[1]
nature=ue.SystemLibrary.parse_param(ue.SystemLibrary.get_command_line(),'Nature')
kit='Weapons' if ue.SystemLibrary.parse_param(ue.SystemLibrary.get_command_line(),'Weapons') else 'Nature' if nature else 'District'
folder='/Game/Skyfront/'+kit
assets=ue.EditorAssetLibrary
lib=ue.MaterialEditingLibrary
tools=ue.AssetToolsHelpers.get_asset_tools()
if not assets.does_directory_exist(folder): assets.make_directory(folder)
name='M_'+kit
m=assets.load_asset(folder+'/'+name) if assets.does_asset_exist(folder+'/'+name) else tools.create_asset(name,folder,ue.Material,ue.MaterialFactoryNew())
m.set_editor_property('used_with_instanced_static_meshes',True)
lib.delete_all_material_expressions(m)
def node(kind,x,y,**attrs):
    result=lib.create_material_expression(m,kind,x,y)
    for k,v in attrs.items(): result.set_editor_property(k,v)
    return result
coords={k:node(ue.MaterialExpressionTextureCoordinate,-1000,200*i,coordinate_index=i+1) for i,k in enumerate(['TintR','TintG','TintB','SurfaceType'])}
pos=node(ue.MaterialExpressionWorldPosition,-900,880)
tex=node(ue.MaterialExpressionTextureObject,-900,1120,texture=assets.load_asset('/Game/Skyfront/Materials/'+('T_SF_Land4K' if nature else 'T_SF_Works4K')),sampler_type=ue.MaterialSamplerType.SAMPLERTYPE_MASKS)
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
if kit=='Weapons':
    uv=node(ue.MaterialExpressionTextureCoordinate,-970,-180,coordinate_index=0)
    job=ue.AssetImportTask()
    job.filename=str(root/'Assets/Materials/DartWrap.png')
    job.destination_path=folder
    job.automated=True
    job.replace_existing=True
    job.factory=ue.TextureFactory()
    tools.import_asset_tasks([job])
    wrap=job.get_objects()[0]
    wrap.set_editor_property('compression_settings',ue.TextureCompressionSettings.TC_DEFAULT)
    wrap.set_editor_property('srgb',True)
    assert assets.save_loaded_asset(wrap,False)
    decal=node(ue.MaterialExpressionTextureObject,-940,-340,texture=wrap)
    detail=dict(coords,UV=uv,MaskTex=tex,WrapTex=decal)
    custom(detail,'''float3 coat=float3(TintR.x,TintG.x,TintB.x);
        float grain=Texture2DSample(MaskTex,MaskTexSampler,UV).r;
        float marking=Texture2DSample(WrapTex,WrapTexSampler,UV).r;
        return coat*(.86+.25*grain)*(UV.x>1.9 ? marking*1.4 : 1.);''',P.MP_BASE_COLOR,0)
    custom(coords,'return abs(SurfaceType.x-.75)<.02 ? float3(25.,7.,.72) : float3(0.,0.,0.);',P.MP_EMISSIVE_COLOR,300)
    custom(detail,'''float wear=Texture2DSample(MaskTex,MaskTexSampler,UV).g;
        return .44-.36*SurfaceType.x+.14*wear;''',P.MP_ROUGHNESS,500,True)
    custom(coords,'return abs(SurfaceType.x-.45)<.02 ? .76 : .09;',P.MP_METALLIC,710,True)
elif nature:
    m.set_editor_property('two_sided',True)
    clock=node(ue.MaterialExpressionTime,-940,1480)
    tint=node(ue.MaterialExpressionPerInstanceRandom,-940,1700)
    custom(dict(coords,Pos=pos,Grain=tex,Tone=tint),"""
float3 base=float3(TintR.x,TintG.x,TintB.x);
float2 uv=(Pos.xy+float2(.42,.85)*Pos.z)*.00074;
float3 d=Texture2DSample(Grain,GrainSampler,uv).rgb-.5;
float wear=lerp(d.g*.68,d.r*.59,saturate(SurfaceType.x*12.));
return base*float3(.84+.33*Tone,.9+.2*Tone,.88+.15*Tone)*(1.+wear);
""",P.MP_BASE_COLOR,0)
    custom(dict(Pos=pos,TimeSec=clock,Bend=coords['SurfaceType']),"""
float wave=dot(Pos.xy,float2(.0017,.00086))-TimeSec*2.;
float gust=cos(wave)+.38*sin(wave*2.7+Pos.z*.013);
return float3(6.,2.,-.3)*gust*Bend.x*Bend.x;
""",P.MP_WORLD_POSITION_OFFSET,660)
    custom({'Bend':coords['SurfaceType']},'return .88+.06*Bend.x;',P.MP_ROUGHNESS,430,True)
else:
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
if nature:
    mask_name=folder+'/TuftMasks'
    refresh=ue.SystemLibrary.parse_param(ue.SystemLibrary.get_command_line(),'RefreshDistrict')
    if not assets.does_asset_exist(mask_name) or refresh:
        job=ue.AssetImportTask()
        job.filename=str(root/'Assets/Materials/TuftMasks.png')
        job.destination_path=folder
        job.automated=True
        job.replace_existing=True
        job.factory=ue.TextureFactory()
        tools.import_asset_tasks([job])
        mask=job.get_objects()[0]
        mask.set_editor_property('srgb',False)
        mask.set_editor_property('compression_settings',ue.TextureCompressionSettings.TC_MASKS)
        assert assets.save_loaded_asset(mask,False)
    mask=assets.load_asset(mask_name)
    assert mask.blueprint_get_size_x()==4096 and mask.blueprint_get_size_y()==4096
    name='M_Meadow'
    m=assets.load_asset(folder+'/'+name) if assets.does_asset_exist(folder+'/'+name) else tools.create_asset(name,folder,ue.Material,ue.MaterialFactoryNew())
    m.set_editor_property('used_with_instanced_static_meshes',True)
    m.set_editor_property('two_sided',True)
    m.set_editor_property('tangent_space_normal',False)
    m.set_editor_property('blend_mode',ue.BlendMode.BLEND_MASKED)
    lib.delete_all_material_expressions(m)
    uv=[node(ue.MaterialExpressionTextureCoordinate,-1050,160*i,coordinate_index=i) for i in range(5)]
    tex=node(ue.MaterialExpressionTextureObject,-940,960,texture=mask,sampler_type=ue.MaterialSamplerType.SAMPLERTYPE_MASKS)
    def sample(): return 'float3 tuft=Texture2DSample(Atlas,AtlasSampler,Coords).rgb;'
    custom(dict(Atlas=tex,Coords=uv[0],R=uv[1],G=uv[2],B=uv[3],H=uv[4]),sample()+"""
float3 base=float3(R.x,G.x,B.x);
return lerp(base,float3(.59,.37,.11),tuft.b)*(.57+tuft.g*.46)*(.37+.57*H.x);
""",P.MP_BASE_COLOR,0)
    fade=node(ue.MaterialExpressionPerInstanceFadeAmount,-850,1180)
    custom(dict(Atlas=tex,Coords=uv[0],Fade=fade),sample()+'return tuft.r*Fade;',P.MP_OPACITY_MASK,260,True)
    # Both sides of the blades receive skylight from above in world space.
    custom(dict(Coords=uv[0]),'return normalize(float3(.09*sin(Coords.x*225.),.05*cos(Coords.y*416.),1.));',P.MP_NORMAL,520)
    custom(dict(H=uv[4]),'return .89+.06*H.x;',P.MP_ROUGHNESS,590,True)
    custom(dict(H=uv[4]),'return .06+.03*H.x;',P.MP_SPECULAR,640,True)
    pos=node(ue.MaterialExpressionWorldPosition,-900,1460)
    clock=node(ue.MaterialExpressionTime,-940,1680)
    custom(dict(Pos=pos,TimeSec=clock,Bend=uv[4]),"""
float phase=dot(Pos.xy,float2(.0017,.00086))-TimeSec*2.;
return float3(5.,2.,-.3)*(cos(phase)+.38*sin(phase*2.7))*Bend.x*Bend.x;
""",P.MP_WORLD_POSITION_OFFSET,760)
    lib.recompile_material(m)
    assert assets.save_loaded_asset(m,False)
for src in sorted((root/'Assets/Models'/kit).glob('*.fbx')):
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
    ue.log(kit+' %s %.1f %.1f %.1f'%(src.stem,ext.x,ext.y,ext.z))
    assert len(mesh.get_editor_property('static_materials'))==1,src.stem
    assert (ext.x>0 or src.stem=="VapourCard") and ext.y>0 and ext.z>0,src.stem
