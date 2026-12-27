"""Seated, equipped pilot in the Naval E. Coordinates in airframe metres."""
def contour(name,sections,mat,n=36,cloth=0.):
    rings=[]
    for j,(z,x,y,d,w) in enumerate(sections):
        ring=[]
        for i in range(n):
            t=2*pi*i/n
            k=1+cloth*(sin(6*t+j*.83)+.57*sin(11*t-j*1.27))
            ring.append((x+d*k*cos(t),y+w*k*sin(t),z))
        rings.append(ring)
    return skin(name,rings,mat)
def strap(name,a,b,w,mat):
    path=[Vector(v) for v in (a,b)]
    return skin(name,[[(x+dx,y+dy,z) for dx,dy in [(-.006,-w),(-.006,w),(.006,w),(.006,-w)]]
        for x,y,z in path],mat,False,.002)
contour('Flight coverall',[(.88,4.35,0,.187,.178),(.986,4.345,0,.151,.164),
    (1.066,4.339,0,.148,.165),(1.142,4.331,0,.172,.181),(1.218,4.319,0,.174,.196),
    (1.272,4.307,0,.154,.212),(1.30,4.305,0,.139,.191),(1.336,4.305,0,.115,.118),
    (1.362,4.318,0,.097,.083)],'Oxygen',40,.022)
contour('Neck seal',[(1.302,4.345,0,.101,.103),(1.349,4.357,0,.099,.098),
    (1.422,4.386,0,.086,.084)],'Carbon')
# Individually fitted shoulders, bent elbows, forearms, gloves and thighs.
for s in (-1,1):
    contour('Sleeve',[(1.01,4.478,s*.247,.041,.045),(1.048,4.463,s*.251,.077,.071),
        (1.085,4.436,s*.25,.085,.075),(1.108,4.43,s*.244,.074,.066),
        (1.123,4.425,s*.246,.081,.079),(1.19,4.378,s*.238,.092,.077),
        (1.255,4.326,s*.208,.096,.086),(1.285,4.313,s*.188,.076,.067),
        (1.308,4.31,s*.175,.052,.045),(1.319,4.31,s*.169,.018,.021)],'Oxygen',24,.037)
    loft('Seated thigh',[(x,s*y,z,w,h,.86) for x,y,z,w,h in [
        (4.27,.109,.89,.091,.108),(4.5,.112,.934,.101,.104),(4.72,.143,.98,.093,.092),
        (4.81,.151,.988,.082,.08),(4.874,.154,.968,.051,.056)]],'Oxygen',24)
    rod('Shin',(4.81,s*.15,.964),(5.10,s*.125,.637),.084,'Oxygen',24,.058)
    loft('Laced boot',[(x,s*.126,z,.063,h,.73) for x,z,h in [(5.024,.62,.053),(5.13,.608,.071),(5.266,.62,.039)]],'Carbon',20)
    start=Vector((4.444,s*.247,1.127))
    end=Vector((4.781,-.033,1.229) if s<0 else (4.685,.275,1.204))
    q=(end-start).to_track_quat('X','Z')
    def arm(u,y,z):return start.lerp(end,u)+q@Vector((0,y,z))
    def sleeve(name,rows,mat):
        skin(name,[[arm(u,w*cos(t*pi/14),h*sin(t*pi/14)) for t in range(28)] for u,w,h in rows],mat)
    sleeve('Gathered forearm',[(u,r,r*.94) for u,r in [(-.08,.044),(.07,.077),(.16,.073),
        (.22,.079),(.27,.066),(.32,.074),(.48,.067),(.66,.059),(.71,.063),(.78,.05),(.86,.053),(.92,.044)]],'Oxygen')
    sleeve('Wrist binding',[(.84,.052,.05),(.88,.054,.052),(.99,.043,.043)],'Ink')
    sleeve('Glove palm',[(.985,.041,.039),(1.09,.044,.049),(1.23,.035,.044),(1.26,.019,.036)],'Carbon')
    for j in range(4):
        h=.031-.02*j
        hoop('Curled finger',[arm(u,s*y,h+dz) for u,y,dz in [(1.17,.029,0),(1.26,.026,0),
            (1.308,.006,-.003),(1.3,-.018,-.005),(1.26,-.026,-.012)]],.0103,'Ink')
    hoop('Thumb',[arm(1.055,-s*.026,.005),arm(1.136,-s*.043,.033),arm(1.235,-s*.019,.041)],.015,'Carbon')
    grip=arm(1.22,0,0)
    rod('Grip',grip-Vector((.025,0,.131)),grip+Vector((0,0,.057)),.021,'Carbon',20)
    rod('Control stem',grip-Vector((.041,0,.244)),grip-Vector((.022,0,.111)),.016,'Titanium',20)
    rod('Grip collar',grip-Vector((.021,0,.107)),grip-Vector((.019,0,.096)),.024,'Ink',20)
    rod('Trim hat',grip+Vector((0,0,.055)),grip+Vector((0,0,.065)),.011,'Titanium',20)
    box('Side console',(4.756,s*.352,1.113),(.72,.131,.071),'Carbon',b=.017)
    for k in range(7):
        x=4.574+k*.068
        rod('Selector',(x,s*.365,1.147),(x,s*.365,1.16),.017,'Ink',16)
        rod('Toggle',(x,s*.365,1.16),(x+.008,s*.365,1.181),.005,'Titanium',12)
    # Flotation collar, harness, edge piping, webbing and metal hardware.
    hoop('Life preserver',[(4.228,s*.12,1.317),(4.329,s*.136,1.326),(4.439,s*.137,1.268),
        (4.491,s*.118,1.173),(4.498,s*.099,1.104)],.048,'Oxygen')
    path=[(4.179,s*.155,1.335),(4.326,s*.158,1.358),(4.454,s*.147,1.302),
          (4.52,s*.125,1.216),(4.548,s*.115,1.15),(4.51,s*.104,1.063)]
    for a,b in zip(path,path[1:]):
        strap('Seat harness',a,b,.027,'Ink')
    for d in (-.023,.023):hoop('Binding',[(x+.006,y+d,z) for x,y,z in path],.002,'Titanium')
    box('Harness clasp',(4.511,s*.132,1.244),(.023,.068,.054),'Titanium',(0,.52,0),.006)
    box('Webbing loop',(4.524,s*.132,1.249),(.011,.042,.026),'Carbon',(0,.52,0),.004)
    box('Arm pocket',(4.377,s*.309,1.193),(.108,.013,.105),'Oxygen',(0,-.52,0),.006)
    rod('Sleeve patch',(4.369,s*.313,1.211),(4.369,s*.321,1.211),.042,'Ink',24)
    for k in range(3):box('Squadron chevron',(4.374,s*.323,1.224-.012*k),(.049-.007*k,.003,.006),'Chalk',(0,-.22,0),.001)
# Sculpted helmet, low cut at the back and an open jaw.
contour('Helmet shell',[(1.365,4.348,0,.079,.094),(1.404,4.38,0,.127,.123),
    (1.442,4.406,0,.156,.141),(1.515,4.404,0,.163,.149),
    (1.556,4.401,0,.156,.143),(1.593,4.395,0,.14,.132),
    (1.627,4.39,0,.107,.099),(1.649,4.389,0,.061,.058),(1.657,4.389,0,.012,.012)],'Chalk',48)
for s in (-1,1):
    rod('Headset seal',(4.38,s*.118,1.45),(4.38,s*.151,1.45),.072,'Carbon',36,.061)
    rod('Visor pivot',(4.397,s*.148,1.488),(4.397,s*.162,1.488),.032,'Titanium',28,.023)
    rod('Pivot screw',(4.397,s*.161,1.488),(4.397,s*.166,1.488),.012,'Carbon',16)
    hoop('Bayonet strap',[(4.39,s*.149,1.438),(4.487,s*.136,1.401),(4.568,s*.072,1.389)],.012,'Ink')
    box('Receiver',(4.443,s*.144,1.416),(.057,.014,.026),'Titanium',(0,.41,0),.004)
    hoop('Reflective band',[(x,s*.053,z) for x,z in [(4.258,1.553),(4.287,1.601),
        (4.334,1.634),(4.39,1.65),(4.46,1.632),(4.51,1.602)]],.009,'Ink')
# Curved dark polycarbonate face shield with an arched brow and nose relief.
def shield(j,t):
    a=j*pi/39
    return (4.405+(.194-.018*t*t)*cos(a),.154*sin(a),
        1.497+.056*t+.018*cos(a)-.011*t*t+.016*math.exp(-40*a*a)*(1-t)*.5)
skin('Sun visor',[[shield(j,t) for j in range(-19,20)] for t in [-1,-.8,-.4,0,.4,.8,1]],'Carbon',True,cap=False)
for t in [-1,1]:hoop('Visor trim',[shield(j,t) for j in range(-19,20)],.005,'Ink')
box('Display mount',(4.54,0,1.575),(.065,.092,.046),'Ink',(0,.5,0),.012)
for i in [-1,1]:box('Release tab',(4.577,i*.032,1.568),(.024,.012,.019),'Titanium',(0,.5,0),.003)
contour('Respirator',[(1.334,4.533,0,.031,.024),(1.36,4.547,0,.066,.059),
    (1.398,4.567,0,.076,.078),(1.426,4.568,0,.071,.068),(1.459,4.572,0,.049,.043),
    (1.486,4.568,0,.026,.014)],'Oxygen',32)
rod('Mask valve',(4.622,0,1.402),(4.653,0,1.399),.032,'Ink',32,.027)
rod('Valve cap',(4.651,0,1.399),(4.656,0,1.399),.021,'Titanium',24)
def hose(t):return Vector((4.592+.101*sin(t*pi),.166*t,1.357-.287*t))
hoop('Breathing hose',[hose(j/32) for j in range(33)],.022,'Carbon')
for j in range(26):
    t=j/26
    rod('Corrugation',hose(t),hose(t+.015),.025,'Ink',16)
