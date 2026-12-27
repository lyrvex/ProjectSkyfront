"""Original wrap for the Skyfront training round. X starts at the exhaust."""
from pathlib import Path
from PIL import Image,ImageDraw,ImageFont,ImageChops
from random import Random
rng=Random(72)
im=Image.new('L',(4096,512),222)
d=ImageDraw.Draw(im)
def u(x):return round((x+1.6)*1280)
for x in [-1.34,-1.02,-.87,-.54,-.48,.21,.405,.48,.78,.953,1.04,1.18,1.32]:
    i=u(x)
    d.rectangle((i-3,0,i+4,511),161)
    d.line((i,0,i,511),48,2)
    d.line((i+3,0,i+3,511),253,2)
    for y in range(16,512,32):
        d.ellipse((i+11,y-4,i+19,y+4),112,outline=56)
        d.line((i+13,y+1,i+17,y-1),231)
for side in [-1,1]:
    panel=Image.new('L',(1820,86),218)
    ink=ImageDraw.Draw(panel)
    for x,y,t,size in [(12,5,'SF   /   DART     02',31),(16,47,'INERT     •     TRAINING ROUND',18),
                       (614,15,'LIFT HERE',19),(1070,11,'SKYFRONT    21-07',21),(1070,41,'LOT   SF-128    MOD  2',16),
                       (1620,8,'CAUTION',25),(1620,43,'OPTICS',17)]:
        ink.text((x,y),t,font=ImageFont.load_default(size),fill=42)
    ink.rounded_rectangle((1050,2,1345,78),6,outline=78,width=3)
    ink.polygon([(1530,67),(1569,5),(1608,67)],outline=32,width=5)
    ink.line((1569,26,1569,44),33,6)
    ink.ellipse((1566,50,1572,56),33)
    im.paste(panel if side>0 else panel.transpose(Image.Transpose.FLIP_TOP_BOTTOM),(u(-.75),213+side*128))
for i in range(2500):
    x,y=rng.randrange(4096),rng.randrange(512)
    d.line((x,y,x+rng.randrange(2,27),y),rng.randint(155,245))
for w,h,k in [(55,22,16),(650,370,13),(4096,512,11)]:
    grain=Image.frombytes('L',(w,h),rng.randbytes(w*h)).resize(im.size)
    im=ImageChops.add(im,grain.point(lambda a:int(k*a/255)),offset=-k//2)
Image.merge('RGB',(im,im,im.point(lambda i:min(255,i+3)))).save(Path(__file__).resolve().parents[1]/'Assets/Materials/DartWrap.png')
