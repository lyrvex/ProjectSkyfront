from pathlib import Path
import unreal as ue

root=Path(__file__).resolve().parents[1]
folder='/Game/Skyfront/Materials'
assets=ue.EditorAssetLibrary
lib=ue.MaterialEditingLibrary
tools=ue.AssetToolsHelpers.get_asset_tools()

def farm_shader():
    # Bound each cluster before testing rotated plots. No texture derivatives in branches.
    layout=root/'Unreal/Skyfront/Source/Skyfront/FarmPlots.inl'
    groups={}
    for line in layout.read_text().splitlines():
        if line.startswith('{'):
            x,y,c,s,w,h,wheat=map(float,line[1:-2].split(','))
            groups.setdefault((c,s),[]).append((x,y,w,h,wheat))
    # Skip entire regions outside their bounds before evaluating individual groups.
    def regions(items):
        if len(items)==1:
            return items[0][4]
        x0=min(i[0] for i in items)
        x1=max(i[1] for i in items)
        y0=min(i[2] for i in items)
        y1=max(i[3] for i in items)
        axis=0 if x1-x0>y1-y0 else 2
        items.sort(key=lambda i:i[axis]+i[axis+1])
        mid=len(items)//2
        return (f'[branch] if(p.x>{x0:.1f} && p.x<{x1:.1f} && p.y>{y0:.1f} && p.y<{y1:.1f}){{'
                +regions(items[:mid])+regions(items[mid:])+'}')

    boxes=[]
    parcel=0
    for (c,s),plots in groups.items():
        code=[]
        left=min(x-abs(c)*w-abs(s)*h for x,y,w,h,_ in plots)-2
        right=max(x+abs(c)*w+abs(s)*h for x,y,w,h,_ in plots)+2
        bottom=min(y-abs(s)*w-abs(c)*h for x,y,w,h,_ in plots)-2
        top=max(y+abs(s)*w+abs(c)*h for x,y,w,h,_ in plots)+2
        code.append(f'[branch] if(p.x>{left:.1f} && p.x<{right:.1f} && p.y>{bottom:.1f} && p.y<{top:.1f}){{')
        for x,y,w,h,wheat in plots:
            parcel+=1
            code.append(f"""{{float2 dxy=p-float2({x},{y});
float2 q=float2(dot(dxy,float2({c},{s})),dot(dxy,float2({-s},{c})));
float edgeDist=min({w}-abs(q.x),{h}-abs(q.y));
if(edgeDist>rim){{rim=edgeDist;cropDepth=q.y+{h};cereal={wheat};parcel={parcel}.;}}}}""")
        code.append('}')
        boxes.append((left,right,bottom,top,'\n'.join(code)))
    assert parcel>0
    return regions(boxes)

def texture(name):
    path=folder+'/'+name
    if not assets.does_asset_exist(path):
        task=ue.AssetImportTask()
        task.filename=str(root/'Builds/Detail'/(name+'.png'))
        task.destination_path=folder
        task.automated=True
        task.factory=ue.TextureFactory()
        task.save=False
        tools.import_asset_tasks([task])
        tex=task.get_objects()[0]
        tex.set_editor_property('srgb',False)
        tex.set_editor_property('compression_settings',ue.TextureCompressionSettings.TC_MASKS)
        assert assets.save_loaded_asset(tex,False)
    tex=assets.load_asset(path)
    assert tex.blueprint_get_size_x()==4096 and tex.blueprint_get_size_y()==4096, name
    ue.log('SFDETAIL verified '+name)
    return tex

land=texture('T_SF_Land4K')
works=texture('T_SF_Works4K')
texture('NavalPaint')
photos={}
for label,source in {'Paving':'clean_asphalt','Worn':'aerial_asphalt_01','Turf':'leafy_grass',
                     'SoilMap':'sparse_grass','Cliff':'aerial_grass_rock'}.items():
    for normal in ([False,True] if label in ('Paving','Turf') else [False]):
        key=label+'Bump' if normal else label
        name=source+('_nor_dx' if normal else '_Diffuse')
        path=folder+'/'+name
        if not assets.does_asset_exist(path):
            task=ue.AssetImportTask()
            task.filename=str(root/'Builds/Ground'/(name+'.jpg'))
            task.destination_path=folder
            task.automated=True
            task.factory=ue.TextureFactory()
            tools.import_asset_tasks([task])
            tex=task.get_objects()[0]
            tex.set_editor_property('srgb',not normal)
            tex.set_editor_property('compression_settings',ue.TextureCompressionSettings.TC_NORMALMAP if normal else ue.TextureCompressionSettings.TC_DEFAULT)
            assert assets.save_loaded_asset(tex,False)
        tex=assets.load_asset(path)
        assert tex.blueprint_get_size_x()==4096 and tex.blueprint_get_size_y()==4096,name
        photos[key]=tex
        ue.log('SFDETAIL verified '+name)


def node(kind,x,y,**attrs):
    n=lib.create_material_expression(m,kind,x,y)
    for k,v in attrs.items(): n.set_editor_property(k,v)
    return n

def shader(code,inputs,y):
    pins=[]
    for label in inputs:
        pin=ue.CustomInput()
        pin.set_editor_property('input_name',label)
        pins.append(pin)
    result=node(ue.MaterialExpressionCustom,100,y,description='SF Detail 4K',inputs=pins,
                code=code,output_type=ue.CustomMaterialOutputType.CMOT_FLOAT3)
    for label,value in inputs.items():
        assert lib.connect_material_expressions(value,'',result,label),label
    return result

P=ue.MaterialProperty
# Projection in metres, channel and contrast. Moving geometry uses object space.
profiles={
    'Stripe':(7,'r',.57),'Cladding':(8,'b',.53),'Shutter':(6,'b',.68),
    'Sea':(26,'b',.43),'Conifer':(6,'r',.96),
    'Lamp':(1,'b',.07),'Finish':(1.7,'b',.26),'Carbon':(.9,'b',.55),
    'Titanium':(1.5,'b',.64),'Slate':(3,'b',.19),'Visor':(2,'b',.045),
    'Wreck':(2,'g',.68),'Precip':(1,'b',.08),'Impact':(1,'g',.43),
    'Vapour':(1,'r',.2),'Exhaust':(1,'b',.13)
}
pavements=('Hills','Runway','WetRunway','Apron')
effects={'Precip','Impact','Vapour','Exhaust'}
local={'Finish','Titanium','Carbon','Slate','Visor','Wreck'}

def ground_code(stem):
    terrain=stem=='Hills'
    src=root/'Assets/Materials'
    code=(src/'Noise.ush').read_text()+'\n'+(src/'Ground.ush').read_text()
    code=code.replace('SF_TERRAIN',str(int(terrain))).replace('SF_CONCRETE',str(int(stem=='Apron')))
    code=code.replace('SF_FARMS',farm_shader() if terrain else '')
    return code

def ground(stem,base):
    terrain=stem=='Hills'
    coords=node(ue.MaterialExpressionWorldPosition,-1040,1030)
    inputs=dict(Pos=coords,BaseTint=base)
    labels=['Paving','Worn','SoilMap']
    if terrain:
        labels+=['Turf','Cliff']
        inputs['Slope']=node(ue.MaterialExpressionPixelNormalWS,-740,1820)
    for i,label in enumerate(labels):
        inputs[label]=node(ue.MaterialExpressionTextureObject,-500,1240+i*211,
                           texture=photos[label],sampler_type=ue.MaterialSamplerType.SAMPLERTYPE_COLOR)
    inputs['Masks']=node(ue.MaterialExpressionTextureObject,-440,2350,texture=works,
                         sampler_type=ue.MaterialSamplerType.SAMPLERTYPE_MASKS)
    code=ground_code(stem)
    color=shader(code,inputs,410)
    assert lib.connect_material_property(color,'',P.MP_BASE_COLOR)
    bump=node(ue.MaterialExpressionTextureObject,-510,2690,texture=photos['TurfBump' if terrain else 'PavingBump'],
              sampler_type=ue.MaterialSamplerType.SAMPLERTYPE_NORMAL)
    norm=shader("""
float2 uv=Pos.xy*.01/Size;
float2 slope=Texture2DSample(Relief,ReliefSampler,uv).rg*2.-1.;
return normalize(float3(slope*Power,1.));""".replace('Size','2.0' if terrain else '2.1')
                .replace('Power','.36' if terrain else '.16'),
                dict(Pos=coords,Relief=bump),875)
    assert lib.connect_material_property(norm,'',P.MP_NORMAL)
    lib.recompile_material(m)
    assert assets.save_loaded_asset(m,False)
    ue.log('SFDETAIL ground '+stem)

def enhance(stem):
    prop=P.MP_EMISSIVE_COLOR if stem in effects|{'Visor','Lamp'} else P.MP_BASE_COLOR
    base=lib.get_material_property_input_node(m,prop)
    assert base,stem
    if isinstance(base,ue.MaterialExpressionCustom) and base.get_editor_property('description')=='SF Detail 4K':
        return
    if stem in pavements:
        return ground(stem,base)
    scale,ch,amount=profiles[stem]
    natural=stem in {'Sea','Conifer','Impact','Vapour','Precip'}
    tex=node(ue.MaterialExpressionTextureObject,-500,1240,texture=land if natural else works,
             sampler_type=ue.MaterialSamplerType.SAMPLERTYPE_MASKS)
    if stem in effects:
        coords=node(ue.MaterialExpressionTextureCoordinate,-580,1030)
        code='float2 uv=Coord.xy;\n'
    else:
        coords=node(ue.MaterialExpressionWorldPosition,-1040,1030)
        if stem in local:
            transform=node(ue.MaterialExpressionTransformPosition,-720,1030,
                transform_source_type=ue.MaterialPositionTransformSource.TRANSFORMPOSSOURCE_WORLD)
            assert lib.connect_material_expressions(coords,'',transform,'')
            coords=transform
        code=f'float3 q=Coord.xyz*(.01/{float(scale)});\n'
        code+='float2 uv=q.xy+q.z*float2(.39,.91);\n'
    inputs=dict(Coord=coords,Grain=tex)
    if stem=='Sea':
        inputs['Tide']=node(ue.MaterialExpressionTime,-560,1740)
        code+='uv+=Tide*float2(.018,.009);\n'
    code+='float3 fine=Texture2DSample(Grain,GrainSampler,uv).rgb;\n'
    detail='fine.'+ch
    if stem=='Conifer':
        detail='lerp(fine.g,fine.r,.72)'
    elif stem=='Carbon':
        code+='float2 weave=sin(uv*1260.)*saturate(.002/max(.0001,length(fwidth(uv))));\n'
        detail='fine.b+.26*weave.x*weave.y'
    color=shader(code+f'return BaseTint.rgb*clamp(1.+({detail}-.5)*{amount},.42,1.66);',dict(inputs,BaseTint=base),420)
    assert lib.connect_material_property(color,'',prop)
    if stem in {'Stripe','Shutter','Cladding','Titanium','Carbon','Finish'}:
        strength=.065
        # Forward differences at one texel. Mip filtering attenuates distant relief.
        norm=shader(code+f"""
float dx=Texture2DSample(Grain,GrainSampler,uv+float2(1./4096.,0.)).{ch};
float dy=Texture2DSample(Grain,GrainSampler,uv+float2(0.,1./4096.)).{ch};
return normalize(float3((fine.{ch}-float2(dx,dy))*{strength},1.));""",inputs,875)
        assert lib.connect_material_property(norm,'',P.MP_NORMAL)
    lib.recompile_material(m)
    assert assets.save_loaded_asset(m,False)
    ue.log('SFDETAIL saved '+stem)

if not ue.SystemLibrary.parse_param(ue.SystemLibrary.get_command_line(),'ImportOnly'):
    hills_only=ue.SystemLibrary.parse_param(ue.SystemLibrary.get_command_line(),'HillsOnly')
    if hills_only:
        # Rebuild the base tint too, so no previous terrain pattern survives.
        import runpy
        runpy.run_path(str(Path(__file__).with_name('CreateSurfaces.py')))
    materials=('Hills',) if hills_only else (*pavements,*profiles)
    for stem in materials:
        name='M_SF_'+stem
        if stem=='Finish' and not assets.does_asset_exist(folder+'/'+name):
            m=tools.create_asset(name,folder,ue.Material,ue.MaterialFactoryNew())
            color=node(ue.MaterialExpressionVectorParameter,-900,0,parameter_name='Color',
                       default_value=ue.LinearColor(.5,.5,.5,1.))
            assert lib.connect_material_property(color,'',P.MP_BASE_COLOR)
        else:
            m=assets.load_asset(folder+'/'+name)
        if stem=='Finish' and not m.get_editor_property('used_with_instanced_static_meshes'):
            m.set_editor_property('used_with_instanced_static_meshes',True)
            assert assets.save_loaded_asset(m,False)
        enhance(stem)
        slot=P.MP_EMISSIVE_COLOR if stem in effects|{'Visor','Lamp'} else P.MP_BASE_COLOR
        active=lib.get_material_property_input_node(m,slot)
        assert active.get_editor_property('description')=='SF Detail 4K',stem
    ue.log('SFDETAIL checked '+str(len(materials))+' materials')
