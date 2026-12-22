"""Skyfront district library, one mesh per reusable module. Metres."""
import bpy,math,random
from math import sin,cos,pi,radians
from mathutils import Vector,Matrix
from pathlib import Path
root=Path(__file__).resolve().parents[2]
out=root/'Assets/Models'/collection_name
out.mkdir(parents=True,exist_ok=True)
bpy.ops.wm.read_factory_settings(use_empty=True)
bpy.context.preferences.filepaths.save_version=0
rng=random.Random(9217)
def rgb(code):
    return tuple((int(code[i:i+2],16)/255)**2.2 for i in (0,2,4))
stone,cream,white,iron,lead,glass,teal,rust,red,gold,road,wood,light,grass,bronze=map(rgb,
    '948c80 e4d8c0 f2eee2 292f36 515862 244456 286268 97432e c54d32 e2a339 46464a 875635 fff8d8 395f36 b49360'.split())
verts=[]; faces=[]; shades=[]; mats={}
def loft(a,b,c):
    n=len(a)
    k=len(verts)
    verts.extend(a+b)
    polys=[list(reversed(range(n))),list(range(n,n*2))]+[[i,(i+1)%n,(i+1)%n+n,i+n] for i in range(n)]
    faces.extend([[k+j for j in f] for f in polys])
    shades.extend([c]*len(polys))
def box(x,y,z,w,d,h,c,angle=0,axis='Z'):
    rot=Matrix.Rotation(radians(angle),3,axis)
    loft(*[[Vector((x,y,z))+rot@Vector((i*w/2,j*d/2,k*h/2))
        for i,j in [(-1,-1),(1,-1),(1,1),(-1,1)]] for k in (-1,1)],c)
def beam(a,b,w,c):
    u,v=Vector(a),Vector(b)
    rot=(v-u).to_track_quat('Z','Y').to_matrix()
    loft(*[[p+rot@Vector((i*w/2,j*w/2,0))
        for i,j in [(-1,-1),(1,-1),(1,1),(-1,1)]] for p in (u,v)],c)
def drum(x,y,z,r,s,h,c,n=16):
    loft(*[[(x+rad*cos((i+.5)*2*pi/n),y+rad*sin((i+.5)*2*pi/n),k)
        for i in range(n)] for rad,k in [(r,z),(s,z+h)]],c)
def gable(x,y,z,w,d,h,c):
    loft(*[[(xx,y-d/2,z),(xx,y+d/2,z),(xx,y,z+h)] for xx in (x-w/2,x+w/2)],c)
def save(name):
    mesh=bpy.data.meshes.new(name)
    mesh.from_pydata(verts,[],faces)
    mesh.update()
    assert not mesh.validate(),name
    obj=bpy.data.objects.new(name,mesh)
    bpy.context.collection.objects.link(obj)
    bpy.ops.object.select_all(action='DESELECT')
    bpy.context.view_layer.objects.active=obj
    obj.select_set(True)
    # Face-local metre coordinates keep the tangent basis non-degenerate.
    plane=mesh.uv_layers.new(name='SurfaceUV')
    coords=[]
    for p in mesh.polygons:
        origin=mesh.vertices[p.vertices[0]].co
        u=(mesh.vertices[p.vertices[1]].co-origin).normalized()
        v=p.normal.cross(u)
        for index in p.vertices:
            offset=mesh.vertices[index].co-origin
            coords.extend((offset.dot(u)*.1,offset.dot(v)*.1))
    if name.startswith(('Grass','Wheat')):
        coords=[]
        for i,p in enumerate(mesh.polygons):
            tile=(i*5+i//3)%8+(8 if name=='Wheat' else 0)
            for x,y in [(0,0),(1,0),(1,1),(0,1)]:
                coords.extend(((tile%4+.004+x*.992)/4,1-(tile//4+.996-y*.992)/4))
    if name=='VapourCard':
        coords=[0,0,1,0,1,1,0,1]
    if name=='Dart':
        for face in mesh.polygons:
            if abs(face.normal.x)>.01 or shades[face.index]!=rgb('c9ced0') or len(face.vertices)!=4:
                continue
            if any(abs(math.hypot(*mesh.vertices[i].co.yz)-.071)>.0001 for i in face.vertices):
                continue
            for loop,index in zip(face.loop_indices,face.vertices):
                x,y,z=mesh.vertices[index].co
                angle=math.atan2(y,z)/(2*pi)
                if face.center.y<0 and angle>.49: angle-=1
                if face.center.y>0 and angle<-.49: angle+=1
                coords[2*loop:2*loop+2]=[2+(x+1.6)/3.2,.5-angle]
    plane.data.foreach_set('uv',coords)
    # Store linear face colours and surface type in independent UV U components.
    mesh_height=max(.01,max(v.co.z for v in mesh.vertices))
    for i,channel in enumerate(('Red','Green','Blue','Finish')):
        layer=mesh.uv_layers.new(name=channel)
        values=[]
        for c,f in zip(shades,faces):
            value=c[i] if i<3 else (1 if c==glass else .75 if c==light else .45 if c in (iron,lead,bronze) else .08)
            if collection_name=='Nature' and i==3:
                for index in f:
                    height=mesh.vertices[index].co.z
                    sway=0 if name.startswith('Rock') else min(1.,max(0.,height/mesh_height))
                    values.extend((sway,0.))
            else:
                values.extend([value,0.]*len(f))
        layer.data.foreach_set('uv',values)
    if name.startswith(('Rock','Briar','Oak','Birch','Beech')):
        import bmesh
        bm=bmesh.new()
        bm.from_mesh(mesh)
        bmesh.ops.remove_doubles(bm,verts=list(bm.verts),dist=.0001)
        for f in bm.faces:
            f.smooth=len(f.verts)==3
        bm.to_mesh(mesh)
        bm.free()
        mesh.update()
    bpy.ops.export_scene.fbx(filepath=str(out/(name+'.fbx')),use_selection=True,
        apply_unit_scale=True,mesh_smooth_type='FACE',add_leaf_bones=False,axis_forward='-Y',axis_up='Z')
    palette=list(dict.fromkeys(shades))
    for c in palette:
        if c not in mats:
            m=bpy.data.materials.new('Finish_'+''.join('%02x'%round(v**(1/2.2)*255) for v in c))
            m.diffuse_color=(*c,1)
            mats[c]=m
        mesh.materials.append(mats[c])
    mesh.polygons.foreach_set('material_index',[palette.index(c) for c in shades])
    print(collection_name,name,len(verts),len(faces))
    obj.location=(len(bpy.data.objects)%5*90,len(bpy.data.objects)//5*110,0)
    if name.startswith('RW'): obj.location=(0,1200+len(bpy.data.objects)*90,0)
    verts.clear(); faces.clear(); shades.clear()
