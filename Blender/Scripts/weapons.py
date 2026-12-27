"""Original Skyfront training kit. +X forward, metres."""
from pathlib import Path
collection_name='Weapons'
exec(Path(__file__).with_name('meshkit.py').read_text(encoding='utf8'))
orange=rgb('ff5317')
def shell(x,end,r,t,c):
    loft(*[[(u,rad*cos(i*pi/16),rad*sin(i*pi/16)) for i in range(32)]
            for u,rad in [(x,r),(end,t)]],c)
# Captive training round, blue identification bands and ceramic seeker dome.
paint,steel,blue,lens,dark=map(rgb,'c9ced0 82898c 187fb8 172836 121519'.split())
for x,end,r,t,c in [
    (-1.52,-1.47,.062,.066,iron),(-1.47,-1.38,.066,.071,lead),
    (-1.38,.96,.071,.071,paint),(.96,1.21,.071,.069,lead),
    (1.21,1.31,.069,.061,steel),(1.31,1.39,.061,.047,iron),
    (1.39,1.406,.047,.044,bronze),(1.406,1.43,.044,.036,lens),
    (1.43,1.446,.036,.021,glass),(1.446,1.452,.021,.004,lens),
    (-1.522,-1.521,.052,.052,dark)]:
    shell(x,end,r,t,c)
for x,w,c in [(-1.35,.034,steel),(-1.01,.012,iron),(-.86,.058,blue),
              (-.54,.008,lead),(.22,.012,lead),(.42,.063,blue),(.77,.009,steel),
              (.953,.018,iron),(1.04,.014,steel),(1.17,.012,iron)]:
    shell(x,x+w,.072,.072,c)
for i in range(4):
    rot=Matrix.Rotation(pi*(.25+.5*i),3,'X')
    def plate(points,half,c):
        loft(*[[rot@Vector((x,y,z)) for x,y in points] for z in (-half,half)],c)
    for x,l,r,c in [(-1.46,.414,.226,paint),(.98,.193,.151,steel)]:
        plate([(x,.061),(x+l,.061),(x+l*.42,r),(x+.012,r)],.005,c)
        plate([(x+.014,r-.016),(x+l*.42,r-.016),(x+l*.42,r),(x+.014,r)],.006,lead)
        plate([(x,.068),(x+l,.068),(x+l-.033,.082),(x+.016,.082)],.012,iron)
    for x in (-1.32,-1.22,-1.12):
        plate([(x,.091),(x+.037,.091),(x+.037,.102),(x,.102)],.006,steel)
for side in [-1,1]:
    box(-.14,side*.071,0,1.53,.009,.021,steel)
    for i in range(18):
        box(-.43+i*.012,side*.071,.019,.004,.004,.012+(i%3)*.003,iron)
    box(.618,side*.071,.006,.136,.004,.026,lead)
    for i in range(4):
        box(.568+i*.03,side*.074,.006,.018,.002,.013,white)
box(-.12,0,.071,1.94,.028,.012,paint)
save('Dart')
shell(-2.8,-1.7,.32,.61,iron)
shell(-1.7,1.35,.61,.48,orange)
shell(1.35,2.7,.48,.06,white)
shell(-2.85,-2.81,.24,.25,light)
for side in [-1,1]:
    for a,b,c in [(0,2.9,orange),(2.9,3.55,white),(3.55,4.6,orange),(4.6,4.85,iron)]:
        def wing(t):
            return [(x-.48*t,t*side,z+.07*t) for x,z in [(-.98,-.05),(1.2-.34*t,-.05),
                    (1.2-.34*t,.06),(-.98,.06)]]
        loft(*([wing(a),wing(b)] if side<0 else [wing(b),wing(a)]),c)
    box(-2.08,side*.57,.66,1.04,.105,1.4,orange,-side*24,'X')
    box(-2.08,side*.81,1.19,1.05,.11,.21,white,-side*24,'X')
    box(-1.83,side*4.68,.37,.31,.26,.18,light)
save('Scout')
shell(-.5,0,.008,.5,light)
shell(0,.5,.5,.008,light)
save('Flare')
verts.extend([(0,-.5,-.5),(0,.5,-.5),(0,.5,.5),(0,-.5,.5)])
faces.append([0,1,2,3])
shades.append(white)
save('VapourCard')
for i,name in enumerate(('Dart','Scout','Flare','VapourCard')):
    bpy.data.objects[name].location=(0,i*7,0)
bpy.ops.wm.save_as_mainfile(filepath=str(root/'Blender/Environment/Weapons.blend'))
