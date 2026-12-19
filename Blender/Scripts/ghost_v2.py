"""Run on the preserved SF22.blend with Blender 5.2 in background mode."""
import bpy, bmesh, math
from mathutils import Vector
from pathlib import Path
root=Path(__file__).resolve().parents[2]
scene=bpy.context.scene
assert len(scene.objects)==16
for ob in list(scene.objects):
    if ob.name.startswith(("Exhaust","Nozzle")):
        bpy.data.objects.remove(ob,do_unlink=True)
        continue
    if ob.name.startswith(("Hull","Engine","Canopy")):
        for face in ob.data.polygons:
            face.use_smooth=len(face.vertices)==4
    if ob.name.startswith(("Wing","Tailplane","Fin")):
        bm=bmesh.new()
        bm.from_mesh(ob.data)
        bmesh.ops.bevel(bm,geom=list(bm.edges),offset=.058,segments=2,affect='EDGES')
        bm.to_mesh(ob.data)
        bm.free()

def shell(name,verts,faces,mat):
    m=bpy.data.meshes.new(name)
    m.from_pydata(verts,[],faces)
    bm=bmesh.new()
    bm.from_mesh(m)
    assert all(e.is_manifold for e in bm.edges)
    bmesh.ops.recalc_face_normals(bm,faces=list(bm.faces))
    bm.to_mesh(m)
    bm.free()
    ob=bpy.data.objects.new(name,m)
    scene.collection.objects.link(ob)
    m.materials.append(bpy.data.materials[mat])

def rod(name,a,b,r,mat):
    axis=Vector(b)-Vector(a)
    bpy.ops.mesh.primitive_cylinder_add(vertices=20,radius=r,depth=axis.length,
        location=(Vector(a)+Vector(b))*.5,rotation=axis.to_track_quat('Z','Y').to_euler())
    ob=bpy.context.object
    ob.name=name
    ob.data.materials.append(bpy.data.materials[mat])
    for p in ob.data.polygons:
        p.use_smooth=len(p.vertices)==4

for side in [-1,1]:
    y=side*1.03
    rod("Chamber",(-7.44,y,-.21),(-7.39,y,-.21),.617,"Carbon")
    rod("Cone",(-7.6,y,-.21),(-7.42,y,-.21),.17,"Titanium")
    for j in range(18):
        points=[]
        for x,r in [(-7.36,.67),(-8.04,.55),(-8.04,.49),(-7.36,.59)]:
            for k in (-.49,.49):
                a=(j+k)*math.tau/18
                points.append((x,y+r*math.cos(a),-.21+r*.93*math.sin(a)))
        shell("Petal",points,[(0,2,4,6),(1,3,5,7)]+[(i,i+1,(i+3)%8,(i+2)%8) for i in range(0,8,2)],"Titanium")
for x,w,h in [(3.4,.62,.7),(4.5,.57,.72)]:
    for j in range(1,7):
        def pt(i):
            t=i*math.pi/8
            return (x,w*math.cos(t),.54+h*math.sin(t))
        rod("Frame",pt(j),pt(j+1),.029,"Slate")
for x,y,r in [(4.6,0,.255),(-1.85,-1.47,.34),(-1.85,1.47,.34)]:
    z=r-1.6
    rod("GearLeg",(x,y,z),(x+.18,y*.81,-.43),.071,"Titanium")
    rod("GearBrace",(x,y,z+.08),(x-.56,y*.74,-.45),.048,"Slate")
    rod("GearTyre",(x,y-.109,z),(x,y+.109,z),r,"Carbon")
    rod("GearHub",(x,y-.116,z),(x,y+.116,z),r*.56,"Titanium")
bpy.context.view_layer.update()
bpy.ops.wm.save_as_mainfile(filepath=str(root/"Blender/Aircraft/SF22_v2.blend"))
bpy.ops.export_scene.gltf(filepath=str(root/"Assets/Models/SF22_v2.glb"),export_format="GLB")
exec(Path(__file__).with_name("ghost_sections.py").read_text())
