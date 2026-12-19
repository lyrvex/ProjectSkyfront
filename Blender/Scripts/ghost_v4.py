"""Run on the preserved SF22_v3.blend. Distances in metres."""
import bpy,bmesh,math
from mathutils import Vector
from pathlib import Path
root=Path(__file__).resolve().parents[2]
scene=bpy.context.scene
assert Path(bpy.data.filepath).name=='SF22_v3.blend'
def piece(name,xyz,size,mat='Carbon',angle=(0,0,0),radius=.012):
    m=bpy.data.meshes.new(name)
    bm=bmesh.new()
    bmesh.ops.create_cube(bm,size=1)
    for v in bm.verts:
        for i,k in enumerate(size): v.co[i]*=k
    bmesh.ops.bevel(bm,geom=list(bm.edges),offset=min(min(size)*.29,radius),segments=2,affect='EDGES')
    bm.to_mesh(m)
    bm.free()
    ob=bpy.data.objects.new(name,m)
    scene.collection.objects.link(ob)
    ob.location=xyz
    ob.rotation_euler=angle
    m.materials.append(bpy.data.materials[mat])
def strip(name,a,b,w,h,mat):
    v=Vector(b)-Vector(a)
    piece(name,(Vector(a)+Vector(b))*.5,(v.length,w,h),mat,(0,-math.asin(v.z/v.length),math.atan2(v.y,v.x)))
for s in (-1,1):
    for a,b in [(2.05,4.14),(4.2,6.21)]:
        def flap(y,dx=0): return (-4.65+.192*y+dx,s*y,.069+.025*y)
        strip('Flap hinge',flap(a,.61),flap(b,.61),.027,.023,'Carbon')
        for y in [a,b]:
            strip('Break line',flap(y,.61),flap(y,-.045),.024,.023,'Carbon')
            piece('Fairing',flap(y,.44),(.57,.082,.07),'Slate')
    strip('Slat seam',(2.04,s*2,.124),(-2.04,s*6.1,.23),.032,.024,'Carbon')
    strip('Tip rail',(-3.68,s*6.386,.14),(-2.09,s*6.622,.14),.182,.155,'Titanium')
    piece('Marker lens',(-2.27,s*6.669,.17),(.31,.084,.093),'Visor',(0,0,s*.12))
    strip('Rudder gap',(-6.19,s*1.52,.62),(-6.57,s*2.445,2.822),.048,.04,'Carbon')
    piece('Fin cap',(-6.49,s*2.402,2.955),(1.17,.174,.095),'Carbon')
    piece('Antenna',(-6.86,s*2.401,3.019),(.31,.092,.057),'Titanium')
    strip('Elevator seam',(-6.85,s*1.93,.077),(-7.09,s*3.47,.077),.033,.017,'Carbon')
    for j in range(8):
        piece('Engine cooling grille',(-3.25+j*.135,s*.78,.73+j*.009),(.061,.34,.06),'Carbon',(s*-.18,-.07,0))
    for j in range(12):
        t=math.tau*j/12
        piece('Inlet vanes',(2.687,s*1.03+.31*math.cos(t),-.21+.246*math.sin(t)),(.044,.358,.031),'Titanium',(t+.31,0,0))
    piece('Intake boss',(2.73,s*1.03,-.21),(.18,.37,.31),'Carbon',radius=.09)
    for x,y,z in [(1.37,1.44,.54),(-5.3,1.04,.5)]:
        piece('Inspection panel',(x,s*y,z),(.64,.22,.059),'Slate',(s*-.3,0,0))
piece('Dorsal aerial',(-2.52,0,.958),(.45,.063,.331),'Slate',(0,-.47,0))
piece('IFF blister',(.44,0,.881),(1.07,.229,.105),'Slate',radius=.05)
for i in range(4): piece('IFF blade',(.17+i*.166,0,.96),(.074,.042,.129),'Titanium',(0,-.2,0))
strip('Pitot tube',(9.39,0,0),(10.05,0,0),.038,.038,'Titanium')
bpy.context.view_layer.update()
for screen in bpy.data.screens:
    for area in screen.areas:
        if area.type=='VIEW_3D':
            view=area.spaces.active
            view.shading.color_type='MATERIAL'
            view.shading.show_cavity=True
            view.region_3d.view_distance=23
            view.region_3d.view_rotation=Vector((-1,1,-.64)).to_track_quat('-Z','Y')
bpy.context.preferences.filepaths.save_version=0
bpy.ops.wm.save_as_mainfile(filepath=str(root/'Blender/Aircraft/SF22_v4.blend'),compress=True)
bpy.ops.export_scene.gltf(filepath=str(root/'Assets/Models/SF22_v4.glb'),export_format='GLB')
exec(Path(__file__).with_name('ghost_sections.py').read_text())
