"""Original Skyfront training kit. +X forward, metres."""
from pathlib import Path
collection_name='Weapons'
exec(Path(__file__).with_name('meshkit.py').read_text(encoding='utf8'))
orange=rgb('ff5317')
def shell(x,end,r,t,c):
    loft(*[[(u,rad*cos(i*pi/16),rad*sin(i*pi/16)) for i in range(32)]
            for u,rad in [(x,r),(end,t)]],c)
def fins(x,length,reach,c):
    for i in range(4):
        rot=Matrix.Rotation(pi*.5*i,3,'X')
        loft(*[[rot@Vector((u,v,z)) for u,v in [(x,.08),(x+length,.08),
              (x+length*.36,reach),(x-.05,reach)]] for z in (-.013,.013)],c)
shell(-1.54,-1.41,.09,.121,iron)
shell(-1.41,1.02,.12,.12,white)
shell(1.02,1.35,.12,.083,lead)
shell(1.35,1.49,.083,.045,glass)
shell(1.49,1.52,.045,.009,glass)
for x,c in [(-1.25,lead),(-.83,orange),(.44,orange),(.93,iron)]:
    shell(x,x+.064,.123,.123,c)
fins(-1.43,.57,.38,lead)
fins(.55,.29,.238,white)
box(-.2,0,.131,1.64,.075,.05,iron)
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
for i,name in enumerate(('Dart','Scout','Flare')):
    bpy.data.objects[name].location=(0,i*7,0)
bpy.ops.wm.save_as_mainfile(filepath=str(root/'Blender/Environment/Weapons.blend'))
