import bpy, bmesh, math
from pathlib import Path
from mathutils import Vector
root = Path(__file__).resolve().parents[2]
bpy.ops.wm.read_factory_settings(use_empty=True)
scene=bpy.context.scene
def paint(name,color):
    m=bpy.data.materials.new(name)
    m.diffuse_color=(*color,1)
    m.metallic=.45
    return m
skin=paint("Slate",(.15,.21,.28))
rim=paint("Titanium",(.31,.38,.43))
black=paint("Carbon",(.012,.019,.032))
glass=paint("Visor",(.03,.24,.34))
def mesh(name,v,f,mat):
    data=bpy.data.meshes.new(name)
    data.from_pydata(v,[],f)
    bm=bmesh.new()
    bm.from_mesh(data)
    bmesh.ops.recalc_face_normals(bm,faces=list(bm.faces))
    assert all(e.is_manifold for e in bm.edges)
    bm.to_mesh(data)
    bm.free()
    ob=bpy.data.objects.new(name,data)
    scene.collection.objects.link(ob)
    data.materials.append(mat)
def loft(name,sections,mat=skin,y=0,z=0,n=16):
    verts=[]
    for x,w,h in sections:
        for i in range(n):
            t=math.tau*i/n
            verts.append((x,y+w*math.cos(t),z+h*math.sin(t)))
    faces=[list(range(n)),list(range(len(verts)-n,len(verts)))]
    for j in range(len(sections)-1):
        for i in range(n):
            a=j*n+i
            b=j*n+(i+1)%n
            faces.append((a,b,b+n,a+n))
    mesh(name,verts,faces,mat)
loft("Hull",[(-7,1.42,.45),(-4,1.88,.78),(1,1.93,.84),(3,1.48,.8),(4,.93,.76),(6,.72,.56),(8,.37,.31),(9.6,.02,.02)])
loft("Canopy",[(1.4,.15,.13),(3.4,.62,.7),(4.5,.57,.72),(5.8,.22,.21),(6,.04,.05)],glass,z=.54)
for s,label in [(-1,"L"),(1,"R")]:
    def plate(name,points,delta):
        verts=[(x,s*(y+k*delta[0]),z+k*delta[1]) for k in (-1,1) for x,y,z in points]
        mesh(name+"_"+label,verts,[(0,1,2,3),(4,5,6,7)]+[(i,(i+1)%4,(i+1)%4+4,i+4) for i in range(4)],skin)
    plate("Wing",[(3.7,.8,0),(-2.2,6.7,.14),(-3.65,6.45,.14),(-4.6,1,0)],(0,.09))
    plate("Tailplane",[(-4,1,0),(-6.5,3.8,0),(-7.7,3.35,0),(-7.3,.8,0)],(0,.075))
    plate("Fin",[(-3.4,1.25,.25),(-5.9,2.4,2.95),(-7.1,2.4,2.95),(-6.75,1.25,.25)],(.09,0))
    loft("Engine_"+label,[(-7.4,.66,.61),(-4,.88,.79),(1,.81,.75),(2.6,.65,.49)],skin,s*1.03,-.21,10)
    loft("Inlet_"+label,[(2.595,.6,.44),(2.62,.59,.43)],black,s*1.03,-.21,10)
    loft("Nozzle_"+label,[(-8,.55,.53),(-7.36,.68,.62)],rim,s*1.03,-.21)
    loft("Exhaust_"+label,[(-8.02,.47,.45),(-7.99,.48,.46)],black,s*1.03,-.21)
assert len(scene.objects)==16
bpy.ops.wm.save_as_mainfile(filepath=str(root/"Blender/Aircraft/SF22.blend"))
bpy.ops.export_scene.gltf(filepath=str(root/"Assets/Models/SF22.glb"),export_format="GLB")
scene.render.engine="BLENDER_WORKBENCH"
scene.display.shading.color_type="MATERIAL"
scene.display.shading.show_cavity=True
scene.render.resolution_x=640
scene.render.resolution_y=480
scene.render.resolution_percentage=100
bpy.ops.object.camera_add()
cam=scene.camera=bpy.context.object
cam.data.type="ORTHO"
cam.data.ortho_scale=22
for name,pos in [("front",(17,-16,11)),("rear",(-16,11,8))]:
    cam.location=pos
    cam.rotation_euler=(-Vector(pos)).to_track_quat("-Z","Y").to_euler()
    scene.render.filepath=str(root/("Exports/"+name+".png"))
    bpy.ops.render.render(write_still=True)
