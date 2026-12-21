"""Bake packed 4K coverage, shading and ear masks for the Blender tuft meshes."""
from pathlib import Path
from PIL import Image,ImageDraw
import random,math
r=random.Random(437)
im=Image.new('RGB',(4096,4096))
draw=ImageDraw.Draw(im)
for tile in range(16):
    x0=tile%4*1024
    y0=tile//4*1024
    wheat=tile>=8
    for i in range(105 if not wheat else 64):
        x=r.uniform(142,882)
        z=r.uniform(230,855)
        drift=r.uniform(-min(292,x-18),min(292,1005-x))
        color=r.randrange(106,234)
        head=wheat and i%3==0
        if head:
            z=r.uniform(661,832)
            drift*=.39
        width=r.uniform(3,8) if head else r.uniform(5,15)
        def curve(t): return x0+x+drift*t*t,y0+1020-t*z
        for j in range(10):
            t=j*.1
            u,v=curve(t)
            p,q=curve(t+.1)
            a=width*(1-.91*t) if not head else width
            b=max(.3,a-width*.091) if not head else width
            draw.polygon([(u-a,v),(u+a,v),(p+b,q),(p-b,q)],(255,int(color*(.64+.35*t)),0))
        if head:
            u,v=curve(1.)
            for j in range(10):
                dx=j*drift*.019
                for sign in (-1,1):
                    a=u+dx+sign*10
                    b=v-j*11
                    draw.ellipse((a-10,b-13,a+10,b+12),(255,r.randrange(160,252),255))
                    draw.line((a,b,a+sign*16+dx*.6,b-r.uniform(23,52)),(255,235,255),2)
path=Path(__file__).resolve().parents[1]/'Assets/Materials/TuftMasks.png'
im.save(path)
