"""Import FlightGear F-16 AC3D meshes into a local, editable Naval E variant.
Run from Blender in background. Neither the upstream files nor combined exports
are part of the distributable project. Keep copyright.txt, authors.txt and LICENSE.
"""
import bpy, struct, re, urllib.request, hashlib
from pathlib import Path
from mathutils import Vector
root=Path(__file__).resolve().parents[2]
folder=root/'Blender/Aircraft/FalconLocal'
folder.mkdir(exist_ok=True,parents=True)
base='https://raw.githubusercontent.com/NikolaiVChr/f16/01fbeda944e8630af447296100650b1bec729a9d/'
files=['copyright.txt','authors.txt','LICENSE','Models/Cockpit/Main/cockpit.ac',
       'Models/Cockpit/f16_war_hud.ac','Models/Cockpit/Avionics/MFD/mfd.ac',
       'Models/Cockpit/Main/panels_mlu_left-console.ac','Models/Cockpit/Main/panels_mlu_right-console.ac']
for name in files:
    dest=folder/Path(name).name
    if not dest.exists():
        data=urllib.request.urlopen(base+name,timeout=45).read()
        if name.endswith('.ac'): assert data.startswith(b'AC3D')
        dest.write_bytes(data)
    print(name,hashlib.sha256(dest.read_bytes()).hexdigest())
bpy.ops.wm.open_mainfile(filepath=str(root/'Blender/Aircraft/Naval_E_Cockpit.blend'),load_ui=False)
scene=bpy.context.scene
colors={k:tuple(bpy.data.materials[k].diffuse_color[:3]) for k in
        ('graphite','rubber','alloy','slate','ceramic','guard','caution','screen','lens')}
for k in colors:
    m=bpy.data.materials[k]
    m.roughness=.49 if k=='alloy' else .74
    m.metallic=.55 if k=='alloy' else .1
# AC3D coordinates for this pinned revision. Files contain translations only.
def parts(name):
    data=(folder/(name+'.ac')).read_text()
    assert '\nrot ' not in data
    for ob in data.split('OBJECT poly')[1:]:
        label=re.search('name "(.*?)"',ob)[1]
        loc=re.search(r'\nloc (.*)',ob)
        offset=Vector(tuple(map(float,loc[1].split()))) if loc else Vector((0,0,0))
        v=ob.split('numvert ')[1].splitlines()
        pts=[Vector(tuple(map(float,row.split())))+offset for row in v[1:1+int(v[0])]]
        faces=[]
        for face in ob.split('\nrefs ')[1:]:
            rows=face.splitlines()
            ids=[int(row.split()[0]) for row in rows[1:1+int(rows[0])]]
            if len(set(ids))>=3: faces.append(ids)
        if faces: yield label,pts,faces
anchors={}
def anchor(name,p,parent=None):
    a=bpy.data.objects.new(name,None)
    scene.collection.objects.link(a)
    a.empty_display_size=.024
    a.location=p
    anchors[name]=a
    if parent:
        a.parent=anchors[parent]
        a.location-=a.parent.location
    return a
anchor('CanopyFrame',(.59,0,-.08))
anchor('MainPanel',(.74,0,-.20))
anchor('HUD_CombinerGlass',(.80,0,.066),'MainPanel')
def mesh(label,pts,faces,mat,parent):
    m=bpy.data.meshes.new(label)
    m.from_pydata(pts,[],faces)
    m.validate()
    m.update()
    o=bpy.data.objects.new('F16 '+label,m)
    scene.collection.objects.link(o)
    m.materials.append(bpy.data.materials[mat])
    o['anchor']=parent
    o['source']='FlightGear F-16 GPL-2.0-or-later'
    return o
for o in list(scene.objects):
    if o.type!='MESH' or not o.active_material or o.active_material.name not in colors:
        if o.type!='EMPTY': bpy.data.objects.remove(o,do_unlink=True)
        continue
    if o.name.startswith(('Recess','Steel fastener','Slot')) and o.data.vertices:
        p=o.data.vertices[0].co
        if p.z>.11 and p.z<.15 and .76<p.x<.88:
            bpy.data.objects.remove(o,do_unlink=True)
            continue
    if o.name.startswith(('Combiner','Glass edge','Glass rim','Hinge','Cross member','HUD hinge','HUD projector','Optics','Contrast')):
        bpy.data.objects.remove(o,do_unlink=True)
        continue
    if o.name.startswith('Display') and o.active_material.name!='screen':
        bpy.data.objects.remove(o,do_unlink=True)
        continue
    o['anchor']='CanopyFrame' if o.name.startswith(('Wind','Mirror','Canopy','Seal','Sill')) else 'MainPanel'
for name,y,z in [('LeftMFD_Screen',.2058,-.1957),('RightMFD_Screen',-.2058,-.1957),('CenterMFD_Screen',0,-.3947)]:
    anchor(name,(.71,y,z),'MainPanel')
    for label,v,f in parts('mfd'):
        if 'image' in label: continue
        mesh(label,[(.718-x*1.48,y+w*1.48,z+h*1.48) for x,h,w in v],f,
             'slate' if 'Button' in label else 'graphite',name)
for label,v,f in parts('f16_war_hud'):
    if label=='screws' or label.startswith('HUDImage') or label=='BackGlass': continue
    mesh(label,[(.8-(x+4.557)*.9,w*1.83,.066+(h-.782)*1.5) for x,h,w in v],f,
         'alloy' if label in ('screws','HUDedge') else 'graphite','HUD_CombinerGlass')
for side in ('left','right'):
    for label,v,f in parts('panels_mlu_'+side+'-console'):
        mesh(label,[(.73-x*.86,w*.81,-.349+h) for x,h,w in v],f,
             'slate' if len(v)>80 else 'graphite','MainPanel')
for label,v,f in parts('cockpit'):
    if label in ('cockpit_border','floor','PedalAdj'):
        mesh(label,[(-x-4.02,w*1.16,h-.765) for x,h,w in v],f,'rubber','CanopyFrame' if 'border' in label else 'MainPanel')
bpy.context.view_layer.update()
# Naval packer consumes eye-local centimetres with Y to starboard.
objects=[o for o in scene.objects if o.type=='MESH']
for o in objects:
    for v in o.data.vertices: v.co.y*=-1
    o.data.flip_normals()
    o.data.update()
out=root/'Unreal/Skyfront/Saved/Falcon/Station.bin'
out.parent.mkdir(parents=True,exist_ok=True)
packer=Path(__file__).with_name('naval_pack.py').read_text()
exec(packer[packer.index('groups={}'):].replace('scene.objects','objects'),globals().copy())
for o in objects:
    for v in o.data.vertices: v.co.y*=-1
    o.data.flip_normals()
    o.data.update()
    o.parent=anchors[o['anchor']]
    o.matrix_parent_inverse=o.parent.matrix_world.inverted()
bpy.context.view_layer.update()
# Retain the source aperture as transparent geometry in the authoring assets.
# In Unreal the clear area is the projection surface of GlassHUD.inl.
glass=bpy.data.materials.new('Optical coating')
glass.diffuse_color=(.17,.54,.42,.045)
glass.roughness=.08
glass.use_nodes=True
bsdf=glass.node_tree.nodes.get('Principled BSDF')
bsdf.inputs['Base Color'].default_value=glass.diffuse_color
bsdf.inputs['Alpha'].default_value=.045
glass.surface_render_method='DITHERED'
for label,v,f in parts('f16_war_hud'):
    if label!='HUDImage2.back': continue
    pane=mesh(label,[(.8-(x+4.557)*.9,w*1.83,.066+(h-.782)*1.5) for x,h,w in v],f,'lens','HUD_CombinerGlass')
    pane.data.materials[0]=glass
    pane.parent=anchors['HUD_CombinerGlass']
    pane.matrix_parent_inverse=pane.parent.matrix_world.inverted()
bpy.context.preferences.filepaths.save_version=0
bpy.ops.wm.save_as_mainfile(filepath=str(folder/'Falcon.blend'),compress=True)
bpy.ops.object.select_all(action='DESELECT')
for o in scene.objects:
    if o.get('source') or o.type=='EMPTY': o.select_set(True)
bpy.ops.export_scene.gltf(filepath=str(folder/'FlightDeck.glb'),use_selection=True,export_format='GLB',export_extras=True)
print('Falcon complete',len(objects),out.stat().st_size)
