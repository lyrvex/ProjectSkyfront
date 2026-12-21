"""Foliage and rock library. Blender 5, metres, wind weights in UV4."""
from pathlib import Path
collection_name='Nature'
exec(Path(__file__).with_name('meshkit.py').read_text(encoding='utf8'))
rng.seed(4712)
rand=rng.uniform
def tone(c,k): return tuple(min(1,v*k) for v in c)
def poly(points,c):
    faces.append(list(range(len(verts),len(verts)+len(points))))
    verts.extend(points)
    shades.append(c)
def crown(x,y,z,w,d,h,color,stone=False):
    # Three staggered rings with broken silhouettes and darker undersides.
    n=13 if stone else 7
    offset=rand(0,6)
    prev=None
    for level,(r,t) in enumerate(((.64,-.83),(1.,-.12),(.72,.64))):
        ring=[]
        for i in range(n):
            a=offset+2*pi*(i+.22*level)/n
            radius=r*rand(.81,1.14)
            ring.append(Vector((x+w*cos(a)*radius,y+d*sin(a)*radius,z+h*(t+rand(-.21,.21)))))
        for i in range(n):
            if prev:
                poly([prev[i-1],prev[i],ring[i]],tone(color,rand(.68,1.08)*(.72 if level==1 else 1.)))
                poly([prev[i-1],ring[i],ring[i-1]],tone(color,rand(.73,1.14)))
            else: poly([ring[i],ring[i-1],Vector((x,y,z-h))],tone(color,.57))
        prev=ring
    for i in range(n): poly([ring[i-1],ring[i],Vector((x+w*.21,y,z+h))],tone(color,rand(1.,1.26)))

bark=rgb('594332')
for v,name in enumerate(('Oak','Birch','Beech')):
    trunk=rgb('c5b99d') if v==1 else bark
    drum(0,0,-.52,.43 if v!=1 else .27,.105,9.75,trunk,9)
    for k in range(5):
        a=k*1.257
        beam((0,0,1.45),(cos(a)*.95,sin(a)*.95,-.14),.22,trunk)
    for j in range(18):
        t=j/18
        a=j*2.39+rand(-.16,.16)
        reach=(1.-t**2)*rand(2.4,4.35)*(.66 if v==1 else 1.)
        x,y,z=cos(a)*reach,sin(a)*reach,5.1+7.6*t+rand(-.69,.55)
        arm=(x*.53,y*.53,z-1.6)
        beam((0,0,2.1+t*6.6),arm,.22-.11*t,trunk)
        beam(arm,(x,y,z),.115,trunk)
        tint=tone(rgb(['517037','819442','486b2d'][v]),rand(.68,1.24)*(.8+.42*t))
        width=rand(1.54,2.24)*(.72 if v==1 else 1)
        crown(x,y,z,width,width*.91,1.76,tint)
        for k in range(5):
            angle=rand(0,6.28)
            crown(x+width*cos(angle)*.82,y+width*sin(angle)*.82,z+rand(-.88,.97),
                  width*.46,width*.41,rand(.5,1.13),tone(tint,rand(.91,1.2)))
    save(name)
for v in range(2):
    drum(0,0,-.65,.32,.045,16.,bark,8)
    for j in range(13):
        z=2.7+j*.99
        size=3.25*(1.-j/14.)**.83
        for k in range(8):
            a=k*pi/4+j*2.4+rand(-.21,.21)
            u=Vector((cos(a),sin(a),0))
            b=Vector((-sin(a),cos(a),0))
            p=Vector((0,0,z))
            length=size*rand(.72,1.24)
            tip=p+u*length+Vector((0,0,-.35+v*.45))
            col=tone(rgb(['244a38','315b45'][v]),rand(.74,1.31))
            mid=p+u*length*.4+Vector((0,0,.54))
            for side in (-1,1):
                edge=p+u*length*.58+b*side*size*.35-Vector((0,0,.4))
                poly([p,mid,edge],col)
                poly([mid,tip,edge],tone(col,1.23))
                for f in (.35,.57,.74):
                    rootp=mid.lerp(tip,f)
                    poly([mid,rootp+u*length*.18,rootp+b*side*size*.27-Vector((0,0,.44))],tone(col,rand(.87,1.42)))
    save('Pine'+str(v))
for v in range(3):
    for k in range(12):
        a=k*2.4
        reach=rand(.3,1.54)
        x,y=cos(a)*reach,sin(a)*reach
        z=.45+.94*(1.-reach/1.64)
        beam((0,0,-.12),(x,y,z),.065,bark)
        crown(x,y,z,.71,.64,.76,tone(rgb(['536729','7b813b','496042'][v]),rand(.61,1.29)))
    save('Briar'+str(v))
for v in range(3):
    for j in range(4):
        c=rgb(['787872','70685c','888582'][v])
        scale=1 if not j else rand(.25,.53)
        angle=2.4*j
        reach=1.84 if j else 0
        crown(reach*cos(angle),reach*sin(angle),.25,2.4*scale,1.61*scale,(1.24+.4*v)*scale,c,True)
    save('Rock'+str(v))
for v in range(4):
    wheat=v==3
    for tuft in range(90 if wheat else 77):
        x=rand(-1.97,1.97)
        y=rand(-1.97,1.97) if not wheat else (tuft%12-5.5)*.32
        height=rand(.76,1.03) if wheat else rand(.25,.55)
        base=Vector((x,y,-.061))
        angle=rand(0,math.tau)
        col=rgb(['788939','8b9140','a08b44','d8a842'][v])
        for k in range(2):
            a=angle+k*math.pi*.5
            edge=Vector((cos(a),sin(a),0))*rand(.29,.44)
            lean=Vector((.056,0,height))
            poly([base-edge,base+edge,base+edge+lean,base-edge+lean],tone(col,rand(.71,1.08)))
    save('Wheat' if wheat else 'Grass'+str(v))
bpy.ops.wm.save_as_mainfile(filepath=str(root/'Blender/Environment/Nature.blend'),compress=True)
