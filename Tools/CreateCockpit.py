"""Surface response for the eye-local Naval E station. Coordinates in centimetres."""
import unreal as ue
lib=ue.MaterialEditingLibrary
assets=ue.EditorAssetLibrary
folder='/Game/Skyfront/Materials'
name='M_SF_Cockpit'
path=folder+'/'+name
m=assets.load_asset(path) if assets.does_asset_exist(path) else ue.AssetToolsHelpers.get_asset_tools().create_asset(name,folder,ue.Material,ue.MaterialFactoryNew())
lib.delete_all_material_expressions(m)
def node(kind,x,y,**attrs):
    result=lib.create_material_expression(m,kind,x,y)
    for k,v in attrs.items():result.set_editor_property(k,v)
    return result
tint=node(ue.MaterialExpressionVectorParameter,-990,0,parameter_name='Color')
xy=node(ue.MaterialExpressionTextureCoordinate,-990,150,coordinate_index=0)
zh=node(ue.MaterialExpressionTextureCoordinate,-990,310,coordinate_index=1)
rim=node(ue.MaterialExpressionFresnel,-990,470,exponent=2.,base_reflect_fraction=.03)
tex=node(ue.MaterialExpressionTextureObject,-990,650,texture=assets.load_asset(folder+'/T_SF_Works4K'),sampler_type=ue.MaterialSamplerType.SAMPLERTYPE_MASKS)
mp=ue.MaterialProperty
def custom(slot,y,code,scalar=False):
    items=dict(Tint=tint,XY=xy,ZH=zh,Rim=rim,Grain=tex)
    inputs=[]
    for label in items:
        pin=ue.CustomInput()
        pin.set_editor_property('input_name',label)
        inputs.append(pin)
    kind=ue.CustomMaterialOutputType
    n=node(ue.MaterialExpressionCustom,-410,y,inputs=inputs,code=code,output_type=kind.CMOT_FLOAT1 if scalar else kind.CMOT_FLOAT3)
    for key,item in items.items():assert lib.connect_material_expressions(item,'',n,key)
    assert lib.connect_material_property(n,'',slot)
prefix="""float2 uv=(XY+ZH.x*float2(.583,.87))*.053;
float3 pat=Texture2DSample(Grain,GrainSampler,uv).rgb;
float k=ZH.y;
"""
custom(mp.MP_BASE_COLOR,0,prefix+"""
float grain=.76+.37*pat.r+.16*pat.g;
float3 coat=Tint.rgb*(grain+.085*Rim);
if(k==7.) return float3(.003,.011,.014)+Rim*float3(.014,.028,.03);
if(k==2.) return coat*(.78+.38*pat.b);
if(k==1.) return coat*(.7+.3*pat.g);
return coat;""")
custom(mp.MP_ROUGHNESS,290,prefix+"""return k==7.?.21:k==2.?.29+.19*pat.b:k==1.?.84:.53+.21*pat.g;""",True)
custom(mp.MP_METALLIC,510,"return ZH.y==2.?.74:ZH.y==3.?.29:.04;",True)
custom(mp.MP_EMISSIVE_COLOR,700,prefix+"""
float3 light=Tint.rgb*(.115+.07*pat.r);
if(k==7.) return float3(.003,.022,.018)*(.87+.13*cos(ZH.x*18.));
if(k==4.) return Tint.rgb*.56;
if(k==8.) return Tint.rgb*.47;
return light;""")
lib.recompile_material(m)
assert assets.save_loaded_asset(m,False)
