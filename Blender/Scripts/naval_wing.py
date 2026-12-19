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
        rear=-2.89-.05*(y-4.60)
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
    segment('Carrier wing inner',[2.10,3.38,4.56,4.595],1,3)
    segment('Carrier wing outer',[4.60,5.55,6.585],1,2)
    segment('Carrier wing tip',[6.59,6.681],0,3)
    segment('Droop skin',[2.10,3.38,4.56,5.55,6.585],0,1)
    segment('Aileron skin',[4.60,5.55,6.585],2,3)
    rod('Wing hinge',(-2.89,side*4.60,.281),(-2.98925,side*6.585,.152),.026,'Ink')
    rod('Slat hinge',(.315,side*2.1,.429),(-1.95441,side*6.585,.152),.036,'Ink')
