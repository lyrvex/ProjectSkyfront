"""Validate and photograph the native airfield kit without opening Unreal."""
from pathlib import Path
import math,sys
import bpy
from mathutils import Vector,Matrix
root=Path(__file__).resolve().parents[2]
bpy.ops.wm.open_mainfile(filepath=str(root/'Blender/Environment/Theater.blend'))
scene=bpy.context.scene
source={obj.name:obj for obj in scene.objects}
for o in source.values():
    o.hide_render=True
    assert o.type=='MESH' and not o.data.validate()
    o.data.calc_loop_triangles()
    assert min(t.area for t in o.data.loop_triangles)>0.,o.name

def parts(file,pick=None):
    with bpy.data.libraries.load(str(root/file),link=False) as (src,dst):
        dst.objects=[name for name in src.objects if not pick or name in pick]
    return [ob for ob in dst.objects if ob and ob.type=='MESH']

def place(name,x,y,z=0,yaw=0):
    obj=source[name].copy()
    scene.collection.objects.link(obj)
    obj.location=(x,y,z)
    obj.rotation_euler.z=math.radians(yaw)
    obj.hide_render=False

forward='--forward' in sys.argv
summit='--summit' in sys.argv
if summit:
    place('SentinelBase',0,0)
    place('SentinelArray',0,0,0,-29)
    place('Revetment',43,21,0,4)
    place('GunPit',-42,20,0,-32)
    place('Hauler',24,-16,0,163)
    eye=(88,-156,82);aim=(0,0,19);scale=124
elif forward:
    place('CommandTent',0,0)
    place('FuelBladder',-68,-16)
    place('RadioTruck',17,-21,0,-5)
    place('TruckAntenna',17,-21,0,-52)
    place('FieldWorkshop',-18,54)
    place('GunPit',47,10,0,-71)
    place('FuelBowser',-47,-44,0,21)
    eye=(58,-173,109);aim=(-15,4,0);scale=179
else:
    place('Main',0,0)
    for k in range(4):
        for s in (-1,1):
            place('Maintenance' if k==0 or k==3 else 'Vault',s*(k+.5)*84,208)
    place('Scanner',105,360)
    place('Magazine',204,360)
    place('FieldHQ',-142,349)
    place('Substation',-142,380)
    place('FuelBowser',75,148,0,16)
    place('Hauler',-51,183,0,22)
    for o in parts('Blender/Environment/District.blend',['Control']):
        scene.collection.objects.link(o)
        o.location=(-135,261,0)
        o.scale*=.89
    eye=(108,-96,124);aim=(-45,191,4);scale=253
for mat in bpy.data.materials:
    mat.use_nodes=True
    shader=mat.node_tree.nodes.get('Principled BSDF')
    if shader:
        shader.inputs['Base Color'].default_value=mat.diffuse_color
        shader.inputs['Roughness'].default_value=.69
if not summit and not forward:
    plane=parts('Blender/Aircraft/Naval_E.blend')
    print('NAVAL',len(plane))
    assert len(plane)>50
    for o in plane:
        scene.collection.objects.link(o)
        o.matrix_world=Matrix.Translation((-42,161,1.76)) @ Matrix.Rotation(math.radians(-90),4,'Z') @ o.matrix_world
bpy.ops.mesh.primitive_plane_add(size=2000,location=(0,0,-.015))
grass=bpy.data.materials.new('Turf')
grass.diffuse_color=(.144,.156,.085,1.)
grass.roughness=.87
bpy.context.object.data.materials.append(grass)
bpy.ops.object.light_add(type='SUN',location=(0,0,600))
sun=bpy.context.object
sun.rotation_euler=(.84,-.54,-.48)
sun.data.energy=3.45
sun.data.angle=.13
sun.data.color=(1.,.92,.8)
scene.world=bpy.data.worlds.new('Morning')
scene.world.color=(.42,.51,.66)
bpy.ops.object.camera_add(location=eye)
cam=bpy.context.object
cam.data.type='ORTHO'
cam.data.ortho_scale=scale
cam.data.clip_end=3500
cam.rotation_euler=(Vector(aim)-cam.location).to_track_quat('-Z','Y').to_euler()
scene.camera=cam
scene.render.engine='CYCLES'
scene.cycles.samples=10
scene.cycles.use_denoising=True
scene.cycles.max_bounces=4
scene.render.threads_mode='FIXED'
scene.render.threads=5
scene.render.resolution_percentage=100
scene.render.resolution_x=1440
scene.render.resolution_y=832
scene.render.image_settings.file_format='PNG'
scene.view_settings.look='AgX - Medium High Contrast'
title='Summit' if summit else 'Outpost' if forward else 'Apron'
scene.render.filepath=str(root/'Documentation'/(title+'.png'))
bpy.ops.render.render(write_still=True)
