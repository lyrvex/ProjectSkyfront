import unreal as ue
from pathlib import Path
src=Path(__file__).resolve().parents[1]/'Assets/Materials'
lib=ue.MaterialEditingLibrary
assets=ue.EditorAssetLibrary
folder='/Game/Skyfront/Materials'
name='M_SF_Wreck'
path=folder+'/'+name
m=assets.load_asset(path) if assets.does_asset_exist(path) else ue.AssetToolsHelpers.get_asset_tools().create_asset(name,folder,ue.Material,ue.MaterialFactoryNew())
lib.delete_all_material_expressions(m)
m.set_editor_property('two_sided',True)
def node(kind,x,y,**attrs):
    result=lib.create_material_expression(m,kind,x,y)
    for k,v in attrs.items(): result.set_editor_property(k,v)
    return result
def link(a,b,pin,output=''):
    assert lib.connect_material_expressions(a,output,b,pin)
def output(a,slot):
    assert lib.connect_material_property(a,'',slot)
pins=[]
for label in ['XY','ZH','CoatSample','Damage','Cooling']:
    p=ue.CustomInput()
    p.set_editor_property('input_name',label)
    pins.append(p)
slate=(src/'Slate.ush').read_text()
assert 'return coat*' in slate
code=slate.replace('return coat*','float3 painted=coat*')+'\n'+(src/'Wreck.ush').read_text()
custom=node(ue.MaterialExpressionCustom,-650,0,inputs=pins,code=code,output_type=ue.CustomMaterialOutputType.CMOT_FLOAT4)
for i,label in enumerate(['XY','ZH','CoatSample','Damage']):
    uv=node(ue.MaterialExpressionTextureCoordinate,-1250,i*165,coordinate_index=i)
    if i==2:
        sampler=node(ue.MaterialExpressionTextureSample,-990,315,texture=assets.load_asset(folder+'/NavalPaint'))
        link(uv,sampler,'UVs')
        link(sampler,custom,label,'RGB')
    else: link(uv,custom,label)
link(node(ue.MaterialExpressionScalarParameter,-990,710,parameter_name='Cooling',default_value=1.),custom,'Cooling')
rgb=node(ue.MaterialExpressionComponentMask,-335,0,r=True,g=True,b=True,a=False)
alpha=node(ue.MaterialExpressionComponentMask,-460,300,r=False,g=False,b=False,a=True)
link(custom,rgb,'')
link(custom,alpha,'')
output(rgb,ue.MaterialProperty.MP_BASE_COLOR)
mul=node(ue.MaterialExpressionMultiply,-210,320)
link(alpha,mul,'A')
link(node(ue.MaterialExpressionConstant3Vector,-470,520,constant=ue.LinearColor(5.,.53,.036,1.)),mul,'B')
output(mul,ue.MaterialProperty.MP_EMISSIVE_COLOR)
output(node(ue.MaterialExpressionConstant,-250,-200,r=.71),ue.MaterialProperty.MP_ROUGHNESS)
output(node(ue.MaterialExpressionConstant,-250,-350,r=.39),ue.MaterialProperty.MP_METALLIC)
lib.recompile_material(m)
assert assets.save_loaded_asset(m,False)
ue.log('SKYMAT saved '+path)
