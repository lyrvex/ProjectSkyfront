"""Skyfront district library, one mesh per reusable module. Metres."""
import bpy,math,random
from math import sin,cos,pi,radians
from mathutils import Vector,Matrix
from pathlib import Path
root=Path(__file__).resolve().parents[2]
out=root/'Assets/Models/District'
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
    plane.data.foreach_set('uv',coords)
    # Store linear face colours and surface type in independent UV U components.
    for i,channel in enumerate(('Red','Green','Blue','Finish')):
        layer=mesh.uv_layers.new(name=channel)
        values=[]
        for c,f in zip(shades,faces):
            value=c[i] if i<3 else (1 if c==glass else .75 if c==light else .45 if c in (iron,lead,bronze) else .08)
            values.extend([value,0.]*len(f))
        layer.data.foreach_set('uv',values)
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
    print('DISTRICT',name,len(verts),len(faces))
    obj.location=(len(bpy.data.objects)%5*90,len(bpy.data.objects)//5*110,0)
    if name.startswith('RW'): obj.location=(0,1200+len(bpy.data.objects)*90,0)
    verts.clear(); faces.clear(); shades.clear()

def house(i):
    floors=[3,4,3,5,4,2,3,4,2,5,3,4][i]
    h=3.9+3.06*(floors-1)
    wall=rgb('cbb891 c98062 ebdfcc a4775f b4bcaf e5c693 dca487 d8d0b8 b77a63 c1b59d cfd5ce dab794'.split()[i])
    roof=[rust,lead,rgb('733d33'),lead,rgb('52656c'),rust][i%6]
    trim=white if i%3 else cream
    accent=[teal,iron,rust,wood][i%4]
    box(0,0,h/2,19.96,15.9,h,wall)
    box(0,0,.32,20,16.18,.68,stone)
    box(0,0,3.83,20.05,16.34,.28,trim)
    box(0,0,h-.23,20,16.38,.22,trim)
    for side in (-1,1):
        for j in range(4):
            x=-7.35+j*4.9
            box(x,side*7.99,1.93,4.23,.14,3.1,iron)
            box(x,side*8.09,1.99,3.96,.1,2.77,glass)
            for dx in (-.81,.81): box(x+dx,side*8.18,1.91,.09,.13,2.95,bronze)
            box(x,side*8.19,2.81,4.19,.13,.105,trim)
            if side==1 and j!=0:
                box(x,8.65,3.13,4.35,1.56,.14,accent,-10,'X')
                box(x,9.41,2.9,4.35,.1,.26,accent)
                for k in range(-2,3): box(x+k*.83,8.65,3.21,.19,1.57,.026,cream,-10,'X')
        for x in (-9.72,9.72): box(x,side*8.07,h*.5,.37,.31,h,trim)
        for level in range(1,floors):
            z=3.9+(level-1)*3.06+1.55
            for j in range(5):
                x=(j-2)*3.78
                box(x,side*8.005,z,1.94,.2,2.24,trim)
                box(x,side*8.14,z,1.67,.11,2.01,glass)
                box(x,side*8.23,z,.084,.085,2.03,trim)
                box(x,side*8.24,z+.47,1.72,.1,.084,trim)
                box(x,side*8.19,z-1.11,2.14,.55,.13,stone)
                if i%3==1:
                    for s in (-1,1): box(x+s*1.25,side*8.13,z,.48,.16,2.02,accent)
                if side==1 and (j+i)%2==0 and i%3!=1:
                    box(x,8.49,z-1.28,2.64,1.26,.14,trim)
                    box(x,9.07,z-.42,2.69,.09,.09,iron)
                    for k in range(-4,5): box(x+k*.32,9.07,z-.87,.052,.065,.84,iron)
                    for s in (-1,1): box(x+s*1.29,8.57,z-.42,.08,1.08,.08,iron)
            if i%2: box(0,side*8.04,z-1.43,19.9,.27,.12,trim)
        for j in (-5,0,5):
            for level in range(floors):
                box(side*10,j,1.94+level*3.06,.12,1.9,1.93,glass)
                box(side*10.1,j,1.+level*3.06,.32,2.12,.13,trim)
    if i%4==3:
        box(0,0,h+.14,20,16.4,.32,lead)
        for s in (-1,1): box(0,s*8,h+.47,20,.26,.56,stone)
        box(4,-2,h+1.32,6,5,2.36,stone)
        box(4,-2,h+2.55,6.35,5.35,.18,lead)
        for j in (-6,-3):
            box(j,3,h+.8,2.2,2.4,1.,cream)
            drum(j,3,h+1.31,.86,.86,.11,iron)
    else:
        rise=3.6+(i%3)*.65
        gable(0,0,h,19.96,16.1,rise,wall)
        for side in (-1,1):
            box(0,side*4.19,h+rise*.5,20.05,math.hypot(8.42,rise),.23,roof,
                -side*math.degrees(math.atan2(rise,8.38)),'X')
            box(0,side*8.44,h,20.07,.23,.22,iron)
            for j in (-6,0,6):
                box(j,side*5.45,h+1.42,2.36,2.7,1.76,trim)
                box(j,side*6.86,h+1.49,1.72,.12,1.21,glass)
                box(j,side*5.47,h+2.37,2.72,3.12,.17,lead)
            for j in range(-9,10,2):
                beam((j,0,h+rise+.12),(j,side*8.4,h+.12),.065,roof if i%2 else lead)
        box(0,0,h+rise+.12,20,.33,.32,roof)
        for j in (-8,7):
            box(j,-1,h+rise,.85,1.1,2.45,wall)
            box(j,-1,h+rise+1.25,1.1,1.34,.22,iron)
    save('Row%02d'%i)
for i in range(12): house(i)

# Clock hall, colonnade, slate spire.
box(0,0,6.6,42,21,13.2,cream)
gable(0,0,13.2,42.6,22,5,teal)
for s in (-1,1):
    for j in range(-5,6):
        x=j*3.82
        box(x,s*10.56,6.9,2.52,.17,10.48,glass)
        box(x,s*10.7,7,.13,.16,10.7,bronze)
        drum(x,s*13,0,.62,.48,12.4,white,10)
        drum(x,s*13,11.8,.6,.91,.65,stone,10)
        drum(x,s*13,0,.88,.72,1.2,stone,10)
    box(0,12*s,12.6,43.6,4,.72,cream)
    box(0,12*s,13.1,44,4.4,.28,teal)
    for k in range(4): box(0,s*(14.3+k*.48),.43-.12*k,42,.61,.86-k*.24,stone)
    for j in range(-2,3): box(21.1*s,j*4,7,.23,2.32,8.2,glass)
box(0,0,18,8.8,8.8,16,stone)
for j in range(4):
    a=j*pi/2
    for radius,dist,col in [(3.23,4.51,iron),(2.93,4.65,cream)]:
        loft(*[[(d*cos(a)-sin(a)*radius*cos(i*pi/16),d*sin(a)+cos(a)*radius*cos(i*pi/16),21+radius*sin(i*pi/16)) for i in range(32)] for d in (dist-.09,dist)],col)
    for k in range(12):
        t=k*pi/6
        beam((4.72*cos(a)-2.4*sin(a)*cos(t),4.72*sin(a)+2.4*cos(a)*cos(t),21+2.4*sin(t)),
             (4.72*cos(a)-2.76*sin(a)*cos(t),4.72*sin(a)+2.76*cos(a)*cos(t),21+2.76*sin(t)),.15,iron)
    for t,b in [(.51,1.69),(2.18,2.3)]:
        beam((4.79*cos(a),4.79*sin(a),21),(4.79*cos(a)-b*sin(a)*cos(t),4.79*sin(a)+b*cos(a)*cos(t),21+b*sin(t)),.17,iron)
box(0,0,26,10,10,.63,cream)
drum(0,0,26.2,7.44,3.,4,teal,4)
drum(0,0,30,3,2.85,4,iron,8)
drum(0,0,34,3.8,.16,9,teal,8)
drum(0,0,43,.13,.13,2.4,bronze)
save('GuildHall')

# Control tower with gallery and raked glass.
drum(0,0,0,6.7,5.6,2.,stone)
drum(0,0,2,5.4,3.85,23,cream,12)
for i in range(12):
    a=(i+.5)*pi/6
    beam((5.38*cos(a),5.38*sin(a),2),(3.86*cos(a),3.86*sin(a),25),.19,lead)
box(0,-4,12.5,3.55,3.77,25,lead)
for j in range(1,9):
    box(0,-5.93,2.75*j,2.65,.16,1.86,glass)
    drum(0,0,2.75*j,5.46-.181*j,5.46-.181*j,.15,stone,12)
for z,r,s,h,c in [(24,4.3,8.1,3,lead),(26.87,8.5,8.5,.57,rust),(27.4,9.45,9.45,.49,cream),
                  (27.87,7.2,7.4,1.35,iron),(29.2,7.4,8.7,4.39,glass),(33.59,9.23,9.23,.7,iron),
                  (34.29,9.35,9.35,.35,cream),(34.64,8.73,6.6,1.37,lead),(36.,4.5,4.5,.31,white)]:
    drum(0,0,z,r,s,h,c)
for i in range(32):
    a=(i+.5)*pi/16; b=a+pi/16
    def polar(t,r,z): return (r*cos(t),r*sin(t),z)
    if i%2==0:
        t=(i+1)*pi/16
        beam(polar(t,7.48,29.),polar(t,8.8,33.65),.23,cream)
    beam(polar(a,9.2,27.8),polar(a,9.2,29.15),.082,iron)
    for z in [28.45,29.15]: beam(polar(a,9.2,z),polar(b,9.2,z),.083,iron)
for i in range(8): drum(0,0,36.3+i,.22,.21,1,white if i%2 else red)
for x in [-4,4]:
    drum(x,0,35.9,.095,.095,5,lead)
    drum(x,0,40.9,.18,.18,.46,light)
drum(0,0,44.3,.28,.2,.6,light)
box(0,0,38.2,6.3,.51,.79,iron,28)
for j in range(3): box(0,0,38.05+j*.26,6.41,.56,.05,white,28)
save('Control')

for variant in range(2):
    trim=[gold,red][variant]
    sheet=[rgb('77858d'),rgb('7c918e')][variant]
    def height(x): return 13.95+3.45*(1-(x/30.)**2)
    box(0,0,6.96,60,45,13.92,sheet)
    for j in range(30):
        x=-29+2*j
        z1,z2=height(x-1),height(x+1)
        box(x,0,(z1+z2)/2,math.hypot(2,z2-z1)+.015,46,.24,lead,-math.degrees(math.atan2(z2-z1,2)),'Y')
        box(x-1,0,z1+.18,.11,46.21,.19,stone)
        for side in (-1,1):
            box(x,side*22.48,(13.8+min(z1,z2))/2,2,.34,min(z1,z2)-13.8,sheet)
            beam((x-1,side*22.97,z1),(x+1,side*22.97,z2),.34,cream)
    for side in (-1,1):
        for j in range(-5,6):
            y=j*4
            box(30.12*side,y,6.91,.37,.31,13.88,lead)
            box(30.12*side,y+1.86,10.6,.24,3.39,2.11,glass)
            box(30.18*side,y+1.86,10.59,.24,3.47,.12,cream)
        for x in (-17,17):
            for j in range(-2,3):
                y=j*7
                box(x,y,height(x)+.38,4,5.92,.49,iron)
                box(x,y,height(x)+.67,3.69,5.54,.12,glass)
                box(x,y,height(x)+.78,.11,5.71,.13,white)
                box(x,y,height(x)+.78,3.76,.13,.13,white)
        box(0,side*22.56,6,48,.23,12,iron)
        for j in range(12):
            x=(j-5.5)*3.94
            box(x,side*22.75,5.83,3.78,.28,11.58,stone if variant else lead)
            for k in range(1,10): box(x,side*22.92,k*1.12,3.8,.082,.07,iron)
            box(x,side*22.98,8.32,3.45,.13,1.09,glass)
            box(x,side*23.04,8.32,.095,.12,1.12,cream)
            box(x,side*23.,1.41,3.75,.18,.45,trim)
        box(0,side*22.93,12.46,50,1.26,.61,trim)
        for x in [-27,27]:
            box(x,side*22.64,1.5,1.75,.33,3.,iron)
            box(x,side*23.,3.35,2.6,1.45,.21,cream)
            for k in range(2):
                drum(x+(-1 if k else 1)*1.3,side*23.84,0,.145,.145,1.57,gold)
        for x in range(-24,25,8): box(x,side*23.19,12.89,1.54,.56,.29,light)
        for j in range(12):
            x=(j-5.5)*4
            beam((x-2,side*22.79,13.1),(x+2,side*22.79,height(x)-.27),.14,iron)
            beam((x+2,side*22.79,13.1),(x-2,side*22.79,height(x)-.27),.14,iron)
    save('Vault'+str(variant))

# Pavement kits, square, market stalls, lighting and vehicles.
for s in (-1,1):
    box(0,s*42,.046,90,6,.11,stone)
    box(s*42,0,.046,6,78,.11,stone)
    for k in range(-14,15):
        box(k*3,s*44.86,.128,2.96,.28,.16,cream)
        box(s*44.86,k*3,.128,.28,2.96,.16,cream)
    for k in range(-12,13):
        box(k*3,s*42,.108,.028,5.6,.01,lead)
        box(s*42,k*3,.108,5.6,.028,.01,lead)
save('Pavement')
box(0,0,.009,78,78,.04,stone)
for x in range(-36,37,6):
    box(x,0,.032,.21,78,.005,cream)
    box(0,x,.035,78,.21,.005,cream)
for x in (-30,30):
    for y in range(-24,25,8):
        for i in (-1,1):
            box(x+i*1.6,y,1.42,.09,.09,2.84,iron)
        box(x,y,.58,4.,1.6,1.1,wood)
        for k in range(-4,5): gable(x+k*.5,y,2.74,.5,4,.86,rust if k%2 else cream)
save('Piazza')
drum(0,0,0,.23,.145,.91,iron)
drum(0,0,.9,.097,.063,5.6,iron,10)
beam((0,0,6.42),(.91,0,6.8),.085,iron)
box(1.02,0,6.81,.94,.46,.16,iron)
box(1.02,0,6.69,.81,.38,.11,light)
save('Streetlight')
for i,col in enumerate((rust,cream,teal,lead)):
    def cross(w,d,h,y):
        return [(-w,y-d,h),(w,y-d,h),(w,y+d,h),(-w,y+d,h)]
    loft(cross(.82,2.13,.19,0),cross(.94,2.23,.74,0),col)
    loft(cross(.93,2.23,.74,0),cross(.87,2.1,.94,0),col)
    loft(cross(.85,1.64,.94,.2),cross(.69,1.04,1.54,.33),glass)
    box(0,.33,1.56,1.41,2.13,.092,col)
    for side in (-1,1):
        beam((side*.85,.35,.93),(side*.7,.35,1.57),.12,col)
        box(side*.59,-2.208,.7,.51,.08,.19,white)
        box(side*.59,2.208,.7,.51,.08,.19,red)
        for y in (-1.38,1.38):
            for r,x,c in [(.37,.91,iron),(.22,1.03,stone)]:
                loft(*[[(side*x+k,y+r*cos(j*pi/6),.37+r*sin(j*pi/6)) for j in range(12)] for k in (-.08,.08)],c)
    save('Estate'+str(i))
for i in range(2):
    drum(0,0,0,.25,.12,4.7,wood,9)
    for j in range(14):
        a=j*2.4
        x,y=1.81*cos(a),1.81*sin(a)
        z=3.7+j*.28
        beam((0,0,z*.46),(x,y,z),.14,wood)
        c=rng.choice([grass,rgb('628241'),rgb('506e30'),rgb('829749')])
        r=rng.uniform(1.44,2.46)
        drum(x,y,z-1.3,.51,r,1.56,c,7)
        drum(x,y,z+.25,r,.34,1.85,c,7)
    drum(0,0,6.6,2.6,.33,3,grass,8)
    save('Linden'+str(i))
drum(0,0,0,.39,.34,.18,lead)
drum(0,0,.18,.092,.092,.35,gold)
drum(0,0,.52,.21,.21,.2,light)
drum(0,0,.72,.24,.14,.08,iron)
save('EdgeLamp')

# Surface, paint and optical guidance are separate to preserve the wet shader.
for length in (1800,2500):
    half=length/2
    box(0,0,-.055,length,60,.11,road)
    save('RW'+str(length))
    for k in range(-int((half-138)/50),int((half-138)/50)+1):
        box(k*50,0,.015,26,.76,.024,white)
    for end in (-1,1):
        for side in (-1,1):
            for j in range(6):
                box(end*(half-27),side*(2.9+j*4),.017,34,2.14,.026,white)
            box(end*(half-305),side*11.7,.015,42,5,.02,white)
            for dx in (150,460,620):
                for v in range(3 if dx==150 else 2 if dx==460 else 1):
                    box(end*(half-dx),side*(9.6+v*2.26),.017,21,1.24,.02,white)
        # 36 and 18, drawn along the direction of approach.
        for unit,digit in enumerate('36' if end<0 else '18'):
            for segment in {'3':'abgcd','6':'afgecd','1':'bc','8':'abcdefg'}[digit]:
                u,v={ 'a':(1,0),'b':(.5,1),'c':(-.5,1),'d':(-1,0),'e':(-.5,-1),'f':(.5,-1),'g':(0,0)}[segment]
                box(end*(half-86-u*10),end*((unit-.5)*12+v*4),.018,2 if v==0 else 8.3,10 if v==0 else 2,.026,white)
    save('Mark'+str(length))
    for j in range(-int(half/24)+1,int(half/24)):
        box(j*24,0,.047,.55,.31,.05,light)
    for s in (-1,1):
        for j in range(-9,10): box(s*(half-5),j*3,.065,.51,.46,.09,light)
    save('Beacon'+str(length))
bpy.ops.wm.save_as_mainfile(filepath=str(root/'Blender/Environment/District.blend'),compress=True)
