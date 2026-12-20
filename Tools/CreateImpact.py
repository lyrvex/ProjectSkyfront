import unreal as ue
from pathlib import Path
lib=ue.MaterialEditingLibrary
assets=ue.EditorAssetLibrary
folder='/Game/Skyfront/Materials'
name='M_SF_Impact'
path=folder+'/'+name
m=assets.load_asset(path) if assets.does_asset_exist(path) else ue.AssetToolsHelpers.get_asset_tools().create_asset(name,folder,ue.Material,ue.MaterialFactoryNew())
lib.delete_all_material_expressions(m)
m.set_editor_property('blend_mode',ue.BlendMode.BLEND_TRANSLUCENT)
m.set_editor_property('shading_model',ue.MaterialShadingModel.MSM_UNLIT)
m.set_editor_property('two_sided',True)
custom=lib.create_material_expression(m,ue.MaterialExpressionCustom,-450,0)
names=['Profile','Seed','Age','Heat','PuffAlpha']
pins=[]
for label in names:
    pin=ue.CustomInput()
    pin.set_editor_property('input_name',label)
    pins.append(pin)
custom.set_editor_property('inputs',pins)
custom.set_editor_property('output_type',ue.CustomMaterialOutputType.CMOT_FLOAT4)
custom.set_editor_property('code',(Path(__file__).resolve().parents[1]/'Assets/Materials/Impact.ush').read_text())
for i,label in enumerate(names):
    node=lib.create_material_expression(m,ue.MaterialExpressionScalarParameter if i else ue.MaterialExpressionTextureCoordinate,-900,i*165)
    if i:
        node.set_editor_property('parameter_name',label)
        if label=='PuffAlpha': node.set_editor_property('default_value',1.)
    assert lib.connect_material_expressions(node,'',custom,label)
for i,slot in enumerate([ue.MaterialProperty.MP_EMISSIVE_COLOR,ue.MaterialProperty.MP_OPACITY]):
    node=lib.create_material_expression(m,ue.MaterialExpressionComponentMask,-250,200*i)
    for channel in 'rgba': node.set_editor_property(channel,(channel=='a')==bool(i))
    assert lib.connect_material_expressions(custom,'',node,'')
    assert lib.connect_material_property(node,'',slot)
lib.recompile_material(m)
assert assets.save_loaded_asset(m,False)
ue.log('SKYMAT saved '+path)
