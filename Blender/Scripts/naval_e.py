"""Original single-seat naval jet. X forward, Y starboard in game, Z up. Metres."""
import bpy,bmesh,math,struct
from math import sin,cos,pi,sqrt
from mathutils import Vector
from pathlib import Path
root=Path(__file__).resolve().parents[2]
bpy.ops.wm.read_factory_settings(use_empty=True)
scene=bpy.context.scene
palette={'Slate':(.265,.316,.366),'Carbon':(.012,.017,.021),'Titanium':(.164,.16,.15),
 'Visor':(.052,.15,.179),'Chalk':(.63,.67,.68),'Ink':(.061,.079,.094),'Amber':(.91,.42,.048),'Oxygen':(.096,.12,.068),'Port':(.5,.015,.008),'Starboard':(.01,.43,.22)}
for mat,rgb in palette.items():
    m=bpy.data.materials.new(mat)
    m.diffuse_color=(*rgb,1)
    m.metallic=.76 if mat=='Titanium' else .14
    m.roughness=.14 if mat=='Visor' else .35 if mat=='Titanium' else .56
    m.use_nodes=True
    p=m.node_tree.nodes.get('Principled BSDF')
    p.inputs['Base Color'].default_value=(*rgb,1)
    p.inputs['Roughness'].default_value=m.roughness
    p.inputs['Metallic'].default_value=m.metallic
    if mat=='Visor':
        p.inputs['Transmission Weight'].default_value=.67
        p.inputs['Coat Weight'].default_value=.55
        p.inputs['IOR'].default_value=1.39
        glass=m.node_tree
        mix=glass.nodes.new('ShaderNodeMixShader')
        clear=glass.nodes.new('ShaderNodeBsdfTransparent')
        clear.inputs[0].default_value=(.82,.908,.975,1)
        mix.inputs[0].default_value=.54
        glass.links.new(p.outputs[0],mix.inputs[1]);glass.links.new(clear.outputs[0],mix.inputs[2])
        glass.links.new(mix.outputs[0],glass.nodes.get('Material Output').inputs[0])
def mesh(name,v,f,mat='Slate',smooth=False,bevel=0):
    m=bpy.data.meshes.new(name)
    m.from_pydata(v,[],f)
    bm=bmesh.new();bm.from_mesh(m)
    bmesh.ops.recalc_face_normals(bm,faces=list(bm.faces))
    if bevel:
        bmesh.ops.bevel(bm,geom=list(bm.edges),offset=bevel,segments=2,affect='EDGES',clamp_overlap=True)
    bm.to_mesh(m);bm.free()
    if smooth:
        for poly in m.polygons:poly.use_smooth=len(poly.vertices)==4
    m.update()
    ob=bpy.data.objects.new(name,m);scene.collection.objects.link(ob)
    m.materials.append(bpy.data.materials[mat])
    return ob
def skin(name,rings,mat='Slate',smooth=True,bevel=0,cap=True):
    n=len(rings[0]);v=sum(rings,[])
    f=[list(range(n)),list(range(len(v)-n,len(v)))] if cap else []
    for k in range(len(rings)-1):
        for i in range(n):
            a=k*n+i;b=k*n+(i+1)%n
            f.append((a,b,b+n,a+n))
    return mesh(name,v,f,mat,smooth,bevel)
def box(name,xyz,size,mat='Slate',angle=(0,0,0),b=.009):
    w,d,h=[a/2 for a in size]
    ob=skin(name,[[(x,y,z) for x,y in [(-w,-d),(w,-d),(w,d),(-w,d)]] for z in (-h,h)],mat,False,min(min(size)*.25,b))
    ob.location=xyz;ob.rotation_euler=angle
    return ob
def rod(name,a,b,r,m='Titanium',n=12,r2=None):
    v=Vector(b)-Vector(a);q=v.to_track_quat('Z','Y')
    return skin(name,[[Vector(p)+q@Vector((w*cos(i*2*pi/n),w*sin(i*2*pi/n),0)) for i in range(n)] for p,w in [(a,r),(b,r2 if r2 else r)]],m)
def loft(name,sections,m='Slate',n=40):
    rings=[]
    for x,y,z,w,h,p in sections:
        def curve(v):return math.copysign(abs(v)**p,v)
        rings.append([(x,y+w*curve(cos(a)),z+h*curve(sin(a))) for a in [i*2*pi/n for i in range(n)]])
    return skin(name,rings,m)
def dorsal(name,stations,mat='Slate'):
    return loft(name,[(x,0,z,w,h,p) for x,w,z,h,p in stations],mat,56)
def hoop(name,pts,r,m='Ink'):
    rings=[]
    for j,p in enumerate(pts):
        tangent=Vector(pts[min(j+1,len(pts)-1)])-Vector(pts[max(0,j-1)])
        q=tangent.to_track_quat('Z','Y')
        rings.append([Vector(p)+q@Vector((r*cos(i*pi/4),r*sin(i*pi/4),0)) for i in range(8)])
    return skin(name,rings,m)
def oval(name,c,size,mat):
    x,y,z=c;l,w,h=size
    return loft(name,[(x+l*cos(i*pi/18),y,z,max(.001,w*sin(i*pi/18)),max(.001,h*sin(i*pi/18)),1) for i in range(19)],mat,24)
# Continuous upper fuselage and ogive. Cross sections turn from circular to a rounded chine.
dorsal('01 | fuselage',[(10.15,.011,.158,.012,1),(10.11,.072,.16,.07,1),(9.99,.127,.175,.13,1),(9.76,.2,.208,.2,1),
 (9.42,.277,.24,.281,1),(9.02,.35,.27,.348,1),(8.56,.412,.298,.408,1),(8.04,.474,.317,.463,1),
 (7.55,.508,.343,.509,.98),(6.93,.544,.36,.549,.94),(6.28,.566,.375,.592,.89),(5.5,.585,.397,.639,.85),
 (4.72,.601,.402,.674,.82),(3.8,.625,.405,.718,.76),(3.12,.665,.383,.796,.74),
 (2.43,.694,.332,.856,.76),(1.6,.735,.29,.88,.79),(.62,.85,.25,.832,.84),
 (-.28,1.035,.229,.722,.8),(-1.6,1.37,.206,.596,.67),(-2.87,1.49,.19,.543,.55),
 (-4.2,1.48,.186,.48,.56),(-5.3,1.35,.17,.398,.58),(-6.19,1.24,.16,.313,.65),(-6.63,.93,.125,.186,.7),(-6.91,.37,.11,.071,.86)])
dorsal('Spine fairing',[(3.93,.51,.857,.34,.91),(3.35,.53,.899,.425,.99),(2.65,.519,.927,.398,1),(1.35,.48,.928,.324,1),(.1,.41,.904,.21,.97),(-1.45,.32,.782,.116,.94),(-3.48,.17,.663,.048,1)])
# Canopy and fixed windscreen
can=[(2.94,.31,1.10,.202),(3.25,.411,1.108,.351),(3.68,.481,1.104,.539),(4.13,.507,1.102,.647),(4.56,.502,1.098,.691),(4.96,.483,1.09,.69),(5.36,.453,1.076,.64),(5.79,.416,1.054,.548),(6.13,.36,1.032,.428),(6.49,.277,1.008,.26),(6.88,.124,.964,.077),(7.02,.03,.941,.019)]
def arc(st,i):
    x,w,z,h=st;t=i*pi/36
    return (x,w*cos(t),z+h*sin(t))
skin('Blown canopy',[[arc(st,i) for i in range(37)] for st in can],'Visor')
for st in (can[1],can[7]):
    hoop('Canopy hoop',[arc(st,i) for i in range(37)],.036,'Slate')
for side in [-1,1]:
    hoop('Canopy seal',[(x,side*w,z) for x,w,z,h in can],.037,'Ink')
    hoop('Canopy sill',[(x,side*w,z-.047) for x,w,z,h in can],.052,'Slate')
dorsal('Cockpit tub',[(x,w*1.03,z-.075,.095,.46) for x,w,z,h in can],'Ink')
box('Seat',(4.036,0,1.29),(.27,.535,.53),'Carbon',(0,-.26,0),.065)
box('Headbox',(3.99,0,1.518),(.256,.376,.236),'Carbon',(0,-.19,0),.047)
for s in [-1,1]:
    rod('Harness',(4.49,.126*s,1.35),(4.57,.194*s,1.12),.029,'Ink')
    oval('Ear cup',(4.48,.152*s,1.463),(.077,.024,.083),'Ink')
    rod('Visor latch',(4.48,.168*s,1.478),(4.595,.138*s,1.512),.017,'Titanium')
    oval('Sleeve',(4.442,s*.24,1.165),(.113,.079,.157),'Oxygen')
    # Right hand on the stick. The left forearm stays along the throttle quadrant.
    y=.041 if s<0 else .282
    x=4.808 if s<0 else 4.691
    z=1.233 if s<0 else 1.16
    elbow=Vector((4.488,s*.226,1.151))
    wrist=Vector((x,s*y,z))
    rod('Folded sleeve',elbow,wrist,.067,'Oxygen',16,.046)
    for k in (.35,.62,.75):
        c=elbow.lerp(wrist,k)
        rod('Crease',c,c+(wrist-elbow)*.053,.071-.021*k,'Oxygen',16,.055-.013*k)
    rod('Cuff',elbow.lerp(wrist,.87),wrist,.051,'Ink',16,.047)
    box('Glove',(x+.043,s*y,z+.007),(.105,.082,.084),'Carbon',(0,-.235,.06*s),.026)
    for i in range(4):
        rod('Finger',(x+.081,s*(y+.027),z+.043-i*.021),(x+.103,s*(y-.025),z+.036-i*.021),.012,'Carbon',9)
    rod('Thumb',(x+.021,s*(y-.039),z+.018),(x+.079,s*(y-.025),z+.062),.018,'Ink')
    rod('Control grip',(x+.073,s*y,1.064),(x+.061,s*y,z+.069),.024,'Carbon')
    box('Red switch',(x+.066,s*y,z+.072),(.031,.024,.014),'Port')
    box('Shoulder panel',(4.413,s*.299,1.209),(.111,.014,.094),'Ink',(0,-.08,0),.005)
    for k in range(3):
        box('Patch stripe',(4.424,s*.308,1.238-.022*k),(.062,.006,.007),'Slate')
    rod('Harness strap',(4.351,s*.136,1.364),(4.604,s*.163,1.265),.037,'Ink',8)
    box('Buckle',(4.552,s*.158,1.288),(.051,.079,.063),'Titanium',(0,.5,0))
    rod('Dark visor rim',(4.442,s*.141,1.525),(4.557,s*.14,1.557),.013,'Carbon')
    rod('Bayonet',(4.497,s*.136,1.453),(4.615,s*.073,1.392),.013,'Ink')
    box('Seat rail',(4.063,s*.237,1.347),(.082,.045,.477),'Ink',(0,-.23,0))
    for k in range(5):
        box('Latch',(4.049+.015*k,s*.262,1.497-.066*k),(.029,.008,.021),'Titanium')
    box('Sill lock',(4.496,s*.465,1.103),(.207,.036,.055),'Ink')
    for j in range(6):
        rod('Fastener',(4.04+.224*j,s*.484,1.059),(4.04+.224*j,s*.508,1.059),.009,'Titanium')
    rod('Seat handle',(4.168,s*.18,1.556),(4.192,s*.18,1.417),.016,'Amber')
for k in range(9):
    t=k/8
    oval('Oxygen hose',(4.676+.066*sin(t*pi),-.159*t,1.36-.245*t),(.033,.033,.033),'Carbon')
oval('Flight suit',(4.43,0,1.189),(.28,.281,.22),'Oxygen')
for k in range(2):
    hoop('Helmet tape',[(4.486+.166*cos(i*pi/20),.034*(-1 if k==1 else 1),1.472+.18*sin(i*pi/20)) for i in range(5,19)],.008,'Slate')
box('Visor mount',(4.619,0,1.563),(.045,.109,.047),'Ink',(0,.65,0))
oval('Helmet',(4.486,0,1.472),(.166,.156,.182),'Chalk')
oval('Visor',(4.591,0,1.485),(.108,.151,.093),'Carbon')
oval('Mask',(4.61,0,1.377),(.08,.091,.073),'Oxygen')
box('Glare shield',(5.407,0,1.136),(.52,.67,.182),'Carbon',(0,.12,0),.064)
box('Head up glass',(5.42,0,1.317),(.018,.3,.279),'Visor',(0,-.3,0))
exec(Path(__file__).with_name('naval_wing.py').read_text())
for s in [-1,1]:
    for j in range(3): box('AOA vane',(8.118-j*.124,s*(.375+j*.017),.563),(.081,.091,.022),'Titanium',(s*.25,.14,0))
    rod('Probe',(6.85,s*.49,.235),(7.01,s*.662,.226),.026,'Titanium',10,.013)
    # S-curved extensions, meeting the wing above the rectangular air ducts
    rings=[]
    for x,w,z in [(6.27,.53,.533),(5.84,.72,.56),(5.15,.952,.581),(4.31,1.29,.606),(3.39,1.596,.606),(2.48,1.782,.594),(1.8,1.88,.59),(.95,1.99,.577),(.13,2.064,.555),(-.8,2.08,.51),(-2.71,1.945,.461),(-4.42,1.72,.347),(-5.84,1.46,.262),(-6.78,1.34,.154)]:
        rings.append([(x,s*(.43+(w-.43)*u),z+h) for u,h in [(0,.154),(.25,.122),(.58,.066),(.9,.021),(.993,.002),(1,-.013),(.986,-.029),(.9,-.055),(.48,-.154),(0,-.166)]])
    skin('Leading edge root extension',rings)
    # Swept rectangular nacelle with recessed inlet and rolled metal lip
    def duct(x,scale=1):
        return [(x+z*.33-.18*(y-1.18),s*(1.18+(y-1.18)*scale),-.015+(z+.015)*scale) for y,z in [(.779,.493),(1.838,.493),(1.896,.455),(1.584,-.541),(1.51,-.563),(.676,-.563),(.63,-.501),(.742,.468)]]
    skin('Duct lip',[duct(1.575),duct(1.62,.978),duct(1.602,.925),duct(1.38,.904)],'Slate',False,0,False)
    skin('Intake throat',[duct(1.381,.904),duct(1.062,.853)],'Carbon')
    shell=[duct(1.575),duct(.95)]
    for x,y,w,h in [(.12,1.11,.61,.562),(-1.51,1.02,.646,.599),(-3.48,.892,.709,.637),(-5.3,.725,.678,.619),(-6.21,.663,.627,.593)]:
        shell.append([(x,s*(y+w*u),.031+h*v) for u,v in [(-.68,.88),(.85,.88),(1,.57),(.89,-.62),(.59,-.84),(-.63,-.94),(-.99,-.48),(-.96,.51)]])
    skin('Intake shoulder',shell,'Slate',True,0,False)
    loft('Engine housing',[(x,s*y,z,w,h,exp) for x,y,z,w,h,exp in [(.78,1.16,.007,.449,.433,.72),(-1.15,.978,.015,.601,.575,.78),(-2.9,.844,.015,.664,.626,.79),(-4.68,.741,.034,.694,.628,.91),(-5.94,.665,.055,.663,.614,.97),(-6.48,.644,.045,.617,.594,1),(-6.84,.631,.042,.599,.58,1)]])
    y=s*.631
    loft('Burner shroud',[(x,y,.042,r,r,1) for x,r in [(-6.72,.581),(-6.85,.583),(-7.12,.547)]],'Titanium')
    for j in range(20):
        rings=[]
        for x,r in [(-7.05,.555),(-7.32,.522),(-7.69,.448)]:
            rings.append([(x,y+(r-h)*cos(t),.042+(r-h)*sin(t)) for du,h in [(-.478,0),(0,-.005),(.478,0),(.478,.029),(-.478,.029)] for t in [(j+du)*pi/10]])
        skin('Nozzle petal',rings,'Titanium',False)
    loft('Reheat duct',[(x,y,.042,r,r,1) for x,r in [(-6.99,.499),(-7.0,.5)]],'Carbon')
    # Variable section lifting surfaces. Cambered leading edge, thin trailing edge.
    def foil(name,stations,vertical=False):
        rings=[]
        for y,z,le,te,h in stations:
            rings.append([(le+(te-le)*u,s*(y+(v*h if vertical else 0)),z+(0 if vertical else v*h)) for u,v in [(0,0),(.013,.39),(.05,.69),(.18,.93),(.34,1),(.54,.84),(.78,.44),(.977,.124),(1,.057),(1,-.057),(.81,-.33),(.53,-.699),(.27,-.82),(.083,-.64),(.017,-.37)]])
        skin(name,rings)
    articulated_wing(s,[(1.36,.457,1.41,-3.74,.178),(1.96,.437,.995,-3.69,.151),(4.56,.284,-.498,-3.53,.095),(6.681,.146,-1.69,-3.446,.066)])
    foil('Stabilator',[(1.03,.169,-4.18,-7.11,.089),(1.771,.126,-4.64,-7.487,.079),(3.36,.04,-6.766,-8.35,.05),(3.575,.035,-7.04,-8.06,.046)])
    foil('Canted fin',[(1.031,.368,-2.723,-6.68,.121),(1.239,.981,-3.259,-6.78,.114),(2.015,3.151,-5.34,-6.99,.068),(2.058,3.27,-5.47,-6.97,.055)],True)
    box('Tip rail',(-2.448,s*6.735,.145),(2.956,.21,.164),'Slate',(0,0,0),.041)
    box('Rail strip',(-2.45,s*6.838,.154),(2.72,.004,.046),'Ink',b=.001)
    box('Navigation lamp',(-1.221,s*6.78,.194),(.24,.1,.093),'Port' if s<0 else 'Starboard',b=.031)
    for k in range(7):
        x=-.66-k*.425
        box('Wing fold knuckle',(x,4.553*s,.284+.1*(1-((x+1.6)/2.3)**2)),(.301,.066,.048),'Slate')
    for y0 in (2.29,3.28,4.28,5.1,6.16):
        oval('Aileron housing' if y0>4.6 else 'Actuator fairing',(-3.072,s*y0,.49-.058*y0),(.458,.071,.087),'Slate')
    for j in range(4):
        box('Fin static wick',(-6.903,s*(1.912-j*.14),2.844-j*.395),(.267,.015,.018),'Titanium')
    for j in range(6):
        box('Vent',(-4.14+j*.13,s*.74,.65+j*.004),(.066,.405,.028),'Ink',(0,-.02,0))
    for j in range(2):
        box('Formation strip',(-5.98, s*(2.008-j*.053),2.906-j*.139),(.865,.028,.067),'Chalk',(-s*.34,0,0))
# Landing gear in the deployed position. Every group is driven by the UE gear actuator.
def wheel(x,y,r,width):
    z=r-1.60
    rings=[]
    for u,h in [(-.5,.62),(-.5,.774),(-.453,.906),(-.364,.983),(-.237,1),(.237,1),(.364,.983),(.453,.906),(.5,.774),(.5,.62)]:
        rings.append([(x+r*h*cos(j*pi/20),y+width*u,z+r*h*sin(j*pi/20)) for j in range(40)])
    skin('Gear tyre',rings,'Carbon')
    rod('Gear rim',(x,y-width*.53,z),(x,y+width*.53,z),r*.605,'Chalk',28)
    for side in (-1,1):
        yy=y+side*width*.535
        rod('Gear hub',(x,yy,z),(x,yy+side*.046,z),r*.209,'Titanium',18)
        for j in range(10):
            a=x+.41*r*cos(j*.2*pi);b=z+.41*r*sin(j*.2*pi)
            rod('Gear vent',(a,yy,b),(a,yy+side*.008,b),r*.075,'Ink',8)
for s in (-1,1):
    wheel(4.93,s*.146,.257,.153)
    wheel(-1.54,s*1.551,.363,.217)
    rod('Gear steering line',(4.936,s*.106,-1.301),(5.12,s*.115,-.607),.011,'Carbon',8)
    rod('Gear scissors',(5.143,s*.07,-.65),(5.32,s*.07,-.857),.026,'Titanium')
    rod('Gear scissors',(5.32,s*.07,-.857),(5.05,s*.07,-1.069),.03,'Chalk')
    rod('Gear hydraulic',(-1.717,s*1.374,-1.24),(-1.33,s*1.103,-.529),.015,'Carbon')
    rod('Gear axle',(-1.54,s*1.42,-1.237),(-1.719,s*1.376,-1.231),.055,'Chalk')
    rod('Gear axle',(-1.33,s*1.105,-.53),(-1.28,s*.983,-.533),.046,'Chalk')
    box('Gear nose door',(4.771,s*.255,-.38),(.812,.031,.389),'Slate',(s*.11,.042,0))
    rod('Gear fork',(4.93,s*.059,-1.34),(5.039,s*.062,-.932),.04,'Chalk')
    rod('Gear leg',(-1.54,s*1.384,-1.25),(-1.127,s*.88,-.309),.092,'Chalk')
    rod('Gear piston',(-1.59,s*1.397,-1.22),(-1.1,s*1.03,-.52),.057)
    rod('Gear link',(-1.54,s*1.54,-1.237),(-1.54,s*1.335,-1.237),.099,'Chalk')
    rod('Gear brace',(-1.4,s*1.31,-.973),(-2.31,s*.92,-.446),.044,'Chalk')
    box('Gear door',(-1.251,s*1.247,-.782),(.56,.027,.701),'Slate',(s*.39,-.18,0))
rod('Gear nose oleo',(5.031,0,-1.016),(5.22,0,-.144),.084,'Chalk')
rod('Gear nose strut',(5.077,0,-.831),(4.19,0,-.118),.053,'Chalk')
rod('Gear launch bar',(4.98,0,-1.09),(5.721,0,-1.407),.037,'Titanium')
rod('Arrestor shank',(-4.866,0,-.396),(-7.726,0,-.412),.043,'Chalk')
rod('Tailhook',(-7.725,0,-.415),(-7.872,0,-.34),.066,'Ink')
bpy.context.view_layer.update()
exec(Path(__file__).with_name('naval_panels.py').read_text())
exec(Path(__file__).with_name('naval_fit.py').read_text())
bpy.context.view_layer.update()
def atlas(o,p):
    x,y,z=p
    row=15-z if o.name.startswith('Canted fin') else 10-z if o.name.startswith(('External tank','Station','01 |','Engine housing','Intake shoulder','Duct lip','Cockpit','Spine')) else abs(y)
    return (x+9)/20,1.-row/20
for ob in scene.objects:
    if ob.active_material.name!='Slate':continue
    uv=ob.data.uv_layers.new(name='Aircraft')
    for loop in ob.data.loops:
        uv.data[loop.index].uv=atlas(ob,ob.matrix_world@ob.data.vertices[loop.vertex_index].co)
texnode=g.nodes.new('ShaderNodeTexImage')
texnode.image=bpy.data.images.load(str(root/'Assets/Materials/NavalPaint.png'))
texnode.image.pack()
texnode.location=(-748,-240)
g.links.new(texnode.outputs['Color'],p.inputs['Base Color'])
bump=g.nodes.new('ShaderNodeBump')
bump.location=(-314,-268)
bump.inputs['Strength'].default_value=.21
bump.inputs['Distance'].default_value=.0014
g.links.new(texnode.outputs['Color'],bump.inputs['Height'])
g.links.new(bump.outputs['Normal'],p.inputs['Normal'])
rough=g.nodes.new('ShaderNodeMapRange')
rough.inputs['To Min'].default_value=.34
rough.inputs['To Max'].default_value=.87
rough.location=(-313,346)
g.links.new(texnode.outputs['Color'],rough.inputs['Value'])
g.links.new(rough.outputs[0],p.inputs['Roughness'])
for screen in bpy.data.screens:
    for area in screen.areas:
        if area.type=='VIEW_3D':
            view=area.spaces.active
            view.shading.color_type='MATERIAL';view.shading.show_cavity=True
            view.region_3d.view_distance=23
            view.region_3d.view_rotation=Vector((-1,1,-.48)).to_track_quat('-Z','Y')
bpy.context.preferences.filepaths.save_version=0
bpy.ops.wm.save_as_mainfile(filepath=str(root/'Blender/Aircraft/Naval_E.blend'),compress=True)
bpy.ops.export_scene.gltf(filepath=str(root/'Assets/Models/Naval_E.glb'),export_format='GLB')
groups={}
for ob in sorted(scene.objects,key=lambda o:o.name):
    key=(3 if ob.name.startswith('Aileron') else 4 if ob.name.startswith('Droop') else 2 if ob.name.startswith(('Stabilator','Tail seam')) else int(ob.name.startswith('Gear')),ob.active_material.name)
    verts,indices=groups.setdefault(key,({},[]))
    m=ob.data
    m.calc_loop_triangles()
    normal_matrix=ob.matrix_world.to_3x3().inverted().transposed()
    for tri in m.loop_triangles:
        face=[]
        for i in tri.loops:
            pos=ob.matrix_world@m.vertices[m.loops[i].vertex_index].co
            normal=(normal_matrix@m.corner_normals[i].vector).normalized()
            pos.y*=-1
            normal.y*=-1
            face.append(tuple(round(k,6) for k in (*(pos*100),*normal,1.-atlas(ob,pos)[1])))
        if len({v[:3] for v in face})==3:
            indices.extend(verts.setdefault(row,len(verts)) for row in face)
with (root/'Unreal/Skyfront/Content/FlightData/NavalPaint.bin').open('wb') as f:
    f.write(struct.pack('<II',0x53464e46,len(groups)))
    for (gear,mat),(verts,indices) in sorted(groups.items()):
        f.write(struct.pack('<4I3f',gear,list(palette).index(mat),len(verts),len(indices),*palette[mat]))
        for v in verts:f.write(struct.pack('<7f',*v))
        f.write(struct.pack('<%di'%len(indices),*indices))
print('AIRFRAME',len(groups),len(scene.objects))
