"""Offline scale study, independent of the Unreal renderer."""
import bpy,math
from mathutils import Vector
from pathlib import Path
root=Path(__file__).resolve().parents[2]
bpy.ops.wm.open_mainfile(filepath=str(root/'Blender/Environment/Theater.blend'))
scene=bpy.context.scene
for o in scene.objects:
    o.hide_render=True
    assert o.type=='MESH' and not o.data.validate()
    o.data.calc_loop_triangles()
    assert min(t.area for t in o.data.loop_triangles)>0.,o.name
for name,x,y,z,a in [('Resolute',32,-40,-22,-9),('Quay',0,340,0,180),('Hauler',0,319,0,0)]:
    o=bpy.data.objects[name]
    o.hide_render=False
    o.location=(x,y,z)
    o.rotation_euler.z=math.radians(a)
for m in bpy.data.materials:
    m.use_nodes=True
    m.node_tree.nodes.get('Principled BSDF').inputs['Base Color'].default_value=m.diffuse_color
bpy.ops.mesh.primitive_plane_add(size=2800,location=(0,0,-22.05))
sea=bpy.data.materials.new('Sound')
sea.use_nodes=True
bs=sea.node_tree.nodes.get('Principled BSDF')
bs.inputs['Base Color'].default_value=(.021,.099,.125,1.)
bs.inputs['Roughness'].default_value=.38
bpy.context.object.data.materials.append(sea)
bpy.ops.object.light_add(type='SUN',location=(0,0,500))
sun=bpy.context.object
sun.rotation_euler=(.48,-.77,-.32)
sun.data.energy=3
sun.data.angle=.11
scene.world=bpy.data.worlds.new('North')
scene.world.color=(.54,.66,.8)
bpy.ops.object.camera_add(location=(320,-560,375))
cam=bpy.context.object
cam.data.type='ORTHO'
cam.data.ortho_scale=710
cam.data.clip_end=3500
cam.rotation_euler=(Vector((48,123,0))-cam.location).to_track_quat('-Z','Y').to_euler()
scene.camera=cam
scene.render.engine='CYCLES'
scene.cycles.samples=6
scene.cycles.use_denoising=True
scene.render.resolution_percentage=100
scene.render.resolution_x=1360
scene.render.resolution_y=866
scene.render.image_settings.file_format='PNG'
scene.render.filepath=str(root/'Documentation/Quay.png')
bpy.ops.render.render(write_still=True)
