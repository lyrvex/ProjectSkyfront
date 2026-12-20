# Closed matching airfoil segments. Both hinge lines are straight in plan
# and follow the wing dihedral. Dimensions in metres, neutral position.
def articulated_wing(side,stations):
    upper=[(0,0),(.013,.39),(.05,.69),(.18,.93),(.34,1),(.54,.84),(.78,.44),(.977,.124),(1,.057)]
    lower=[(0,0),(.017,-.37),(.083,-.64),(.27,-.82),(.53,-.699),(.81,-.33),(1,-.057)]
    def sample(rows,t):
        for a,b in zip(rows,rows[1:]):
            if t<=b[0]+1e-8:
                return [u+(v-u)*(t-a[0])/(b[0]-a[0]) for u,v in zip(a,b)]
        raise ValueError(t)
    def ring(y,start,end):
        _,z,le,te,h=sample(stations,y)
        front=.315-.506*(y-2.10)
        rear=-2.57-.125*(y-2.10) if y<4.60 else -2.89-.05*(y-4.60)
        xs=[le,front,rear,te]
        a=xs[start]-(.005 if start else 0)
        b=xs[end]+(.005 if end!=3 else 0)
        contour=[]
        for curve,indices in ((upper,range(13)),(lower,range(12,-1,-1))):
            for i in indices:
                if i==0 and start==0 and curve is lower:continue
                x=a+(b-a)*(.5-.5*cos(i*pi/12))
                v=sample(curve,(le-x)/(le-te))[1]
                contour.append((x,side*y,z+h*v))
        return contour
    def segment(name,ys,a,b):
        ob=skin(name,[ring(y,a,b) for y in ys])
        for edge in ob.data.edges:
            u,v=[ob.data.vertices[i].co for i in edge.vertices]
            if abs(u.x-v.x)<.001 and abs(u.y-v.y)<.001:edge.use_edge_sharp=True
    segment('Carrier wing root',[1.36,1.96,2.095],0,3)
    segment('Carrier wing inner',[2.10,3.38,4.56,4.595],1,2)
    segment('Flap skin',[2.10,3.38,4.56,4.595],2,3)
    rod('Inner hinge',(-2.57,side*2.1,.429),(-2.882,side*4.595,.282),.032,'Ink')
    segment('Carrier wing outer',[4.60,5.55,6.585],1,2)
    segment('Carrier wing tip',[6.59,6.681],0,3)
    segment('Droop skin',[2.10,3.38,4.56,5.55,6.585],0,1)
    segment('Aileron skin',[4.60,5.55,6.585],2,3)
    rod('Wing hinge',(-2.89,side*4.60,.281),(-2.98925,side*6.585,.152),.026,'Ink')
    rod('Slat hinge',(.315,side*2.1,.429),(-1.95441,side*6.585,.152),.036,'Ink')

def articulated_fin(side):
    # Straight swept hinge on the canted web, fixed root and tip.
    stations=[(1.031,.368,-2.723,-6.68,.121),(1.239,.981,-3.259,-6.78,.114),
              (2.015,3.151,-5.34,-6.99,.068),(2.058,3.27,-5.47,-6.97,.055)]
    def section(z,part):
        for a,b in zip(stations,stations[1:]):
            if z<=b[1]:
                y,_,le,te,h=[u+(v-u)*(z-a[1])/(b[1]-a[1]) for u,v in zip(a,b)]
                break
        pivot=-6.03-.11*(z-.981)
        start=pivot-.006 if part=='aft' else le
        end=pivot+.006 if part=='front' else te
        ring=[]
        for sign,steps in [(1,range(17)),(-1,range(16,-1,-1))]:
            for i in steps:
                if i==0 and sign<0 and start==le:continue
                x=start+(end-start)*(.5-.5*cos(i*pi/16))
                t=max(0.,min(1.,(le-x)/(le-te)))
                width=h*(2.6*sqrt(t)*(1-t)**1.17+.05*t)
                ring.append((x,side*(y+sign*width),z))
        return ring
    for name,part,zs in [('Canted fin base','whole',[.368,.975]),
                         ('Canted fin','front',[.981,1.96,2.95]),
                         ('Rudder skin','aft',[.981,1.96,2.95]),
                         ('Canted fin tip','whole',[2.956,3.151,3.27])]:
        skin(name,[section(z,part) for z in zs])
    rod('Vertical hinge',(-6.03,side*1.239,.981),(-6.247,side*1.943,2.95),.024,'Ink')
