"""Bake periodic material data. Run with NumPy and Pillow, outside Unreal."""
from pathlib import Path
import numpy as np
from PIL import Image

out = Path(__file__).resolve().parents[1]/'Builds/Detail'
out.mkdir(parents=True, exist_ok=True)
rng = np.random.default_rng(41127)
size = 4096
axis = np.arange(size,dtype=np.float32)

def field(x,y=None):
    # Periodic cubic interpolation, including the last texel across each seam.
    y = y or x
    a = rng.standard_normal((y,x),dtype=np.float32)
    for count in (x,y):
        u = axis*(count/size)
        i = u.astype(np.int32)
        f = u-i.astype(np.float32)
        f = f*f*(3-2*f)
        a = (a[:,i]*(1-f)+a[:,(i+1)%count]*f).T.copy()
    return a

def pack(name,*channels):
    data = np.stack(channels,axis=-1)
    Image.fromarray(data).save(out/(name+'.png'),compress_level=2)

def channel(a):
    return np.clip(128+(a-a.mean())*(43/a.std()),0,255).astype('uint8')

def relief(a):
    return a+0.65*(np.roll(a,1,axis=0)-np.roll(a,-1,axis=1))

# Grass blades in clumps, uplifted stone bands, sand ripples.
blades = np.zeros((size,size),dtype='f')
for _ in range(12):
    x,y = rng.integers(0,size,(2,80000))
    length = rng.integers(4,29,len(x))
    drift = rng.normal(.16,.42,len(x))
    light = rng.normal(0,1,len(x))
    for i in range(29):
        ix = (x+(drift*i).astype(int))%size
        blades[(y+i)%size,ix] += light*np.maximum(0,1-i/length)
grass = channel(relief(blades)+field(220)*.58+field(49)*.53+field(9)*.32)
ridge = field(14,79)+field(45,180)*.49+field(320)*.28+field(1010)*.15
stone = channel(relief(np.abs(ridge))-.85*np.exp(-np.abs(ridge)*8)+field(1800)*.23)
sand = channel(np.sin(axis[:,None]*(2*np.pi*98/size)+field(15,35)*2+field(80)*.4)
               +field(size)*.88+field(140)*.48)
pack('T_SF_Land4K',grass,stone,sand)

# Aggregate, weathered concrete and machined metal.
chips = field(1410)+field(770)*.62+field(size)*.55
grit = channel(relief(np.tanh(chips*1.9))+field(90)*.52+field(24)*.37)
vein = field(17)+field(65)*.4+field(245)*.17+field(780)*.065
cement = channel(field(130)*.39+field(28)*.34+field(1536)*.6
                 -2.35*np.exp(-np.abs(vein)*40)-np.maximum(0,chips-1.6))
brush = field(25,3510)*.78+field(220,1620)*.52+field(64)*.34
for _ in range(12000):
    x,y = rng.integers(0,size,2)
    u = np.arange(rng.integers(6,140))
    brush[(y+(u*rng.normal(0,.27)).astype(int))%size,(x+u)%size] += rng.normal(0,2.1)
pack('T_SF_Works4K',grit,cement,channel(brush))
