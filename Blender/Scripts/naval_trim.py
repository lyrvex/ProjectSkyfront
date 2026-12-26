# Moulded parts in eye-local cm. Keep the display planes fixed for projection.
def mould(name,rings,mat):
    ob=tube(name,rings,mat)
    for f in ob.data.polygons:f.use_smooth=len(f.vertices)==4
    return ob

def rounded(w,h,r):
    for i in range(4):
        for j in range(9):
            a=(i+j/8)*pi/2
            yield ((1 if i in (0,3) else -1)*(w/2-r)+r*cos(a),
                   (1 if i<2 else -1)*(h/2-r)+r*sin(a))

plain=box
def box(name,x,y,z,w,h,d,m='graphite',b=.08,a=0):
    if name in ('Switch console','Center pedestal'):
        rings=[]
        for t,k,dx in [(0,.69,4),(.05,.81,4),(.49,.86,2),(.79,1,0),(.93,1,0),(.98,.96,0),(1,.88,0)]:
            rings.append([(x+dx+u,y+v,z+h*(t-.5)) for u,v in rounded(d*k,w*k,3.8)])
        return mould(name,rings,m)
    if name in ('Key row','Switch bezel'):
        return mould(name,[[(x+u,y+v,z+t*h) for u,v in rounded(d*k,w*k,1.1)]
            for t,k in [(-.5,.96),(-.32,1),(.26,1),(.5,.94)]],m)
    if name in ('Canopy latch','Canopy lock','Sill attachment','Control head','Auxiliary plate','Display',
                'Radio unit','Radio','Switch mount','HUD control base','Keypad surround','HUD hinge','Lock plate'):
        r=min(w,h)*(.105 if name=='Display' else .23)
        edge=min(r*.37,d*.33)
        return mould(name,[[(x-d/2+t,y+u,z+v) for u,v in rounded(w-2*e,h-2*e,r-e)]
            for t,e in [(0,edge),(.14*edge,.5*edge),(.5*edge,.14*edge),(edge,0),(d-edge,0),(d,.8*edge)]],m)
    return plain(name,x,y,z,w,h,d,m,b,a)

# Continuous rolled coaming, curved in plan and elevation.
def coaming():
    for layer,r,mat in [(0,1.02,'rubber'),(-.83,.21,'alloy')]:
        rings=[]
        for i in range(-60,61):
            t=i*pi/120
            y=40*sin(t)
            z=-4.53-16*(1-cos(t))**2.5
            x=68.7+4.7*sin(t)**2+layer
            a=math.atan2(-40*max(0,1-cos(t))**1.5*sin(t),40*cos(t))
            rings.append([(x+u,y-v*sin(a),z+v*cos(a)) for u,v in
                ([(0,-.55),(-.58,-.38),(-.81,.06),(-.59,.48),(-.16,.65),(2,.68),(18,-.34),(18,-1.6),(2,-.68)]
                 if not layer else [(r*cos(j*pi/8),r*sin(j*pi/8)-.19) for j in range(16)])])
        mould('Rolled glare shield',rings,mat)
coaming()
for side in [-1,1]:
    for j in range(7):
        x=20+j*8
        mould('Panel seam', [[(x+u,side*34+v,z) for u,v in rounded(.32,14,.14)] for z in (-36.4,-35.92)],'alloy')
    for j in range(8):
        y=side*(24.5+j*.94)
        plain('Cooling fin',69.7,y,-41.24,.42,3.1,2.1,'rubber',.18,.16*side)
    for k in range(3):
        pts=[(x,side*y,z) for x,y,z in [(23,23,-59),(36,23,-53),(53,22,-49),(64,20,-45),(69,18,-41)]]
        mould('Loom',[[(x,y+(.37*cos(t)+k*.86)*side,z+.37*sin(t)) for t in (j*pi/8 for j in range(16))] for x,y,z in pts],'rubber')
