import bpy,math
from mathutils import Vector
from pathlib import Path
s=bpy.context.scene
s.render.engine='CYCLES'
s.cycles.samples=22
s.cycles.use_denoising=True
s.cycles.max_bounces=6
s.cycles.transmission_bounces=4
s.render.resolution_x=1440
s.render.resolution_y=900
s.render.resolution_percentage=100
s.render.threads_mode='FIXED'
s.render.threads=5
s.world=bpy.data.worlds.new("Soft Hangar")
s.world.color=(.227,.266,.315)
s.view_settings.view_transform='AgX'
s.view_settings.look='AgX - Medium High Contrast'
def light(loc,energy,size,rgb):
    bpy.ops.object.light_add(type='AREA',location=loc)
    ob=bpy.context.object;ob.data.energy=energy
    ob.data.shape='DISK';ob.data.size=size;ob.data.color=rgb
    ob.rotation_euler=(-Vector(loc)).to_track_quat('-Z','Y').to_euler()
light((6,-8,14),2140,9,(1,.957,.92))
light((-6,6,8),2620,6,(.75,.87,1))
light((10,7,5),1100,6,(1,.79,.53))
bpy.ops.mesh.primitive_plane_add(size=900,location=(0,0,-1.602))
m=bpy.data.materials.new("Floor")
m.diffuse_color=(.079,.092,.111,1)
m.roughness=.38
bpy.context.object.data.materials.append(m)
bpy.ops.object.camera_add()
cam=s.camera=bpy.context.object
for name,eye,aim,lens in [('E_Walkaround',(17,-23,8.35),(1.6,0,.55),51),('E_Close',(10,-8,3.98),(4.34,0,.754),57)]:
    cam.location=eye;cam.data.lens=lens
    cam.rotation_euler=(Vector(aim)-Vector(eye)).to_track_quat('-Z','Y').to_euler()
    s.render.filepath=str(Path.cwd()/'Builds'/(name+'.png'))
    bpy.ops.render.render(write_still=True)
