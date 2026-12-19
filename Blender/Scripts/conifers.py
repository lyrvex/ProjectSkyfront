"""Original 16 metre conifers. UV0 encodes branch brightness and trunk mask."""
import bpy, math, random
from pathlib import Path
root=Path(__file__).resolve().parents[2]
bpy.ops.wm.read_factory_settings(use_empty=True)
for variant in range(2):
    rng=random.Random(510+variant)
    name=("Spruce","Fir")[variant]
    verts,faces,uv=[],[],[]
    def vertex(x,y,z,value,bark=0):
        verts.append((x,y,z))
        uv.append((value,bark))
        return len(verts)-1
    for z,r in [(-.68,.275),(12,.082)]:
        for i in range(6):
            a=math.tau*i/6
            vertex(r*math.cos(a),r*math.sin(a),z,.55,1)
    for i in range(6):
        j=(i+1)%6
        faces.append((i,j,j+6,i+6))
    # Each whorl has drooping branch tips separated by shorter, darker gaps.
    for layer in range(8):
        t=layer/7
        z=2.2+11.95*t+variant*(1-t)*1.5
        width=(3.45-.5*variant)*(1-.77*t)
        spokes=8-layer//3
        phase=layer*2.39
        bot=vertex(0,0,z-.35,.25)
        top=vertex(.12*(1-t),0,min(16,z+4.8-2.7*t),1.0)
        ring=[]
        for i in range(2*spokes):
            a=phase+math.pi*(i+rng.uniform(-.24,.24))/spokes
            r=width*rng.uniform(.73,1.15)*(.53 if i%2 else 1)
            h=z+width*(rng.uniform(.02,.22) if i%2 else rng.uniform(-.30,.04))
            ring.append(vertex(r*math.cos(a),r*math.sin(a),h,rng.uniform(.34,.66) if i%2 else rng.uniform(.72,1.05)))
        for i,v in enumerate(ring):
            faces.extend([(ring[i-1],v,top),(v,ring[i-1],bot)])
    mesh=bpy.data.meshes.new(name)
    mesh.from_pydata(verts,[],faces)
    layer=mesh.uv_layers.new(name="Shade")
    for loop in mesh.loops:
        layer.data[loop.index].uv=uv[loop.vertex_index]
    obj=bpy.data.objects.new(name,mesh)
    bpy.context.collection.objects.link(obj)
    bpy.ops.object.select_all(action="DESELECT")
    obj.select_set(True)
    bpy.context.view_layer.objects.active=obj
    bpy.ops.export_scene.fbx(filepath=str(root/"Assets/Models"/(name+".fbx")),use_selection=True,apply_unit_scale=True,mesh_smooth_type='FACE',add_leaf_bones=False)
    print(name,len(faces))
    obj.location.x=variant*9.
bpy.ops.wm.save_as_mainfile(filepath=str(root/"Blender/Environment/Conifers.blend"))
