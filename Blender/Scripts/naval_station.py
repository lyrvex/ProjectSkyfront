"""Single-seat E cockpit, eye-local cm. Keep the legacy station generator reproducible."""
from pathlib import Path
src=Path(__file__).with_name('station.py').read_text()
exec(src.split('# Instrument binnacle')[0].replace('segments=2','segments=4'))
colors.update(graphite=(.049,.057,.062),rubber=(.015,.018,.021),slate=(.085,.102,.107),
              alloy=(.174,.187,.178),ceramic=(.65,.69,.65))
for key,tint in colors.items():bpy.data.materials[key].diffuse_color=(*tint,1)
# Broader banks, side consoles, closed floor. All rebuilt around a lower central instrument stack.
for sign in [-1,1]:
    box('Sidewall',32,sign*51,-35,19,49,144,'slate',1)
    box('Canopy ledge',47,sign*48,-10,15,3.8,120,'rubber',.64)
    box('Sill',46,sign*41.7,-8.1,2.4,.86,118,'alloy',.32)
    box('Seal',46,sign*43.3,-7.95,1.08,.94,118,'graphite',.29)
    for k in range(8):
        box('Sill attachment',14+8*k,sign*41,-9.6,3.5,2,4.6,'graphite',.23)
        box('Catch',14+8*k,sign*41,-8.44,1,.46,2,'alloy',.16)
exec(src[src.index('# Closed footwell'):src.index("        for j in range(3):\n            y=sign*(30+j*4)")]+src[src.index("    box('Pedal',73"):src.index('# Auxiliary fuse strips')])
def stripe(name,x,start,end,d,mat='alloy',depth=.27):
    a,b=start;c,e=end
    return box(name,x,(a+c)*.5,(b+e)*.5,math.hypot(c-a,e-b),d,depth,mat,min(.13,d*.24),math.atan2(e-b,c-a))
def block(name,pts,front,back,m,b=.15):
    return tube(name,[[(x,y,z) for y,z in pts] for x in (front,back)],m,b)
def key(x,y,z,mat='slate',w=1.05):
    box('Keycap',x,y,z,w,1.08,1.3,mat,.158)
    box('Ivory legend',x-.67,y,z,.44,.155,.05,'ceramic',.012)
def encoder(x,y,z,r=1.):
    dial('Recess',x+.6,y,z,r*1.27,.53,'rubber',24)
    dome('Rotary',x,y,z,r,1.69,'alloy')
    for j in range(9):
        t=.23+j*.337
        box('Calibration',x+.26,y+1.49*r*cos(t),z+1.49*r*sin(t),.27,.081,.09,'ceramic',0,t)
def guarded(x,y,z):
    box('Lock plate',x+1.8,y,z,3.7,5.1,3.3,'graphite',.22)
    box('Guard',x,y,z,2.74,4.25,1.15,'caution',.15)
    for k in range(4):box('Hazard',x-.61,y,z-1.6+k*1.01,2.69,.506,.11,'rubber',.022,-.32)
    box('Cap',x-.75,y,z-.13,1.46,2.15,.66,'guard',.23)
# Stepped binnacle with rounded outer shoulders and wraparound sun shields
sil=[(-45,-55),(-43,-24),(-39,-17),(-33,-9),(-30,-6.8),(-22,-5.35),(-11,-4.9),(11,-4.9),(22,-5.35),(30,-6.8),(33,-9),(39,-17),(43,-24),(45,-55)]
block('Pressure bulkhead',sil,75,97,'slate',.56)
block('Instrument subframe',[(y*.99,z-.33) for y,z in sil],74.31,76,'graphite',.34)
for s in (-1,1):
    lip=[(s*y,z) for y,z in [(0,-4.55),(12,-4.55),(22,-4.83),(27,-5.36),(30,-6.27),(32.4,-7.96),(35.5,-11.3),(38,-15.9),(39.7,-20.4)]]
    for a,b in zip(lip,lip[1:]):
        stripe('Sun hood',80,a,b,1.05,'rubber',18)
        stripe('Lip trim',70.97,a,b,.246,'slate',.36)
    for k in range(6):
        box('Caution bezel',72, s*(12.42+2.88*k),-7.9,2.6,1.62,3.5,'rubber',.12)
        box('Light bar',70.13,s*(12.42+2.88*k),-7.9,2.14,.79,.24,'caution' if k==1 else 'slate',.05)
    box('Auxiliary plate',72,s*34.8,-22,5.45,13,5,'rubber',.24)
    for j in range(3):dial('Warning light',69.32,34.8*s,-17.32-1.62*j,.55,.49,['caution','lens','guard'][j])
    guarded(68.51,s*34.8,-25)
    box('Switch mount',70.8,s*29.31,-34.14,12.77,9.96,7,'graphite',.24)
    for k in (-1,1):
        encoder(66.62,s*29.31+k*2.85,-36,1.32)
        key(66.66,s*29.31+k*2.85,-31.2)
# DDI and lower multipurpose display with select buttons on all four sides
for y,z in [(-20.58,-19.57),(20.58,-19.57),(0,-39.47)]:
    for x,w,d,m,b in [(73.71,21.21,2.34,'rubber',.68),(72.82,20.43,1.74,'alloy',.48),
                (72.26,20.08,1.72,'graphite',.39),(71.79,16.98,1.35,'rubber',.36),
                (71.61,15.89,.93,'screen',.23)]:
        box('Display',x,y,z,w,w,d,m,b)
    for a in range(4):
        t=a*pi*.5
        for j in range(-2,3):
            key(70.92,y+9.1*cos(t)-j*2.74*sin(t),z+9.1*sin(t)+j*2.74*cos(t),'alloy',1.25)
        screw(71.11,y+9.16*cos(t)+8.97*sin(t),z+9.16*sin(t)-8.97*cos(t))
    for k in (-1,1):dome('Contrast',70.69,y+7.61*k,z-9.16,.728,1.65,'rubber')
# Up-front control display, lower audio and brightness controls
box('HUD control base',72,0,-6.44,21,4.37,5.2,'rubber',.34)
box('HUD lighting',69.28,0,-6.16,18.55,2.79,.74,'slate',.24)
for s in [-1,1]:encoder(68.07,s*7.26,-6.2,.63)
box('Control head',72,0,-14.56,19.7,12.76,3.9,'graphite',.25)
box('Keypad surround',70.06,0,-14.53,14.89,11.86,1.2,'rubber',.36)
box('UFCD glass',69.53,0,-14.5,14.08,11.07,.42,'screen',.21)
for s in [-1,1]:
    for j in range(4):dome('UFCD rotary',69.03,s*8.46,-10.65-j*2.56,.707,1.74,'slate')
box('Radio',72,0,-24.53,19.7,7.17,4.3,'graphite',.27)
for j in range(5):
    encoder(69.15,-7.33+j*3.67,-23,.766)
    for k in (-1,1):dial('Radio preset',69.66,-7.33+j*3.67+k*.55,-26.1,.284,.58,'ceramic')
for s in [-1,1]:
    for z in (-32.8,-40.86):
        y=s*15.25
        dial('Backup rim',72,y,z,3.79,5.5,'rubber',44)
        dial('Backup ring',69.16,y,z,3.49,.46,'alloy',44)
        dial('Backup face',68.86,y,z,3.236,.25,'screen',44)
        for k in range(32):
            t=k*pi/16
            box('Ticks',68.69,y+2.76*cos(t),z+2.76*sin(t),.51 if k%4==0 else .229,.088,.09,'ceramic',0,t)
        stripe('Needle',68.53,(y,z),(y+1.12*s,z+1.95),.14,'ceramic')
        dial('Needle hub',68.37,y,z,.39,.39,'alloy')
# Open head-up display frame in the forward field of view.
box('HUD projector',87,0,-4.12,19,1.87,13,'rubber',.54)
box('Optics',86,0,-3.12,14,.32,9,'lens',.12)
for s in [-1,1]:
    for x in [80,87]:
        stripe('Combiner arm',x,(s*8.9,-4),(s*11.41,12.92),.69,'graphite',1.07)
        stripe('Combiner bevel',x-.61,(s*8.91,-3.67),(s*11.36,12.88),.17,'alloy')
        dial('Hinge',x-.76,s*11.4,12.79,.516,.74,'alloy')
        screw(x-1.18,s*11.4,12.79)
    box('Cross member',83.43,s*11.43,12.86,.52,.73,7.55,'slate')
    box('HUD hinge',79,s*9.39,-2,1.88,5.75,4.1,'graphite',.25)
    for h in [-3.6,-.46]:screw(76.94,9.39*s,h)
    stripe('Glass edge',86,(s*11.23,12.86),(s*5.87,17.1),.213,'alloy')
stripe('Glass rim',86,(-5.87,17.1),(5.87,17.1),.194,'alloy')
# Main canopy bow with layered rubber seal, metal straps and mirror housings.
def arch(x,w,h,thick,mat):
    rings=[]
    for i in range(105):
        a=(i/104-.5)*3.81
        rings.append([(x+thick*cos(t),(w+thick*sin(t))*sin(a),(h+thick*sin(t))*cos(a)-8) for t in (j*pi/7 for j in range(14))])
    tube('Windscreen',rings,mat)
arch(61,52,40.5,2.57,'rubber')
arch(59.3,52,40.4,2.29,'slate')
arch(58.41,50.26,38.67,.43,'alloy')
arch(58.25,53.79,42.22,.55,'graphite')
for j in range(-14,15):
    t=j*.117
    screw(56.93,52*sin(t),40.4*cos(t)-8)
for s in [-1,1]:
    box('Canopy latch',54,s*45,-6.68,6.49,5.26,8.35,'graphite',.62)
    box('Canopy lock',52,s*43,-4.93,2.12,2.28,8.09,'guard',.51)
box('Mirror shell',55,0,29.56,19.44,4.32,2.82,'graphite',1.03)
box('Centre mirror',53.54,0,29.52,18.71,3.68,.37,'alloy',.16)
# Die-engraved legends. Text is converted to meshes before packing.
def legend(text,x,y,z,size=.51,mat='ceramic'):
    f=bpy.data.curves.new('Legend','FONT')
    f.body=text;f.align_x='CENTER';f.align_y='CENTER';f.size=size*.01;f.resolution_u=2
    o=bpy.data.objects.new('Mark '+text,f)
    scene.collection.objects.link(o)
    # Front towards pilot, letters read from left to right after UE conversion.
    f.materials.append(bpy.data.materials[mat])
    return (o,x,y,z)
labels=[legend('COMM 1       COMM 2       IFF         NAV       DATA',69.71,0,-25,.514),
        legend('HUD      /      SYM',68.81,0,-6.14,.73),legend('MASTER',69.26,-34.8,-21.39,.51),
        legend('CAUTION',69.26,34.8,-21.39,.51)]
for s in [-1,1]:
    for k,t in enumerate(['FUEL','OIL','HYD','GEN','BLEED','APU']):
        labels.append(legend(t,69.96,s*(12.42+2.88*k),-7.9,.452))
    labels.append(legend('BRT       MODE       CONT',71.34,20.58*s,-11.34,.425))
    labels.append(legend('DIM     /     DAY',66.98,29.31*s,-33.16,.513))
bpy.context.view_layer.update()
for side in [-1,1]:
    labels.append(legend('BRT    DDI    OFF',70.1,20.58*side,-28.64,.52))
    labels.append(legend('FIRE EXT',69.19,34.8*side,-15.99,.53))
    labels.append(legend('NIGHT    /    DAY',66.98,29.31*side,-38.92,.48))
    for j in range(4):labels.append(legend(['L','R','GEN','HYD'][j],68.01,side*(23.4+j*2.33),-40.43,.47))
for ob,x,y,z in labels:
    m=bpy.data.meshes.new_from_object(ob.evaluated_get(bpy.context.evaluated_depsgraph_get()))
    for v in m.vertices:v.co=(x*.01,y*.01+v.co.x,z*.01+v.co.y)
    m.flip_normals()
    scene.collection.objects.link(bpy.data.objects.new(ob.name,m))
    bpy.data.objects.remove(ob,do_unlink=True)
bpy.context.view_layer.update()
exec(Path(__file__).with_name('naval_controls.py').read_text())
for ob in scene.objects:
    if ob.name.startswith(('Windscreen','Conduit','Anatomic grip','Mirror surround','Accordion boot','Throttle horn')):
        for face in ob.data.polygons:face.use_smooth=len(face.vertices)==4
exec(Path(__file__).with_name('naval_pack.py').read_text())
exec(Path(__file__).with_name('naval_instruments.py').read_text())
# Mirror Y only for the right-handed Blender view. Unreal uses positive Y on the right.
for o in scene.objects:
    for v in o.data.vertices:v.co.y*=-1
    o.data.flip_normals()
    o.data.update()
for screen in bpy.data.screens:
    for area in screen.areas:
        if area.type=='VIEW_3D':
            view=area.spaces.active
            view.overlay.show_floor=False
            view.overlay.show_axis_x=False;view.overlay.show_axis_y=False
            view.shading.color_type='MATERIAL';view.shading.show_cavity=True
            view.region_3d.view_location=(.69,0,-.139)
            view.region_3d.view_rotation=Vector((1,0,-.18)).to_track_quat('-Z','Y')
            view.region_3d.view_distance=.718
bpy.context.preferences.filepaths.save_version=0
bpy.ops.wm.save_as_mainfile(filepath=str(root/'Blender/Aircraft/Naval_E_Cockpit.blend'),compress=True)
