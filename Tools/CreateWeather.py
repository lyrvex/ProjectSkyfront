import unreal as ue
from pathlib import Path
src=Path(__file__).resolve().parents[1]/'Assets/Materials'
lib=ue.MaterialEditingLibrary
assets=ue.EditorAssetLibrary
folder='/Game/Skyfront/Materials'

def material(name):
    path=folder+'/'+name
    m=assets.load_asset(path) if assets.does_asset_exist(path) else ue.AssetToolsHelpers.get_asset_tools().create_asset(name,folder,ue.Material,ue.MaterialFactoryNew())
    lib.delete_all_material_expressions(m)
    m.set_editor_property('two_sided',True)
    return m

def custom(m,code,inputs,kind):
    c=lib.create_material_expression(m,ue.MaterialExpressionCustom,-480,0)
    pins=[]
    for name in inputs:
        pin=ue.CustomInput()
        pin.set_editor_property('input_name',name)
        pins.append(pin)
    c.set_editor_property('inputs',pins)
    c.set_editor_property('output_type',kind)
    c.set_editor_property('code',code)
    for name,node in inputs.items():
        assert lib.connect_material_expressions(node,'',c,name)
    return c

def output(m,c,attribute,alpha=False):
    mask=lib.create_material_expression(m,ue.MaterialExpressionComponentMask,-250,200 if alpha else 0)
    for channel in 'rgba': mask.set_editor_property(channel,(channel=='a')==alpha)
    assert lib.connect_material_expressions(c,'',mask,'')
    assert lib.connect_material_property(mask,'',attribute)

def save(m):
    lib.recompile_material(m)
    assert assets.save_loaded_asset(m,False)
    ue.log('SKYWEATHER saved '+m.get_name())

m=material('M_SF_Precip')
m.set_editor_property('blend_mode',ue.BlendMode.BLEND_TRANSLUCENT)
m.set_editor_property('shading_model',ue.MaterialShadingModel.MSM_UNLIT)
uv={}
for index,name in enumerate(['LocalUV','Style']):
    node=lib.create_material_expression(m,ue.MaterialExpressionTextureCoordinate,-860,index*180)
    node.set_editor_property('coordinate_index',index)
    uv[name]=node
c=custom(m,(src/'Precip.ush').read_text(),uv,ue.CustomMaterialOutputType.CMOT_FLOAT4)
output(m,c,ue.MaterialProperty.MP_EMISSIVE_COLOR)
output(m,c,ue.MaterialProperty.MP_OPACITY,True)
save(m)

m=material('M_SF_WetRunway')
pos=lib.create_material_expression(m,ue.MaterialExpressionWorldPosition,-950,0)
wet=lib.create_material_expression(m,ue.MaterialExpressionScalarParameter,-950,200)
wet.set_editor_property('parameter_name','Wetness')
time=lib.create_material_expression(m,ue.MaterialExpressionScalarParameter,-950,420)
time.set_editor_property('parameter_name','Seconds')
code=(src/'Noise.ush').read_text()+'\n'+(src/'Runway.ush').read_text().replace('return lerp(asphalt','float3 surface=lerp(asphalt')+'\n'+(src/'WetRunway.ush').read_text()
c=custom(m,code,dict(Pos=pos,Wetness=wet,Seconds=time),ue.CustomMaterialOutputType.CMOT_FLOAT4)
output(m,c,ue.MaterialProperty.MP_BASE_COLOR)
output(m,c,ue.MaterialProperty.MP_ROUGHNESS,True)
# Match the dry apron and soil at the boundary. Water restores stronger highlights.
spec=custom(m,'return lerp(.12,.5,saturate(Wetness));',dict(Wetness=wet),ue.CustomMaterialOutputType.CMOT_FLOAT1)
assert lib.connect_material_property(spec,'',ue.MaterialProperty.MP_SPECULAR)
save(m)
