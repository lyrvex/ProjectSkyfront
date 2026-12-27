# Eye-local centimetres. Pivot positions shared with Cockpit.cpp.
def turned(name,sections,mat,n=24):
    return tube(name,[[(x+rx*cos(t*pi*2/n),y+ry*sin(t*pi*2/n),z) for t in range(n)]
                      for z,x,y,rx,ry in sections],mat)
def lever(name,x,y,z,r,h,mat):
    return turned(name,[(z,x,y,r,r),(z+h,x,y,r,r)],mat,16)
def pipe(name,pts,r,m):
    rings=[]
    for i,p in enumerate(pts):
        tangent=Vector(pts[min(i+1,len(pts)-1)])-Vector(pts[max(0,i-1)])
        q=tangent.to_track_quat('Z','Y')
        rings.append([Vector(p)+q@Vector((r*cos(t*pi/6),r*sin(t*pi/6),0)) for t in range(12)])
    tube(name,rings,m)
for s in (-1,1):
    for k in range(6):
        x=24+k*8
        for j in range(3):
            y=s*(30+j*4)
            lever('Switch well',x,y,-35.7,1.05,.39,'graphite')
            lever('Retaining nut',x,y,-35.33,.79,.38,'alloy')
            lever('Rubber gasket',x,y,-34.96,.56,.27,'rubber')
            if (k+j*2+s)%5==0:
                turned('Rotary skirt',[(-35.25,x,y,1.36,1.36),(-34.8,x,y,1.42,1.42),
                    (-34.53,x,y,1.11,1.11),(-33.24,x,y,.98,.98),(-33.12,x,y,.78,.78)],'rubber')
                pipe('Rotary tick',[(x,y,-33.1),(x+.68,y+.26*s,-33.1)],.108,'ceramic')
                for i in range(-3,4):
                    a=i*.54
                    lever('Engraved scale',x+1.6*sin(a),y+1.6*cos(a),-35.64,.089,.12,'ceramic')
                continue
            if j==1 and k==3:
                for side in (-1,1):
                    pipe('Safety hoop',[(x+dx,y+side*1.25,z) for dx,z in [(-1.5,-35.6),(-1.45,-33.9),
                        (-1.1,-33),(-.66,-32.8),(.66,-32.8),(1.1,-33),(1.45,-33.9),(1.5,-35.6)]],.17,'alloy')
            turned('Toggle stem',[(-34.8,x,y,.26,.26),(-33.4,x-.29,y,.19,.19),(-32.8,x-.42,y,.28,.28)],'alloy',12)
            turned('Toggle cap',[(-33.15,x-.39,y,.32,.32),(-32.5,x-.5,y,.41,.41),(-32.36,x-.53,y,.29,.29)],
                   'guard' if j==1 and k==3 else 'ceramic',14)
    # Continuous sill with recessed clips, paired conduits, folded padding.
    for j in range(3):
        pipe('Conduit',[(13,s*(39.5-j*.6),-27-j),(45,s*(39.7-j*.6),-27-j),
            (54,s*(39.8-j*.6),-26-j),(62,s*40,-24-j),(72,s*42,-23-j)],.39,'rubber')
    for k in range(4):
        x=23+12*k
        for j in (-1,1):lever('Clamp bolt',x+j*1.35,s*40.36,-9.6,.33,1.2,'alloy')
        pipe('Latch bail',[(x-1.6,s*40,-10),(x-1.3,s*39,-8),(x+1.3,s*39,-8),(x+1.6,s*40,-10)],.24,'graphite')
    tube('Quilted armrest',[[(x,s*(42+dy),z) for dy,z in [(0,-10),(-1.6,-11),(-2.2,-13),(-2.5,-19),(-2.1,-23),(-.6,-25),(1,-25),(1,-10)]]
        for x in (11,65)],'graphite',.4)
    for j in range(2):
        pipe('Seam',[(x,s*(39.67-.12*j),-14-j*.38) for x in (12,32,55,64)],.073,'alloy')
    # Curved housings and anti-glare brow.
    y=s*45.4
    for x,w,h,m in [(55,3.98,7.56,'rubber'),(53.93,3.58,7.12,'slate'),(53.46,3.27,6.83,'screen')]:
        pts=[]
        for j in range(40):
            a=j*pi/20
            u=w*math.copysign(abs(cos(a))**.56,cos(a))
            v=h*math.copysign(abs(sin(a))**.73,sin(a))
            pts.append((y+u*cos(.39)+s*v*sin(.39),7.3+v*cos(.39)-s*u*sin(.39)))
        block('Mirror surround',pts,x,x+1.72,m,.11)
    pipe('Mirror support',[(57,43*s,2),(57,41*s,7),(56,42*s,10)],.67,'graphite')
    for j in range(6):
        box('Demist vent',72.25,s*(13.6+2.6*j),-4.9-.017*j*j,1.74,.19,2.1,'rubber',.08)
    for j in range(3):
        y=s*(32.9+j*1.12)
        for k in range(6):box('Intake grille',69.32,y,-29.3-.35*k,.82,.133,.45,'rubber',.04)
    for j in (-1,1):
        for y in (11.4,29.8):screw(70.83,s*y,-19.57+j*6.86)
    for k in range(4):
        y=s*(23.4+k*2.33)
        dial('Reset collar',68.5,y,-41.84,.77,.74,'alloy',20)
        dial('Breaker',67.83,y,-41.84,.57,.99,'rubber',20)
    # Raised ribbed rotary behind the knee.
    encoder(66.55,s*27.3,-45,1.04)
lever('Stick socket',33,0,-71,7.5,4,'rubber')
# Arched throttle pedestal with bevelled slotted rails.
mould('Quadrant',[[(36+u,-23+v,z) for u,v in rounded(length,width,rad)]
    for z,length,width,rad in [(-43,18,4,1.8),(-40.2,22,6.2,2.1),(-37,24.5,7.2,2.4),
    (-35.4,24.3,7.4,2.65),(-34.5,23.5,7.1,2.8),(-34.16,22.5,6.8,2.45)]],'graphite')
for side in (-1,1):
    pipe('Quadrant rim',[(x,-23+side*2.99,z) for x,z in [(24.4,-36),(25,-35.1),(26,-34.32),
         (28,-34.22),(44,-34.22),(46,-34.32),(47,-35.1),(47.6,-36)]],.16,'alloy')
for j in range(11):box('Detent',26+j*2,-20.4,-34.08,.98,.14,.18,'ceramic',0)
for s in (-1,1):box('Throttle track',36,-23+s*1.42,-34.04,1.74,.24,16,'rubber',.1)
def assign(group,previous):
    for ob in scene.objects:
        if ob.name not in previous: ob['pivot']=group
before=set(scene.objects.keys())
lever('Column',33,0,-68,1.26,21,'alloy')
for k in range(6):
    z=-68+1.33*k
    r=6.9-.59*k
    turned('Accordion boot',[(z,33,0,r-.9,r-.9),(z+.54,33,0,r,r),(z+1.38,33,0,r-1.3,r-1.3)],'rubber')
turned('Anatomic grip',[(z,33+dx,y,rx,ry) for z,dx,y,rx,ry in [
    (-51,0,0,2.14,2.05),(-49,0,0,3.3,3.25),(-48,0,0,2.7,2.6),(-46,.27,0,2.18,2.09),
    (-42,.89,.23,2.28,2.33),(-40,1.12,.17,2.42,2.66),(-39,1.25,0,2.9,3.69),
    (-36,1.39,-.44,3.2,4.14),(-34,1.74,-.63,2.79,3.75),(-33,1.69,-.8,1.56,2.48)]],'rubber',36)
for k in range(4):
    dial('Finger pad',36.1,0,-46.5+k*1.85,.94,1.88,'graphite')
for y,z,r,m in [(-2.15,-35.6,1.06,'guard'),(.65,-35.32,1.26,'slate'),(2.07,-37.76,.81,'graphite')]:
    dial('Hat collar',31.65,y,z,r+.23,1.13,'alloy')
    dial('Hat',30.86,y,z,r,.79,m,24)
    if m!='guard':
        for a in (0,pi/2):box('Hat rib',30.44,y,z,r*1.48,.21,.17,'rubber',.054,a)
pipe('Trigger',[(36.1,0,-36),(38.6,0,-37.2),(38.7,0,-40.3),(38,0,-41.7)],.53,'guard')
assign(1,before)
before=set(scene.objects.keys())
for s in (-1,1):
    y=-23+s*1.42
    box('Throttle stem',36,y,-32,1.39,13,2.1,'alloy',.29)
    for offset,r,mat in [(0,2.66,'rubber'),(2.24,2.19,'slate'),(2.61,1.78,'graphite')]:
        tube('Throttle horn',[[(36+r*cos(a),yy,-26+r*sin(a)) for a in (j*pi/18 for j in range(36))]
            for yy in (y+s*offset,y+s*(offset+(2.2 if offset==0 else .44)))],mat,.12)
    for k in range(6):
        box('Grip rib',34.96+.43*k,y+s*1.06,-23.39,1.66,.15,.13,'graphite',.042)
lever('Cutoff',36,-18.54,-26,.72,1.86,'guard')
assign(2,before)
