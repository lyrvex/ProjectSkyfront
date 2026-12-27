// Check the local Blender conversion without starting Unreal.
const fs=require('node:fs'),path=require('node:path'),assert=require('node:assert/strict')
const project=path.resolve(__dirname,'..')
const load=file=>fs.readFileSync(path.join(project,file))
const local='Blender/Aircraft/FalconLocal/'
for(const f of ['LICENSE','authors.txt','copyright.txt','Falcon.blend'])assert(load(local+f).length>100)
const glb=load(local+'FlightDeck.glb')
assert.equal(glb.toString('ascii',0,4),'glTF')
assert.equal(glb.readUInt32LE(8),glb.length)
const scene=JSON.parse(glb.toString('utf8',20,20+glb.readUInt32LE(12)))
const named=n=>scene.nodes.find(o=>o.name===n)
const main=named('MainPanel')
for(const n of ['CanopyFrame','MainPanel','LeftMFD_Screen','RightMFD_Screen','CenterMFD_Screen','HUD_CombinerGlass']){
  const node=named(n)
  assert(node,n)
  if(node!==main && n!=='CanopyFrame'){
    assert(main.children.includes(scene.nodes.indexOf(node)),n)
    assert(node.children.length>=5,n)
  }
}
const data=load('Unreal/Skyfront/Saved/Falcon/Station.bin')
assert.equal(data.readUInt32LE(0),0x53463333)
let p=8,triangles=0
const sections=data.readUInt32LE(4)
assert(sections>=9 && sections<=27)
for(let i=0;i<sections;i++){
  assert(data.readUInt32LE(p)<3 && data.readUInt32LE(p+4)<9)
  const verts=data.readUInt32LE(p+20),indices=data.readUInt32LE(p+24)
  assert(verts>=3 && verts<=400000 && indices>=3 && indices<=1500000 && indices%3===0)
  p+=28
  for(let k=0;k<verts*6;k++,p+=4)assert(Number.isFinite(data.readFloatLE(p)))
  for(let k=0;k<indices;k++,p+=4)assert(data.readUInt32LE(p)<verts)
  triangles+=indices/3
}
assert.equal(p,data.length)
const map=load('Unreal/Skyfront/Content/FlightData/Theater.bgra')
assert.equal(map.length,2048*2048*4)
let runways=0,sea=0
for(let i=0;i<map.length;i+=4){
  assert.equal(map[i+3],255)
  if(map[i+1]===254)runways++
  if(map[i]===44 && map[i+1]===30)sea++
}
assert(runways>100 && sea>100000)
console.log({sections,triangles,meshes:scene.meshes.length,runways,sea})
