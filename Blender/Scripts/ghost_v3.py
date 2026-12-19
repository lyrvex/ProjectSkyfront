"""Run on the preserved SF22_v2.blend. Distances in metres."""
import bpy, bmesh, math
from pathlib import Path
root=Path(__file__).resolve().parents[2]
scene=bpy.context.scene
assert Path(bpy.data.filepath).name=="SF22_v2.blend"
for ob in list(scene.objects):
    if ob.name.startswith(("Hull","Engine","Canopy","Frame","Inlet")):
        bpy.data.objects.remove(ob,do_unlink=True)

def loft(name,sections,mat="Slate",y=0,z=0,n=32):
    v=[]
    for x,w,h in sections:
        for i in range(n):
            angle=math.tau*i/n
            v.append((x,y+w*math.cos(angle),z+h*math.sin(angle)))
    faces=[tuple(range(n)),tuple(range(len(v)-n,len(v)))]
    for k in range(len(sections)-1):
        for i in range(n):
            a=k*n+i
            b=k*n+(i+1)%n
            faces.append((a,b,b+n,a+n))
    m=bpy.data.meshes.new(name)
    m.from_pydata(v,[],faces)
    bm=bmesh.new()
    bm.from_mesh(m)
    bmesh.ops.recalc_face_normals(bm,faces=list(bm.faces))
    assert all(e.is_manifold for e in bm.edges)
    bm.to_mesh(m)
    bm.free()
    for f in m.polygons:
        f.use_smooth=len(f.vertices)==4
    obj=bpy.data.objects.new(name,m)
    scene.collection.objects.link(obj)
    m.materials.append(bpy.data.materials[mat])

loft("Hull",[(-7.12,1.31,.33),(-6.48,1.47,.47),(-5.4,1.67,.61),(-4.2,1.86,.75),
    (-2,1.97,.835),(0,1.96,.852),(1.4,1.85,.827),(2.6,1.51,.799),(3.3,1.15,.774),
    (4,.92,.744),(4.9,.796,.671),(6,.659,.54),(7.22,.47,.391),(8.3,.253,.22),(9.6,.015,.015)])
for side in [-1,1]:
    y=side*1.03
    loft("Engine",[(-7.41,.664,.61),(-6.72,.725,.68),(-5.5,.812,.755),(-4,.88,.79),
        (-1,.86,.776),(1.1,.81,.715),(2,.77,.625),(2.6,.686,.527)],y=y,z=-.21)
    loft("IntakeRim",[(2.54,.70,.545),(2.67,.677,.51)],"Titanium",y,-.21)
    loft("Inlet",[(2.665,.60,.446),(2.675,.604,.45)],"Carbon",y,-.21)

loft("Canopy",[(1.35,.17,.13),(2.07,.399,.402),(2.66,.541,.645),(3.26,.603,.774),
    (3.83,.62,.81),(4.41,.576,.773),(4.94,.475,.638),(5.48,.317,.399),
    (5.83,.164,.196),(6.1,.042,.06)],"Visor",z=.538)
# Thin curved canopy arches, with the central opening left clear.
for x,w,h in [(2.66,.541,.645),(4.41,.576,.773)]:
    path=bpy.data.curves.new("Arch","CURVE")
    path.dimensions="3D"
    path.bevel_depth=.026
    path.bevel_resolution=1
    spline=path.splines.new("POLY")
    spline.points.add(24)
    for i,pt in enumerate(spline.points):
        a=math.pi*i/24
        pt.co=(x,w*math.cos(a),.538+h*math.sin(a),1)
    ob=bpy.data.objects.new("Arch",path)
    scene.collection.objects.link(ob)
    path.materials.append(bpy.data.materials["Slate"])
    bpy.ops.object.select_all(action="DESELECT")
    ob.select_set(True)
    bpy.context.view_layer.objects.active=ob
    bpy.ops.object.convert(target="MESH")

def block(name,center,size,angle=0,mat="Carbon"):
    bpy.ops.mesh.primitive_cube_add(size=1,location=center)
    ob=bpy.context.object
    ob.name=name
    ob.dimensions=size
    bpy.ops.object.transform_apply(location=False,rotation=False,scale=True)
    ob.rotation_euler.y=angle
    ob.data.materials.append(bpy.data.materials[mat])
    mod=ob.modifiers.new("Edge","BEVEL")
    mod.width=.022
    mod.segments=2
    bpy.ops.object.modifier_apply(modifier=mod.name)

# A tapered coaming follows the fuselage instead of a rectangular platform.
loft("Coaming",[(1.93,.287,.166),(2.56,.524,.255),(3.25,.618,.248),
     (3.92,.636,.226),(4.5,.586,.225),(4.95,.503,.21),(5.49,.327,.15),(5.91,.158,.087)],
     "Carbon",z=.584)
loft("Dash",[(4.28,.32,.117),(4.56,.38,.158),(4.79,.356,.128),(5.26,.208,.056)],
     "Carbon",z=.823)
block("SeatPad",(3.569,0,.829),(.474,.439,.075))
block("Stick",(3.934,0,.9),(.048,.051,.23),-.16)
block("Grip",(3.914,0,1.005),(.063,.082,.061),-.16)
block("Display",(4.338,0,.982),(.024,.263,.194),.32,"Visor")
block("Seat",(3.28,0,.96),(.208,.514,.43),-.22)
block("Headrest",(3.22,0,1.187),(.18,.328,.21),-.22)
block("Panel",(4.45,0,.843),(.336,.58,.161),.21)
for side in [-1,1]:
    block("Harness",(3.402,side*.14,.986),(.036,.064,.276),-.22,"Titanium")
    block("Console",(3.998,side*.333,.842),(.94,.126,.101))
    block("HeadWing",(3.257,side*.174,1.171),(.22,.055,.175),-.17)
    for k in range(6):
        block("Switch",(3.89+.057*k,side*.332,.907),(.022,.035,.027),0,"Titanium")
    block("GearFork",(-1.85,side*1.343,-1.122),(.102,.074,.46),.08,"Titanium")
    block("GearCover",(-1.77,side*1.61,-.837),(.52,.037,.474),.11,"Slate")
bpy.context.view_layer.update()
bpy.context.preferences.filepaths.save_version=0
bpy.ops.wm.save_as_mainfile(filepath=str(root/"Blender/Aircraft/SF22_v3.blend"))
bpy.ops.export_scene.gltf(filepath=str(root/"Assets/Models/SF22_v3.glb"),export_format="GLB")
exec(Path(__file__).with_name("ghost_sections.py").read_text())
