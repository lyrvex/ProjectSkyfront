"""Paint atlas in physical coordinates. One texel is 4.88 mm on a flat panel."""
from PIL import Image,ImageDraw,ImageFilter,ImageChops,ImageFont
import random,math
from pathlib import Path
rng=random.Random(101)
D=4096
A=Image.new('L',(D,D),149)
d=ImageDraw.Draw(A)
S=D/20
row=0
def pt(x,y):return round((x+9)*S),round((row-y if row else abs(y))*S)
def seam(a,b,w=2,rivet=True):
    x,y=pt(*a);u,v=pt(*b)
    d.line((x,y,u,v),fill=129,width=w+4)
    d.line((x,y+2,u,v+2),fill=183,width=w+1)
    d.line((x,y,u,v),fill=58,width=w)
    if rivet:
        steps=max(1,int(math.hypot(u-x,v-y)/10))
        for k in range(steps):
            i=x+(u-x)*k/steps+(5 if abs(y-v)>abs(x-u) else 0)
            j=y+(v-y)*k/steps+(0 if abs(y-v)>abs(x-u) else 5)
            d.ellipse((i-1,j-1,i+1,j+1),fill=79)
def hatch(x,y,w,h,tone=None):
    i,j=pt(x,y);a=w*S*.5;b=h*S*.5
    for extra,color in [(3,132),(1,194),(0,56)]:
        d.rounded_rectangle((i-a-extra,j-b-extra,i+a+extra,j+b+extra),radius=min(a,b,9),outline=color,width=2,fill=tone if not extra else None)
    if min(a,b)>6:
        for sx in (-1,1):
            for sy in (-1,1):
                u=i+sx*(a-6);v=j+sy*(b-6)
                d.ellipse((u-1.6,v-1.6,u+1.6,v+1.6),fill=66)
def stamp(x,y,text,size=10,color=58):
    i,j=pt(x,y)
    f=ImageFont.load_default(size)
    d.text((i,j),text,fill=color,font=f,anchor="mm")
def streak(x,y,scale):
    i,j=pt(x,y)
    for k in range(18):
        w=rng.uniform(-1,1)
        l=rng.uniform(.17,1)*scale*S
        d.line((i,j+8*w,i-l,j+11*w),rng.randrange(85,139),rng.randint(1,3))
def panel(poly,c):d.polygon([pt(*p) for p in poly],fill=c)
# wing and stabilator
for j in range(16):
    y=1.81+j*.315
    edge=2.08-.57*y;rear=-3.78+.054*y
    panel([(edge,y),(edge-.18,y+.315),(rear,y+.315),(rear,y)],rng.randint(141,157))
for u in (.0,.032,.8):
    seam((.48-u,1.9),(-2.06-u*.58,6.65),2)
for i in [2.05,2.38,2.95,3.8,4.553,4.64,5.63,6.23]:
    edge=2.07-.568*i
    seam((edge-.34,i),(-3.64+.049*i,i),3 if i==4.553 else 1)
    streak(-2.56-.1*(i-2),i,.64)
    stamp(edge-.75,i+.082,'NO STEP',12)
    if i<5.7:hatch(edge-.64,i+.212,.26,.103,rng.randint(126,157))
seam((-2.54,1.78),(-3.012,6.67),3)
for y in [2.3,3.27,4.29,5.1,6.15]:
    hatch(-2.91,y,.469,.129,132)
    seam((-3.14,y),(-3.55,y),1,False)
for y in [2.01,2.47,2.99,3.33]:
    seam((-7.03-.52*(y-1.1),y),(-5.4-1.06*(y-2),y),1)
    stamp(-6.984,y+.1,'NO STEP')
seam((-6.88,1.64),(-7.66,3.37))
for j in range(10):
    x=-5.7+j*.94
    seam((x,.45),(x,1.91),1)
    hatch(x+.36,1.49,.47,.31,143)
    if j<7:stamp(x+.36,1.49,'ACCESS   '+str(24+j))
for y in [.66,.95,1.25,1.76]:seam((-6.39,y),(.83,y),1)
for x in [-5.368,-4.95,-3.3,-1.62,-.52,.38,1.8]:
    hatch(x,1.04,.22,.344,129)
    streak(x,1.04,.57)
# Side projection. Dorsal and ventral maintenance panels.
row=10
for j in range(15):
    x=-6.66+j*.98
    h=.56 if x<1.6 else .82
    if x<3. or x>7.93:seam((x,-.55),(x,h),1)
    if x<2.8:hatch(x+.313,.135,.388,.253,rng.randrange(137,160))
    if j%2==0 and x<3.:
        stamp(x+.313,.131,'PANEL   '+str(310+j),8)
        streak(x,.393,.61)
for z in [-.27,.452,.67]:seam((-6.66,z),(2.47,z),1)
seam((2.47,.67),(7.53,.624),1)
seam((8.265,-.28),(8.265,.87),3)
for x in [7.09,6.5,5.79,4.84,4.25,3.51]:
    hatch(x,.104,.482,.191,146)
stamp(4.851,.784,'RESCUE',12,32)
stamp(4.87,.622,'CANOPY RELEASE',10)
stamp(5.026,.524,'PUSH   TO   OPEN',9)
stamp(3.976,.449,'WARNING',13)
stamp(3.976,.371,'EJECTION SEAT',9)
stamp(6.504,.105,'SERVICE',11)
for x in [-4.93,-3.569,-2.36,-1.,.51]:
    hatch(x,-.069,.625,.245,132)
    for j in range(8):
        i,k=pt(x-.238+j*.068,-.072)
        d.line((i-4,k+12,i+4,k-12),58,5)
    streak(x-.19,-.1,.96)
for j in range(9):seam((-6.75+j*.073,-.5),(-6.75+j*.073,.55),1,False)
# Angled vertical stabilizers
row=15
for z in [.81,1.018,1.382,2.594,3.047]:
    seam((-6.985,z),(-2.414-.944*z,z),2)
seam((-6.01,.578),(-6.17,2.589),2)
seam((-3.63,.65),(-5.934,3.25),1)
for i in range(5):hatch(-6.333,1.167+i*.32,.146,.086,126)
hatch(-5.562,.875,.922,.187,138)
stamp(-5.56,.87,'F/A-18E       166101',13)
stamp(-5.69,2.746,'101',23)
# Freehand edge highlights, grime and primer patches kept in separate length scales.
soft=A.filter(ImageFilter.GaussianBlur(6))
A=Image.blend(A,soft,.22)
for size,amount in [((21,35),.057),((104,139),.041),((123,743),.037),((636,659),.042),((4096,4096),.05)]:
    n=Image.frombytes('L',size,rng.randbytes(size[0]*size[1])).resize((D,D),Image.Resampling.BICUBIC)
    A=ImageChops.add(A,n.point(lambda x:int(128+amount*(x-127))),offset=-128)
A=Image.merge('RGB',(A.point(lambda x:x*.923),A,A.point(lambda x:x*1.065)))
A.save(Path(__file__).resolve().parents[1]/'Assets/Materials/NavalPaint.png',compress_level=2)
