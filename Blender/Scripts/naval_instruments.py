# Powered instrument mock-up in Blender only. Unreal draws the live data instead.
for name,rgb in colors.items():
    m=bpy.data.materials[name]
    m.use_nodes=True
    p=m.node_tree.nodes.get('Principled BSDF')
    p.inputs['Base Color'].default_value=(*rgb,1)
    p.inputs['Roughness'].default_value=.18 if name=='screen' else m.roughness
    p.inputs['Metallic'].default_value=m.metallic
    if name in ('graphite','slate','alloy','rubber'):
        g=m.node_tree
        n=g.nodes.new('ShaderNodeTexNoise');n.inputs['Scale'].default_value=153.
        b=g.nodes.new('ShaderNodeBump');b.inputs['Strength'].default_value=.19;b.inputs['Distance'].default_value=.00041
        n.location=(-661,-290);b.location=(-310,-290)
        g.links.new(n.outputs['Fac'],b.inputs['Height']);g.links.new(b.outputs['Normal'],p.inputs['Normal'])
m=bpy.data.materials.new('Display lettering');m.diffuse_color=(.31,1,.086,1)
m.use_nodes=True
p=m.node_tree.nodes.get('Principled BSDF')
p.inputs['Base Color'].default_value=(.01,.07,.01,1)
p.inputs['Emission Color'].default_value=(.179,.95,.041,1)
p.inputs['Emission Strength'].default_value=1.86
lit=m.name
labels=[]
for y,z,r in [(-20.58,-19.57,5),(20.58,-19.57,5),(0,-39.47,5.25)]:
    for j in range(60):
        a=j*pi/30
        stripe('DDI scale',71.03,(y+r*sin(a),z+r*cos(a)),(y+r*sin(a+.105),z+r*cos(a+.105)),.047,lit,.02)
        if j%5==0:stripe('DDI tick',71.02,(y+r*sin(a),z+r*cos(a)),(y+(r-.48)*sin(a),z+(r-.48)*cos(a)),.067,lit,.02)
    if y<0:
        labels.append(legend('SPD  420      +1.0 G',71,y,z+6.32,.82,lit))
        labels.append(legend('THR  82       850 M',71,y,z-6.32,.8,lit))
        for j in range(-2,3):
            for side in (-1,1):
                stripe('Horizon',71,(y+side*.36,z+j*1.35),(y+side*(4.28 if j==0 else 2.67),z+j*1.35),.068,lit,.024)
    else:
        labels.append(legend('HDG   067' if y else 'NAV     /     POS',71,y,z+6.26,.82,lit))
        labels.append(legend('RWY  3.9 KM' if y else 'WPT  01      AUTO',71,y,z-6.29,.8,lit))
        for j in range(1,4):
            for k in range(32):
                a=k*pi/16
                stripe('Range',71,(y+1.24*j*sin(a),z+1.24*j*cos(a)),(y+1.24*j*sin(a+.104),z+1.24*j*cos(a+.104)),.038,lit,.02)
        stripe('Course',71,(y-2,z-3),(y+1.64,z+3.9),.088,lit,.022)
        for side in (-1,1):stripe('Aircraft',71,(y,z+.4),(y+side*.83,z-.41),.112,lit,.022)
for k,text in enumerate('1 2 3 NAV 4 5 6 T/R 7 8 9 COM CLR 0 ENT ADF'.split()):
    y=(k%4-1.5)*3.29;z=-10.64-k//4*2.568
    labels.append(legend(text,69.1,y,z,.87,lit))
    for sign in (-1,1):
        box('Key border',69.16,y+sign*1.46,z,.058,2.2,.026,lit,0)
        box('Key border',69.16,y,z+sign*1.1,2.94,.058,.026,lit,0)
bpy.context.view_layer.update()
for ob,x,y,z in labels:
    m=bpy.data.meshes.new_from_object(ob.evaluated_get(bpy.context.evaluated_depsgraph_get()))
    for v in m.vertices:v.co=(x*.01,y*.01+v.co.x,z*.01+v.co.y)
    m.flip_normals()
    scene.collection.objects.link(bpy.data.objects.new(ob.name,m))
    bpy.data.objects.remove(ob,do_unlink=True)
