"""Modular airfield and river district. Source coordinates in metres, +X along the strip."""
collection_name='Theater'
from pathlib import Path
import struct
exec(Path(__file__).with_name('meshkit.py').read_text().split('def save(name):')[0])
groups=[]
def module(tag,name):
    mesh=bpy.data.meshes.new(name)
    mesh.from_pydata(verts,[],faces)
    mesh.update()
    assert not mesh.validate(),name
    obj=bpy.data.objects.new(name,mesh)
    bpy.context.collection.objects.link(obj)
    obj.location=(0,tag*820,0)
    palette=list(dict.fromkeys(shades))
    for color in palette:
        if color not in mats:
            m=bpy.data.materials.new(name+'_%02d'%len(mats))
            m.diffuse_color=(*color,1)
            m.roughness=.74
            mats[color]=m
        mesh.materials.append(mats[color])
    for p,t in zip(mesh.polygons,shades):p.material_index=palette.index(t)
    mesh.calc_loop_triangles()
    for c in palette:
        data=bytearray()
        for t in mesh.loop_triangles:
            if shades[t.polygon_index]!=c:continue
            for i in reversed(t.vertices):
                data+=struct.pack('<6f',*(mesh.vertices[i].co*100),*t.normal)
        assert len(data)>0 and len(data)%72==0
        groups.append(struct.pack('<II3f',tag,len(data)//24,*c)+data)
    verts.clear();faces.clear();shades.clear()
def paint(x,y,w,d,c=white,z=.026,angle=0):
    box(x,y,z,w,d,.012,c,angle)
for tag,L,W in ((0,2600,45),(1,1050,30)):
    box(0,0,-.1,L,W,.2,road if not tag else lead)
    box(0,88,-.11,L-90,22,.22,lead)
    paint(0,88,L-100,.28,gold)
    n=3 if tag else 8
    box(0,162,-.115,n*84+48,148,.22,stone)
    for k in range(n):
        x=(k-(n-1)*.5)*84
        paint(x,137,.32,78,gold)
        paint(x,176,19,.4,gold)
        for side in (-1,1):paint(x+side*32,157,.28,48)
    for x in range(-L//2+172,L//2-140,55):paint(x,0,27,.86)
    for side in (-1,1):
        paint(0,side*(W*.5-.8),L-4,.42)
        for j in range(10):
            paint(side*(L/2-24),(j-4.5)*(W-5)/10,28,(W-5)/16)
        for j in range(1,4 if tag else 7):
            for k in (-1,1):paint(side*(L/2-j*118),k*W*.27,31,4 if j==2 else 1.8)
        # 09/27, seven-segment threshold stencils.
        for j,digit in enumerate('09' if side<0 else '27'):
            for segment in {'0':'abcdef','9':'abcdfg','2':'abdeg','7':'abc'}[digit]:
                u,v,w,d={'a':(10,0,2,8),'b':(5,4,9,1.6),'c':(-5,4,9,1.6),
                    'd':(-10,0,2,8),'e':(-5,-4,9,1.6),'f':(5,-4,9,1.6),'g':(0,0,2,8)}[segment]
                paint(side*(L/2-73-u),-side*(v+13*(j-.5)),w,d)
        for x,a in [(side*(L/2-70),90),(side*L*.19,side*40)]:
            box(x,44,-.12,88/abs(sin(radians(a))),21,.23,lead,a)
            paint(x,44,88/abs(sin(radians(a))),.27,gold,.021,a)
            for dx in (-2,2):paint(x+dx,44,.48,21,gold,.038,a)
    # Access road with a branch to both plants.
    box(0,410,-.12,17,380,.25,road)
    box(0,295,-.12,685,15,.26,lead)
    for side in (-1,1):box(340*side,323,-.12,14,55,.25,road)
    module(tag,'Main' if not tag else 'Forward')
def lanes(length):
    box(0,0,-.14,length,24,.28,lead)
    box(0,0,-.085,length,19,.19,road)
    for side in (-1,1):
        paint(0,side*9,length,.25)
        paint(0,side*.22,length,.14,gold)
        for x in range(-length//2+8,length//2,18):paint(x,side*4.5,7,.21)
lanes(1200)
module(2,'DualCarriageway')
lanes(900)
for s in (-1,1):
    y=s*11
    box(0,y,-2.5,900,2.4,4.6,iron)
    for x in range(-450,450,30):
        z=3 if x%150==0 else 17
        end=3 if (x+30)%150==0 else 17
        beam((x,y,z),(x+30,y,end),1.25,lead)
        beam((x,y,0),(x+30,y,end),.87,rust)
        beam((x,y,0),(x,y,z),1,iron)
    box(0,y,1,900,.65,1.25,stone)
for x in range(-450,451,150):
    box(x,0,-17,9,24,29,stone)
    box(x,0,-3,15,26,4,stone)
module(3,'SteelSpan')
for x in (-27,0,27):
    for y in (-18,18):
        drum(x,y,0,12,12,19,cream,28)
        drum(x,y,19,12,4,2,lead,28)
        for z in (2,15):drum(x,y,z,12.2,12.2,.95,rust,28)
        beam((x,y,3),(x,0,3),1.4,iron)
beam((-45,0,3),(45,0,3),1.5,iron)
module(4,'TankFarm')
for y in (-17,17):
    box(0,y,8,90,32,16,stone)
    gable(0,y,16,92,34,6,lead)
    for x in range(-42,45,6):box(x,y,8,.6,32.6,16,iron)
    for side in (-1,1):
        box(side*45,y,5,.3,18,10,iron)
        box(0,y+side*16,12,87,.3,3,glass)
for x in (-30,-13):
    drum(x,40,0,4,2.6,52,red)
    for j in range(3):drum(x,40,36+j*6,3.2-.17*j,3.11-.17*j,3,cream)
for y in (-38,-44):
    for s in (-1,1):box(0,y+s*.75,.25,160,.2,.24,iron)
    for x in range(-79,80,2):box(x,y,.09,.28,2.3,.18,wood)
module(5,'Works')
drum(0,0,0,3,1.5,27,iron)
drum(0,0,26,5,5,1.2,stone)
for k in range(-6,7):
    a=k*.13
    box(5-5*cos(a),10*sin(a),31,1,1.42,6,cream,-k*4)
    beam((6,0,31),(5-5*cos(a),10*sin(a),31),.16,lead)
module(6,'Scanner')
box(0,0,1.06,9.3,2.55,.62,iron)
box(3.1,0,2.03,2.55,2.49,2.3,grass)
box(3.35,0,2.57,2.22,2.52,.83,glass)
box(-1.5,0,2.33,6.35,2.48,1.94,bronze)
for s in (-1,1):
    for x in (-3.55,-2.02,2.89):
        for r,y in ((.67,1.1),(.34,1.34)):
            loft(*[[(x+r*cos(k*pi/6),s*y+j*.15,.68+r*sin(k*pi/6)) for k in range(12)] for j in (1,-1)],iron if r>.5 else lead)
    box(4.4,s*.92,1.44,.15,.32,.28,light)
module(7,'Hauler')
box(0,0,-13,465,95,26,stone)
for x in (-185,0,185):
    box(x,96,-13,50,175,26,stone)
    box(x,-10,8,90,54,16,cream)
    gable(x,-10,16,92,55,7,lead)
    for d in (-1,1):
        for s in (-1,1):beam((x+d*12,98+s*13,0),(x+d*6,98+s*6,32),1.85,gold)
    box(x,98,33,23,22,4,gold)
    beam((x,67,35),(x,153,43),3,gold)
    beam((x,98,34),(x,98,60),2,iron)
    for end,z in ((67,35),(153,43)):beam((x,98,60),(x,end,z),.4,lead)
    beam((x,145,43),(x,145,17),.3,iron)
    box(x,145,16,3,10,2,lead)
for x in (-90,90):
    for y in (-10,24):drum(x,y,0,15,15,18,cream,28)
# Service road, apron striping, bollards, roller doors and service stairs.
box(0,-110,-.16,18,142,.34,road)
for x in (-185,0,185):
    for side in (-1,1):
        for u in (-26,-9,9,26):
            box(x+u,-10+side*27,6,12,.44,12,lead)
            for z in range(2,12,2):box(x+u,-10+side*27.3,z,12,.22,.21,iron)
            box(x+u,-10+side*27.3,14,10,.35,1.9,glass)
        for i in range(-4,5):box(x+i*11,-10+side*27,8,.45,.95,16,iron)
        for i in range(6):
            drum(x+side*22,55+i*23,0,1.15,1.25,1.8,gold,10)
            drum(x+side*22,55+i*23,1.5,1.45,1.45,.4,iron,10)
        for y in range(57,175,8):paint(x+20*side,y,.52,5,gold)
        beam((x+15*side,93,0),(x+8*side,104,30),1.2,iron)
        beam((x+15*side,104,0),(x+8*side,93,30),1.2,iron)
    box(x+9,109,32,8,7,5,gold)
    box(x+9,109,33,8.2,7.2,2,glass)
    for k in range(3):
        for j in range(3):
            for h in range(1+(j+k)%3):
                box(x+4*k-5,141+14*j,1.5+3*h,3.8,13,2.95,[rust,teal,lead,cream][(j+h+k)%4])
    for y in (22,176):paint(x,y,45,.8,gold)
for x in (-90,90):
    for y in (-10,24):
        drum(x,y,18,15,6,1.8,lead,28)
        for z in (2,15):drum(x,y,z,15.2,15.2,.9,rust,28)
    for k in (-8,8):beam((x+k,-26,5),(x+k,38,5),1.2,iron)
module(8,'Quay')
def hull(z,l,w):
    return [(u*l,v*w,z) for u,v in [(-1,-.72),(-.88,-1),(.62,-1),(.94,-.5),(1,0),(.94,.5),(.62,1),(-.9,1),(-1,.72)]]
loft(hull(-6,132,15),hull(13,149,25),lead)
loft(hull(13,149,25),hull(18,158,35),iron)
box(-25,-8,17.4,248,33,1.8,road,9)
for d in (-1,1):
    paint(-25-d*2.35,-8+d*15,245,.6,white,18.34,9)
    paint(70,d*8,113,.7,gold,18.1)
for k in range(-9,9):paint(-25+12*k,-8+1.9*k,6,.6,cream,18.35,9)
for x in (-97,-88,-79):paint(x,(x+25)*.158-8,.4,32,iron,18.36,9)
box(9,24,27,42,12,19,lead)
box(9,24,37,44,15,3,glass)
box(9,24,39,45,16,1,stone)
drum(8,24,39,2,1,19,iron)
for z in (44,52):box(8,24,z,4,19,1,stone)
for side in (-1,1):
    for x in range(-121,105,19):
        box(x,side*27,13,16,4,2,lead)
        box(x,side*29,14,16,.22,1.5,cream)
        for j in range(3):box(x-5+j*5,side*29,12,3,1.5,1.5,stone)
    for x in range(-92,85,11):paint(x,side*30,7,.38,cream,18.05)
    for x in (-66,52):box(x,side*31,16,22,10,3.84,lead)
for x in (-9,0,9,18,27):
    box(x,24,29,6,12.4,1.8,glass)
    box(x,24,31,7,13,.4,iron)
for x in (4,20):
    drum(x,24,39,2.6,2.6,6,stone)
    drum(x,24,45,2.6,.6,1,white)
for x in range(-120,86,20):
    for j in (0,1):
        paint(x,11+7*j,14,.32,gold,18.07)
        paint(x-7,14,.35,7,gold,18.07)
for k in range(14):paint(100+k*2,0,1,16,white,18.08)
module(9,'Resolute')
# Stores use the station origin and face along local X.
def tube(x0,x1,y,z,r0,r1,color):
    loft(*[[(x,y+r*cos(k*pi/10),z+r*sin(k*pi/10)) for k in range(20)] for x,r in [(x0,r0),(x1,r1)]],color)
for tag,l,r,c,name in [(10,3.35,.124,cream,'Kite'),(11,2.38,.165,grass,'Stone'),(12,2.2,.212,lead,'Cluster'),(13,3.71,.265,lead,'Ferry')]:
    profile=[(-.5,.83),(-.39,1),(.29,1),(.4,.82),(.47,.53),(.51,.09)]
    if tag==12:profile=[(-.5,.88),(-.44,1),(.42,1),(.5,.91)]
    if tag==13:profile=[(-.52,.08),(-.39,.62),(-.23,.94),(0,1),(.27,.96),(.4,.71),(.49,.29),(.51,.05)]
    for (a,b),(u,v) in zip(profile,profile[1:]):tube(a*l,u*l,0,-.08,b*r,v*r,c)
    tube(-.21*l,-.18*l,0,-.08,r*1.03,r*1.03,gold)
    if tag==12:
        for i in range(7):
            a=i*pi/3
            tube(.5*l,.502*l,.118*cos(a) if i else 0,-.08+(.118*sin(a) if i else 0),.044,.044,iron)
    elif tag!=13:
        for s in (-1,1):
            box(-.39*l,s*.17,-.08,.38,.28,.018,lead)
            box(-.39*l,0,-.08+s*.17,.38,.018,.28,lead)
        if tag==10:
            tube(.493*l,.512*l,0,-.08,.047,.03,glass)
            box(.12,0,-.08,.57,.97,.019,lead)
    module(tag,name)
# Separately editable convoy, field support and protection modules.
box(0,0,1.22,6.45,3.15,1.02,grass)
for y in (-1.38,1.38):
    box(0,y,.7,6.59,.66,1.19,iron)
    for k in range(7):
        x=-2.7+.9*k
        loft(*[[(x+.41*cos(i*pi/10),y+d,.66+.41*sin(i*pi/10)) for i in range(20)] for d in (.37,-.37)],lead)
    box(0,y,1.42,6.72,.88,.18,bronze)
drum(-.42,0,1.71,1.44,1.11,1.02,grass,10)
drum(-.79,.28,2.7,.45,.45,.14,lead)
beam((.42,0,2.23),(5.15,0,2.52),.19,grass)
beam((4.63,0,2.49),(5.25,0,2.54),.25,iron)
module(14,'ArmouredEscort')
box(0,0,1.06,9.3,2.55,.62,iron)
box(3.1,0,2.03,2.55,2.49,2.3,grass)
box(3.35,0,2.57,2.22,2.52,.83,glass)
tube(-4.52,1.72,0,2.52,1.08,1.08,cream)
for x in (-4,-1.45,1.21):tube(x,x+.12,0,2.52,1.12,1.12,rust)
for s in (-1,1):
    for x in (-3.55,-2.02,2.89):
        loft(*[[(x+.66*cos(k*pi/6),s*1.1+j*.2,.68+.66*sin(k*pi/6)) for k in range(12)] for j in (1,-1)],iron)
    box(4.4,s*.92,1.44,.15,.32,.28,light)
drum(-1.6,0,3.51,.5,.5,.24,lead)
module(15,'FuelBowser')
drum(0,0,-.04,13,13,.26,stone,24)
for k in range(20):
    if k%10==0:continue
    a=k*pi/10
    for layer in range(3):
        box(10*cos(a),10*sin(a),.48+.54*layer,1.3,3.09,.55,bronze,k*18)
box(0,0,.74,7.2,3.6,1.04,grass)
drum(-.64,0,1.14,1.35,1.17,1.28,lead)
for y in (-1.,0.,1.):
    for z in (0.,.84):
        beam((-2.5,y,2.18+z),(2.92,y,5.21+z),.76,grass)
        beam((2.84,y,5.16+z),(3.,y,5.26+z),.67,iron)
module(16,'Revetment')
for x in (-19,0,19):
    box(x,0,2.21,16,10,4.52,teal)
    gable(x,0,4.47,17,11,2.1,lead)
    for dx in (-5,0,5):box(x+dx,-5.1,2.46,3.1,.2,1.72,glass)
    box(x+6,5.1,1.6,2.,.2,3.2,wood)
drum(-34,0,0,.15,.1,12,lead)
for i in range(5):tube(-34+i*.96,-34+(i+1)*.96,0,11.4,.61-i*.07,.54-i*.07,white if i%2 else red)
for x in (-23,0,23):
    box(x,31,.1,20,19,.4,stone)
    box(x,31,3,12,10,6,lead)
    for j in range(7):box(x-5+j*1.6,31,3,.44,12,5,iron)
    for j in (-3,0,3):
        drum(x+j,31,6,.45,.3,2.8,cream)
        beam((x+j,31,8.9),(x+j+19,31,8.9),.09,iron)
module(17,'FieldHQ')
target=root/'Unreal/Skyfront/Content/FlightData/Theater.bin'
target.write_bytes(struct.pack('<I',len(groups))+b''.join(groups))
print('THEATER',len(groups),'groups',target.stat().st_size)
bpy.ops.wm.save_as_mainfile(filepath=str(root/'Blender/Environment/Theater.blend'),compress=True)
