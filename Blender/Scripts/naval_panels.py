# Project paint and panel engraving to curved skins. Do not scatter over the glazing.
from mathutils.bvhtree import BVHTree
bpy.context.view_layer.update()
def target(prefix):
    v=[];f=[]
    for o in scene.objects:
        if not o.name.startswith(prefix):continue
        n=len(v);v.extend(o.matrix_world@p.co for p in o.data.vertices)
        f.extend([[n+i for i in p.vertices] for p in o.data.polygons])
    return BVHTree.FromPolygons(v,f)
wing=target(('Carrier wing','Droop','Aileron skin','Flap skin'));fin=target(('Canted fin','Rudder skin'));body=target('01 | fuselage');tail=target('Stabilator')
def trace(tree,poly,width=.013,mat='Ink',side=0):
    v=[];f=[]
    for a,b in zip(poly,poly[1:]):
        a,b=Vector(a),Vector(b)
        steps=max(1,math.ceil((a-b).length/.074))
        offset=Vector((a.y-b.y,b.x-a.x)).normalized()*width*.5
        for k in range(steps+1):
            for d in (-offset,offset):
                x,y=a.lerp(b,k/steps)+d
                origin=(x,side*5,y) if side else (x,y,6)
                direction=(0,-side,0) if side else (0,0,-1)
                p,n,_,_=tree.ray_cast(origin,direction)
                if p is None:return
                v.append(p+n*.003)
            if k:
                j=len(v)-4;f.append([j,j+2,j+3,j+1])
    if f:
        o=mesh(('Tail seam' if tree is tail else 'Surface | ')+mat,v,f,mat)
        if tree is wing and min(abs(p.y) for p in v)>4.58 and max(p.x for p in v)<-3.0:o.name='Aileron detail'
        if tree is wing and min(abs(p.y) for p in v)>2.1 and max(abs(p.y) for p in v)<4.59 and all(p.x<-2.57-.125*(abs(p.y)-2.1) for p in v):
            o.name='Flap seam'
        if o.data.polygons[0].normal.dot(Vector(direction))>0:o.data.flip_normals()
def rect(tree,x,y,w,h,side=0):
    a=w*.5;b=h*.5;c=min(.044,a*.42,b*.42)
    trace(tree,[(x+i,y+j) for i,j in [(-a+c,-b),(a-c,-b),(a,-b+c),(a,b-c),(a-c,b),(-a+c,b),(-a,b-c),(-a,-b+c),(-a+c,-b)]],.009,'Ink',side)
# Stencilled section code with custom stroke lettering. Mirrored positions, legible from both sides.
strokes={'0':[[(-.31,-.5),(-.31,.5),(.31,.5),(.31,-.5),(-.31,-.5)]],
'1':[[(-.24,.31),(.06,.5),(.06,-.5)]],
'7':[[(-.33,.5),(.33,.5),(-.19,-.5)]],
'N':[[(-.32,-.5),(-.32,.5),(.32,-.5),(.32,.5)]],
'V':[[(-.34,.5),(0,-.5),(.34,.5)]],
'A':[[(-.34,-.5),(0,.5),(.34,-.5)],[(-.21,-.13),(.21,-.13)]],
'Y':[[(-.34,.5),(0,0),(.34,.5)],[(0,0),(0,-.5)]],
'E':[[[.3,.5],[-.3,.5],[-.3,-.5],[.3,-.5]],[(-.3,0),(.26,0)]]}
def stencil(tree,string,x,z,size,s):
    for i,c in enumerate(string):
        for path in strokes[c]:
            trace(tree,[(x-s*size*((i-(len(string)-1)/2)*.94+u),z+v*size) for u,v in path],size*.134,'Ink',s)
for s in (-1,1):
    for row in [[(-2.49,2.12),(-2.79,4.52)],
                [(-2.82,4.56),(-1.02,4.56)],[(-3.49,3.8),(-2.85,3.8)],
                [(-3.36,5.63),(-3.02,5.63)],[(-2.91,6.24),(-1.86,6.24)],
                [(-1.08,2.01),(-1.75,3.94),(-1.77,4.5)]]:
        trace(wing,[(x,s*y) for x,y in row],.016)
    for x,y,w,h in [(-1.69,2.57,.79,.64),(-2,3.51,.35,.59),(-2.21,5.29,.43,.65),(-1.3,3.42,.25,.35),(-2.64,5.8,.24,.31)]:
        rect(wing,x,y*s,w,h)
    trace(tail,[(-7.12,s*1.77),(-6.48,s*2.83),(-6.71,s*3.18)],.012)
    trace(fin,[(-5.96,.998),(-6.17,2.93)],.022,'Ink',s)
    trace(fin,[(-6.9,3.025),(-5.256,3.025)],.046,'Ink',s)
    trace(fin,[(-5.02,1.73),(-4.627,1.748)],.012,'Ink',s)
    rect(fin,-5.43,1.12,.84,.38,s)
    stencil(fin,'NE',-5.464,2.109,.554,s)
    stencil(fin,'101',-5.46,1.571,.187,s)
    stencil(body,'101',7.427,.377,.246,s)
    for x,z,w,h in [(6.47,.402,.607,.262),(5.62,.414,.429,.238),(4.51,.375,.36,.175),(3.68,.48,.41,.172),(7.996,.356,.24,.209)]:
        rect(body,x,z,w,h,s)
    for x in (8.27,6.924,5.984,3.13):
        trace(body,[(x,.031),(x,.692 if x>8 else .841)],.012,'Ink',s)
    trace(body,[(3.639,.687),(5.226,.651),(6.416,.655),(7.91,.54)],.013,'Ink',s)
    # Keep the texture's lettering clear, including on the curved chine.
    trace(body,[(4.663,.717),(5.087,.717),(5.087,.851),(4.663,.851),
         (4.663,.881),(4.509,.784),(4.663,.687),(4.663,.717)],.019,'Amber',s)
    trace(body,[(4.116,.733),(4.323,.733),(4.213,.91),(4.116,.733)],.026,'Port',s)
    # Low visibility roundel on port wing and small formation lights.
    if s<0:
        trace(wing,[(-1.05+.415*cos(j*pi/24),-3.01+.415*sin(j*pi/24)) for j in range(49)],.059)
        for k in (-1,1):trace(wing,[(-1.05,-3.01+k*.41),(-1.05,-3.01+k*.828)],.196)
        trace(wing,[(-1.05+.31*cos(j*4*pi/5),-3.01+.31*sin(j*4*pi/5)) for j in range(6)],.064)
    else:
        for i,c in enumerate('NAVY'):
            for path in strokes[c]:
                trace(wing,[(-1.353+v*.45,3.14+(i-1.5+u)*.45) for u,v in path],.06)
    rod('Drain mast',(-4.21,s*1.191,-.468),(-4.378,s*1.23,-.596),.031)
    box('LEX fence',(.91,s*1.54,.675),(.709,.033,.183),'Slate',(0,-.04,0))
for i in range(4):
    skin('Dorsal ID blade',[[(x,.112*(i-1.5)+d,z) for x,z in [(6.903,.889),(6.912,.992),(6.986,.99),(7.166,.89)]]
          for d in (-.009,.009)],'Slate',False,.003)
for x,y in [(1.3,0),(-2.544,0)]:
    z=1.225 if x>0 else .719
    box('Aerial',(x,y,z+.082),(.281,.05,.255),'Slate',(0,-.42,0))
# Low-frequency paint variation in the Blender source.
m=bpy.data.materials['Slate'];g=m.node_tree
p=g.nodes.get('Principled BSDF')
noise=g.nodes.new('ShaderNodeTexNoise');noise.inputs['Scale'].default_value=31
noise.inputs['Detail'].default_value=5
tex=g.nodes.new('ShaderNodeTexCoord')
g.links.new(tex.outputs['Generated'],noise.inputs['Vector'])
r=g.nodes.new('ShaderNodeValToRGB')
r.color_ramp.elements[0].color=(.149,.175,.204,1)
r.color_ramp.elements[1].color=(.37,.429,.484,1)
g.links.new(noise.outputs['Fac'],r.inputs[0]);g.links.new(r.outputs[0],p.inputs['Base Color'])
tex.location=(-970,180);noise.location=(-735,180);r.location=(-489,180)
