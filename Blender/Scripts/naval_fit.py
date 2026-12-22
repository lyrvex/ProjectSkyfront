# Carrier fit. A removable centre tank, dry stations, structural fairings and service doors.
def fairing(name,y,pts,t,m='Slate',b=.008):
    return skin(name,[[(x,y+side*t,z) for x,z in pts] for side in (-1,1)],m,False,b)
for s in [-1,1]:
    # The inlet lip and splitter are separate from the fuselage. Give their outer planes hard normals.
    fairing('Splitter',s*.675,[(1.94,.496),(1.54,-.473),(.53,-.512),(.13,.41)],.038)
    for k in range(3):
        rod('Bypass strut',(1.16,.532*s,.278-k*.188),(1.156,.681*s,.265-k*.188),.027,'Ink')
    for j in range(7):
        x=1.054+j*.073
        rod('Boundary vent',(x,s*1.231,.641),(x,s*1.416,.631),.012,'Ink',6)
    # Pylon feet with separate sway braces, lugs and tapered aft fairing.
    for y,x,length,depth in [(2.635,-.736,2.77,.67),(3.86,-1.146,2.43,.563),(5.263,-1.962,1.899,.427)]:
        top=.541-.061*y
        low=top-depth
        # Airfoil cross sections, flared root, narrow shoulders and a recessed lower guide.
        rings=[]
        for t,half,shift in [(0,.068,.015),(.08,.084,.013),(.24,.089,0),(.78,.098,-.021),(.92,.12,-.05),(1.03,.15,-.06)]:
            rings.append([(x+length*((.425+.065*t)*cos(a)+shift-.05*(1-t)),s*y+half*sin(a)*(1+.29*cos(a)),low+t*depth)
                for a in [k*pi/24 for k in range(48)]])
        skin('Station fairing',rings,'Slate')
        loft('Lower shoe',[(x+.035+length*u,s*y,low+.012,w,h,.63)
            for u,w,h in [(-.46,.015,.015),(-.4,.064,.043),(-.3,.082,.051),(.31,.082,.051),(.434,.055,.036),(.47,.018,.013)]],'Titanium',24)
        if y>3:
            loft('Launcher spine',[(x+.035+u,s*y,low-.072,w,h,.65) for u,w,h in [
                (-1.17,.017,.021),(-1.09,.051,.046),(-.85,.069,.061),(.8,.069,.061),
                (1.016,.057,.05),(1.153,.024,.021)]],'Slate',24)
            for side in (-1,1):
                rod('Runner',(x-.99,s*y+side*.029,low-.128),(x+1.052,s*y+side*.029,low-.128),.012,'Ink',12)
        for t in [-1,1]:
            for k in (-1,1):
                u=x+.204*t*length
                rod('Sway brace',(u,s*y,low+.131),(u,s*y+k*.132,low+.009),.021,'Titanium',16,.013)
                rod('Shoe seat',(u,s*y+k*.132,low+.004),(u,s*y+k*.132,low+.019),.025,'Ink',16)
                for dx in [-.059,0,.059]:
                    rod('Pylon stud',(u+dx,s*y+k*.052,low+.174),(u+dx,s*y+k*.099,low+.174),.009,'Titanium',12)
    # Straight facet breaks and swept lips at the leading edge.
    for k in range(4):
        x=-.54-.298*k
        box('Hinge cover',(x,s*(4.474+.013*k),.373-.013*k),(.165,.168,.045),'Titanium',b=.006)
    for j in range(2):
        rod('UHF pin',(-6.51+j*.17,s*2.013,3.126),(-6.836+j*.17,s*2.013,3.126),.028,'Ink')
    # Flared twin housings, with a bright lip on each exhaust petal.
    for j in range(20):
        a=j*pi/10
        rod('Nozzle rib',(-7.064,.631*s+.552*cos(a),.042+.552*sin(a)),(-7.639,.631*s+.463*cos(a),.042+.463*sin(a)),.008,'Titanium',6)
    fairing('Root strake',s*1.409,[(-3.39,.69),(-5.155,1.337),(-5.327,.692),(-4.068,.43)],.043,'Slate',.014)
    for j in range(3):
        box('Inspection plate',(-3.92-.194*j,s*1.411,.687+j*.059),(.128,.102,.049),'Ink',(0,.391,0))
    # Retracted outboard refuelling door and formation lights.
    trace(body,[(4.45,.31),(5.83,.324),(6.474,.241)],.021,'Ink',s)
    trace(body,[(5.73,.576),(6.066,.567)],.046,'Chalk',s)
    for j in range(12):
        t=j/11
        x=3.76+1.898*t
        rod('Canopy bolt',(x,s*(.501-.097*t),1.042),(x,s*(.537-.085*t),1.045),.009,'Titanium',8)
# Dorsal gun fairing. The front rim stays open over a recessed carbon throat.
loft('Gun saddle',[(x,0,z,w,h,1) for x,z,w,h in [
    (7.21,.843,.107,.041),(7.54,.834,.177,.084),(7.94,.828,.15,.099),
    (8.19,.816,.108,.103),(8.27,.815,.096,.097)]],'Titanium',40)
for j in range(32):
    def lip(x,r,k):
        a=k*pi/16
        return (x,r*cos(a),.84+r*sin(a))
    skin('Muzzle rim',[[lip(x,r,k) for x,r in [(8.263,.084),(8.343,.078),(8.343,.063),(8.263,.063)]]
         for k in (j,j+1)],'Titanium',False)
rod('Gun recess',(8.271,0,.84),(8.283,0,.84),.064,'Carbon',40)
for s in [-1,1]:
    for j in range(7):
        x=7.49+j*.074
        box('Gas vent',(x,s*.093,.902-j*.0006),(.036,.073,.012),'Carbon',(s*-.44,0,s*.27),.004)
# Tank radius and vertical position keep the belly clear with weight on wheels.
fairing('Belly rack',0,[(1.63,-.31),(1.521,-.731),(-1.628,-.731),(-1.955,-.326)],.138)
loft('External tank',[(x,0,-.896,w,w,1) for x,w in [(-3.085,.033),(-2.951,.079),(-2.52,.194),(-2.055,.279),(-1.617,.332),(-1.112,.349),(.91,.349),(1.646,.332),(2.106,.274),(2.39,.189),(2.561,.118),(2.637,.028)]],'Slate',48)
for x in (-1.106,.893):
    loft('Tank band',[(x-.021,0,-.896,.353,.353,1),(x+.021,0,-.896,.353,.353,1)],'Titanium',40)
for o in scene.objects:
    if o.name.startswith(('Intake shoulder','Duct lip','Intake throat')):
        for face in o.data.polygons:face.use_smooth=False
    if o.name.startswith(('Canted fin','Rudder skin','Carrier wing','Stabilator','Leading edge root extension')):
        # Mark profile creases at the trailing edge without faceting the wing skin.
        for e in o.data.edges:

            if abs(o.data.vertices[e.vertices[0]].co.x-o.data.vertices[e.vertices[1]].co.x)<.001:
                e.use_edge_sharp=True
