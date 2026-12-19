"""Build the SF-22 pilot station. Geometry in centimetres relative to eye."""
import bpy,bmesh,math,struct
from mathutils import Vector
from pathlib import Path
from math import sin,cos,pi
root=Path(__file__).resolve().parents[2]
scene=bpy.context.scene
bpy.ops.wm.read_factory_settings(use_empty=True)
scene=bpy.context.scene
colors={'graphite':(.023,.031,.042),'rubber':(.006,.009,.012),'alloy':(.14,.17,.19),
 'slate':(.059,.078,.092),'ceramic':(.39,.44,.46),'guard':(.63,.039,.014),
 'caution':(.88,.49,.038),'screen':(.002,.012,.014),'lens':(.04,.32,.23)}
for name,rgb in colors.items():
    m=bpy.data.materials.new(name)
    m.diffuse_color=(*rgb,1)
    m.metallic=.55 if name=='alloy' else .09
    m.roughness=.36 if name!='rubber' else .78
def part(name,v,f,mat,bevel=0):
    mesh=bpy.data.meshes.new(name)
    mesh.from_pydata([Vector(p)*.01 for p in v],[],f)
    bm=bmesh.new()
    bm.from_mesh(mesh)
    bmesh.ops.recalc_face_normals(bm,faces=list(bm.faces))
    if bevel:
        bmesh.ops.bevel(bm,geom=list(bm.edges),offset=bevel*.01,segments=2,affect='EDGES',clamp_overlap=True)
    bm.to_mesh(mesh)
    bm.free()
    mesh.update()
    ob=bpy.data.objects.new(name,mesh)
    scene.collection.objects.link(ob)
    mesh.materials.append(bpy.data.materials[mat])
    return ob
def tube(name,rings,mat,b=0):
    n=len(rings[0])
    faces=[list(range(n)),list(range(n*(len(rings)-1),n*len(rings)))]
    for j in range(len(rings)-1):
        for i in range(n):
            a=j*n+i;c=j*n+(i+1)%n
            faces.append((a,c,c+n,a+n))
    return part(name,sum(rings,[]),faces,mat,b)
def box(name,x,y,z,w,h,d,m='graphite',b=.08,a=0):
    return tube(name,[[(xx,y+i*cos(a)-j*sin(a),z+j*cos(a)+i*sin(a)) for i,j in
      [(-w/2,-h/2),(w/2,-h/2),(w/2,h/2),(-w/2,h/2)]] for xx in (x-d/2,x+d/2)],m,b)
def dial(name,x,y,z,r,d,m,n=16):
    return tube(name,[[(xx,y+r*cos(i*2*pi/n),z+r*sin(i*2*pi/n)) for i in range(n)] for xx in [x-d/2,x+d/2]],m)
def screw(x,y,z):
    dial('Recess',x,y,z,.39,.13,'rubber',10)
    dial('Steel fastener',x-.09,y,z,.27,.12,'alloy',10)
    box('Slot',x-.16,y,z,.38,.07,.04,'rubber',0,.6)
def dome(name,x,y,z,r,d,mat):
    dial(name,x,y,z,r,d,mat,28)
    for k in range(12):
        t=k*pi/6
        box('Knurl',x,y+r*cos(t),z+r*sin(t),.18,.19,d*.92,'slate',0,t)
    box('Index',x-d*.5-.03,y,z+r*.53,.13,r*.72,.07,'ceramic',0)
# Instrument binnacle, chamfered shoulders and glare shield.
profile=[(-52,-53),(-50,-29),(-36,-17),(-17,-15),(17,-15),(36,-17),(50,-29),(52,-53)]
tube('Instrument tub',[[(x,y,z) for y,z in profile] for x in (82,111)],'slate',.56)
for x,z,w,h,mat in [(88,-15,75,2.4,'graphite'),(85,-14.5,73,1.3,'rubber'),(78,-15.7,70,.36,'alloy')]:
    box('Anti-glare overhang',x,0,z,w,h,15,mat,min(.34,h*.25))
for side in [-1,1]:
    box('Sloped shoulder',87,side*42,-21,20,3.8,19,'graphite',.6,-side*.61)
    box('Sidewall',47,side*53,-36,25,40,100,'graphite',1.1)
    box('Padded sill',48,side*51,-15,22,3,102,'rubber',.64)
    box('Sill trim',47,side*41,-14.2,1.8,1.2,98,'alloy',.27)
    box('Sill inset',47,side*42,-14.1,.42,.52,97,'rubber',.11)
    for k in range(7):
        box('Locking lug',18+8*k,side*41,-13.6,2.5,1.7,3.6,'graphite',.31)
        box('Latch',18+8*k,side*41,-12.7,1.3,.24,1.5,'alloy',.07)
    for i in range(5):
        box('Vent',79,side*40,-24-i*.68,4,.34,.36,'rubber',.08)
    box('Emergency surround',77,side*40,-31,5.3,6.6,4,'rubber',.43)
    box('Safety cover',74.8,side*40,-30.6,3.2,4.2,1.7,'guard',.37)
    for j in range(3): box('Warning',73.91,side*40,-29.4-j*.96,2.6,.38,.12,'caution',.03,.22)
# Each glass surface at x=79. Cutout dimensions match the projected UE displays.
for y,w in [(-25,18),(0,21),(25,18)]:
    z=-26.8
    for x,extra,h,d,mat,b in [(81.5,5,21,2.2,'graphite',.42),(80.3,4,20,.75,'alloy',.22),
                              (79.9,3.6,19.65,.78,'rubber',.22),(79.5,.65,15.75,.65,'slate',.17),
                              (79.25,0,15,.5,'screen',.08)]:
        box('Display housing',x,y,z,w+extra,h,d,mat,b)
    for sign in (-1,1):
        for i in range(5):
            yy=y+sign*(w/2+1.08);zz=z+(i-2)*2.65
            box('Line select',78.94,yy,zz,1.15,1.68,1.24,'slate',.18)
            box('Key mark',78.29,yy,zz,.52,.11,.08,'ceramic',0)
            yy=y+(i-2)*2.8
            box('Function key',78.94,yy,z+sign*8.64,1.98,1.19,1.3,'graphite',.14)
            box('Key legend',78.25,yy,z+sign*8.64,.8,.14,.08,'alloy',0)
        screw(79.26,y+sign*(w/2+1),z+8.64)
        dome('Gain',78.55,y+sign*(w/2+.24),z-8.67,.88,2,'rubber')
    for k in range(3):
        box('Annunciator',78.13,y-7+k*.69,z+8.64,.42,.3,.11,['lens','caution','graphite'][k],0)
# Closed footwell, lower centre pedestal and side consoles for free look.
box('Footwell',35,0,-75,114,5,156,'rubber',.65)
box('Lower bulkhead',91,0,-61,112,38,10,'graphite',.74)
box('Center pedestal',74,0,-57,22,28,21,'rubber',1.25)
box('Radio unit',62,0,-50,20,10,3,'slate',.4)
box('Radio glass',60.3,0,-48.3,13,2.4,.51,'screen',.17)
for j in range(6):
    box('Preset',60,-7.5+3*j,-52,2.2,1.9,1.24,'rubber',.13)
    box('Preset mark',59.31,-7.5+3*j,-52,.82,.16,.15,'alloy',.04)
for sign in [-1,1]:
    box('Lower wall',29,sign*51,-53,22,56,151,'rubber',.73)
    box('Switch console',37,sign*34,-53,19,32,89,'graphite',1.3)
    box('Switch bezel',43,sign*34,-37,16,2,63,'slate',.38)
    box('Side garnish',39,sign*40,-29,1,1.25,74,'rubber',.25)
    for k in range(6):
        x=24+k*8
        box('Key row',x,sign*34,-35.8,12,.48,6.7,'rubber',.2)
        for j in range(3):
            y=sign*(30+j*4)
            box('Base',x,y,-35.2,2.1,1.47,2,'alloy',.21)
            box('Toggle',x,y,-33.95,.81,2.26,.81,'graphite',.14,sign*.15)
            box('Grip',x,y-sign*.18,-32.84,1.41,.7,1.21,'guard' if k==3 and j==1 else 'ceramic',.14)
    box('Pedal',73,sign*18,-62,11,14,4,'slate',.6)
    for k in range(5): box('Pedal tread',70.8,sign*18,-57-k*2.35,9,.78,.62,'rubber',.16)
# Auxiliary fuse strips and outboard switch banks continue below the MFDs.
for sign in [-1,1]:
    box('Breaker bank',80,sign*23.6,-40.6,26,6.8,2.4,'graphite',.32)
    for k in range(10):
        y=sign*(13.7+2.17*k)
        dial('Reset collar',78.6,y,-39.2,.73,.68,'alloy',12)
        dial('Circuit reset',78.1,y,-39.2,.55,.72,'rubber',12)
        box('Reset legend',78.25,y,-38.06,.87,.19,.14,'ceramic',.018)
    box('Mode bank',79,sign*8,-40,4.7,6,2.2,'rubber',.2)
    dome('Selector',77.3,sign*8,-39.65,1.53,1.45,'slate')
    for j in range(3):
        y=sign*(43.+j*3.3)
        box('Auxiliary plate',72,y,-25.1,3.14,13,3,'graphite',.16)
        for k in range(5):
            z=-20.8-k*2.15
            box('Auxiliary key',70.1,y,z,2.26,1.64,1.3,'rubber',.13)
            box('Auxiliary legend',69.41,y,z,1.07,.23,.1,'alloy' if k else 'lens',.02)
    # Ribbed side rail and inset fixings
    for j in range(5):
        x=45+j*6
        box('Cockpit rail brace',x,sign*40.2,-26,1.5,19,1.8,'slate',.21,sign*.15)
        box('Rail fastener',x,sign*39.12,-19.2,.87,.79,1.1,'alloy',.16)
    box('Windscreen foot',64,sign*60,-15.7,5.7,9,5.3,'graphite',.63,-sign*.17)
    screw(61.3,sign*60,-13.7)
box('Standby cluster',79,0,-41,10,8,2,'graphite',.28)
dial('Standby bezel',77.6,0,-41,3.6,.9,'alloy',40)
dial('Standby glass',77.,0,-41,3.26,.36,'screen',40)
for j in range(24):
    t=j*pi/12
    box('Timing scale',76.77,2.8*cos(t),-41+2.8*sin(t),.55 if j%3==0 else .24,.11,.08,'ceramic',0,t)
box('Pointer',76.65,.43,-39.93,2.4,.15,.13,'caution',.025,1.19)
# HUD projector, side supports and laminated canopy rails.
box('Projector base',84,0,-13,28,2.8,13,'rubber',.48)
box('Optics',83,0,-11.6,22,.55,10,'lens',.18)
for sign in [-1,1]:
    box('Combiner bracket',88,sign*15,-8.7,1.1,10,3,'graphite',.23,sign*.15)
    for j in range(2): screw(86.4,sign*(15.44-j*.54),-11+j*3.6)
    for k in range(9): screw(75.31,sign*(16.5+2.06*k),-15)
    for k in range(6):
        box('Warning lamp',76,sign*(18.5+k*2.7),-17,2.2,.72,1,'rubber',.08)
        box('Annunciator lens',75.43,sign*(18.5+k*2.7),-17,1.5,.37,.14,'caution' if k==1 else 'slate',.035)
def bow(name,x,w,h,r,mat):
    rings=[]
    for i in range(97):
        a=(i/96-.5)*3.76
        rings.append([(x+r*cos(t), (w+r*sin(t))*sin(a), (h+r*sin(t))*cos(a)-12) for t in (j*pi/5 for j in range(10))])
    tube(name,rings,mat)
bow('Canopy seal',65,64,46,2,'rubber')
bow('Forged arch',63.9,64,46,1.57,'graphite')
bow('Inlay',62.44,64,46,.24,'alloy')
for i in range(-16,17):
    a=i*.107
    screw(62.1,64*sin(a),46*cos(a)-12)
bpy.context.view_layer.update()
for screen in bpy.data.screens:
    for area in screen.areas:
        if area.type=='VIEW_3D':
            view=area.spaces.active
            view.overlay.show_floor=False
            view.shading.color_type='MATERIAL'
            view.shading.show_cavity=True
            view.region_3d.view_location=(.72,0,-.045)
            view.region_3d.view_rotation=Vector((1,0,-.07)).to_track_quat('-Z','Y')
            view.region_3d.view_distance=1.3
bpy.context.preferences.filepaths.save_version=0
bpy.ops.wm.save_as_mainfile(filepath=str(root/'Blender/Aircraft/SF22_Station.blend'),compress=True)
out=root/'Unreal/Skyfront/Content/FlightData/Station.bin'
out.parent.mkdir(exist_ok=True)
with out.open('wb') as f:
    f.write(struct.pack('<II',0x53463232,len(colors)))
    for mat,color in colors.items():
        verts={};idx=[]
        for ob in scene.objects:
            if ob.active_material.name!=mat: continue
            mesh=ob.data
            mesh.calc_loop_triangles()
            norms=mesh.corner_normals
            for tri in mesh.loop_triangles:
                for i in reversed(tri.loops):
                    pos=mesh.vertices[mesh.loops[i].vertex_index].co*100
                    row=tuple(round(a,5) for a in (*pos,*norms[i].vector))
                    idx.append(verts.setdefault(row,len(verts)))
        f.write(struct.pack('<3fII',*color,len(verts),len(idx)))
        for v in verts: f.write(struct.pack('<6f',*v))
        f.write(struct.pack('<%di'%len(idx),*idx))
        print(mat,len(verts),len(idx)//3)
print('Station',len(scene.objects),'objects')
