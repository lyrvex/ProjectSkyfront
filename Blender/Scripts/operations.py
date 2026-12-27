"""Operations set. Axes in metres, +X forward, Blender Y left."""
import bpy,math,struct
from math import sin,cos,pi
from pathlib import Path
src=Path(__file__).with_name('station.py').read_text()
exec(src.split('# Instrument binnacle')[0])
def body(tag,rows,m='slate',n=24):
    return tube(tag,[[(100*x,100*(y+w*cos(t)),100*(z+h*sin(t))) for t in (j*2*pi/n for j in range(n))]
                     for x,y,z,w,h in rows],m)
def panel(tag,rows,m='alloy'):
    tube(tag,[[(100*(x+u*w),100*y,100*(z+h*v)) for u,v in [(-1,0),(-.7,1),(.67,1),(1,.35),(.98,-.3),(.55,-.84),(-.72,-.52)]] for x,y,z,w,h in rows],m)
def block(tag,x,y,z,w,h,d,m):
    box(tag,x*100,y*100,z*100,w*100,h*100,d*100,m,min(w,h,d)*12)
def tail(tag,x,y,z,w,h):
    tube(tag,[[(100*(x+dx),100*(y+dy),100*(z+dz)) for dx,dz in [(-w,0),(w,0),(0,h),(-w*.8,h)]] for dy in (-.11,.11)],'alloy',4)
body('Lift',[(x,0,z,w,h) for x,z,w,h in [(-12,1.9,.18,.21),(-9,1.2,.9,1),(-6,.36,1.44,1.5),(-4,.17,1.57,1.58),(6,.17,1.57,1.58),(8,.16,1.49,1.47),(9.3,.04,1.17,1.06),(10,-.1,.71,.64),(10.4,-.14,.18,.22)]])
body('Lift',[(7.6,0,.81,1.45,.64),(8.3,0,.72,1.42,.51),(9.51,0,.44,.99,.22)],'screen')
tail('Lift',-9.4,0,1.4,2.1,4.6)
for s in (-1,1):
    panel('Lift',[(1.3,0,1.52,2.43,.34),(.51,s*7,1.43,1.84,.26),(-1.6,s*14,1.61,.62,.09)])
    panel('Lift',[(-9,0,2.7,1.4,.17),(-11,s*5,3.2,.75,.085)])
    body('Lift',[(x,s*4.52,.46,r,r) for x,r in [(-.66,.47),(0,.64),(1.54,.87),(2.62,.8),(2.7,.67)]],'graphite')
    body('Lift',[(2.71,s*4.52,.46,.64,.64),(2.78,s*4.52,.46,.62,.62)],'rubber')
    for j in range(7):block('Lift',6-1.6*j,1.54*s,.54,.11,.38,.45,'screen')
    for j in [-1,1]:block('Lift',-9.8,s*.125,4.8+j*.14,.06,.12,1.35,'ceramic')
    for j in (-1,1):block('Truck',j*2,1.21*s,.58,.4,1.06,1.08,'rubber')
block('Truck',0,0,1,2.4,.82,6.6,'graphite')
block('Truck',2.2,0,2.02,2.33,1.62,2,'slate')
block('Truck',2.52,0,2.26,2.4,.65,1.55,'screen')
block('Truck',-1,0,2.1,2.52,1.96,4.25,'alloy')
block('Drop',0,0,.92,2.1,1.85,2.1,'slate')
tube('Drop',[[(100*r*cos(a),100*r*sin(a),z*100) for a in [j*pi/20 for j in range(40)]] for z,r in [(8,4),(9,3.8),(10,3),(10.7,1.55),(10.9,.22)]],'ceramic')
for j in range(10):
    t=j*pi/5
    tube('Drop',[[(100*r*cos(t)+u,100*r*sin(t)+v,z*100) for u,v in [(3,0),(0,3),(-3,0),(0,-3)]] for r,z in [(.86,1.7),(4,8)]],'graphite')
for j in range(3):
    body('Radar',[(-2,0,2.8+j*.39,.48,.21),(2,0,2.8+j*.39,.48,.21)],'alloy')
block('Radar',0,0,1.65,.45,3.3,.45,'graphite')
block('Radar',0,0,.46,3.4,.92,4,'slate')
for y in [-1,1]:
    block('Gear',-1.2,y*1.14,-1.34,.16,.78,.17,'alloy')
    block('Gear',-1.2,y*1.14,-1.52,.35,.51,.51,'rubber')
block('Gear',4,0,-1.31,.15,.82,.16,'alloy')
block('Gear',4,0,-1.5,.29,.45,.45,'rubber')
groups={}
for ob in scene.objects:
    key=['Lift','Truck','Drop','Radar','Gear'].index(ob.name.split('.')[0]),list(colors).index(ob.active_material.name)
    rows=groups.setdefault(key,[])
    mesh=ob.data
    mesh.calc_loop_triangles()
    for tri in mesh.loop_triangles:
        for i in tri.vertices:
            p=mesh.vertices[i].co*100
            rows.append((p.x,-p.y,p.z,tri.normal.x,-tri.normal.y,tri.normal.z))
    ob.location.y=key[0]*22
with (root/'Unreal/Skyfront/Content/FlightData/Operations.bin').open('wb') as f:
    f.write(struct.pack('<I',len(groups)))
    for (tag,m),rows in sorted(groups.items()):
        f.write(struct.pack('<II3f',tag,len(rows),*list(colors.values())[m]))
        for row in rows:f.write(struct.pack('<6f',*row))
bpy.context.preferences.filepaths.save_version=0
bpy.ops.wm.save_as_mainfile(filepath=str(root/'Blender/Aircraft/Operations.blend'),compress=True)
