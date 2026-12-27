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
// Validate both the registered pivots and the actual optical mesh. The GLB is
// Y-up. X points forward and positive Z is to the pilot's right.
const add=(a,b)=>a.map((v,k)=>v+b[k])
const origin=node=>{
  assert(node && !node.rotation && !node.scale,'unexpected transform')
  const parent=scene.nodes.find(p=>p.children?.includes(scene.nodes.indexOf(node)))
  return add(parent?origin(parent):[0,0,0],node.translation||[0,0,0])
}
const references={
  CanopyFrame:[.59,-.08,0],MainPanel:[.74,-.2,0],
  LeftMFD_Screen:[.71,-.1957,-.2058],RightMFD_Screen:[.71,-.1957,.2058],
  CenterMFD_Screen:[.71,-.3947,0],HUD_CombinerGlass:[.80,.066,0]
}
for(const [name,expected] of Object.entries(references)){
  const actual=origin(named(name))
  assert(actual.every((v,k)=>Math.abs(v-expected[k])<.0001),name+' shifted')
}
const glass=named('F16 HUDImage2.back')
const primitive=scene.meshes[glass.mesh].primitives[0],offset=origin(glass)
const bytes=28+glb.readUInt32LE(12)
function unpack(id){
  const a=scene.accessors[id],v=scene.bufferViews[a.bufferView]
  const at=bytes+(a.byteOffset||0)+v.byteOffset
  if(a.type==='SCALAR'){
    assert([5121,5123,5125].includes(a.componentType))
    const size=a.componentType===5121?1:a.componentType===5123?2:4
    return Array.from({length:a.count},(_,i)=>glb.readUIntLE(at+i*(v.byteStride||size),size))
  }
  assert(a.componentType===5126 && a.type==='VEC3')
  return Array.from({length:a.count},(_,i)=>add(offset,[0,1,2].map(j=>glb.readFloatLE(at+i*(v.byteStride||12)+j*4))))
}
const rays=unpack(primitive.attributes.POSITION).map(([x,y,z])=>[z/x,y/x])
const faces=unpack(primitive.indices)
const area=(a,b,p)=>(b[0]-a[0])*(p[1]-a[1])-(b[1]-a[1])*(p[0]-a[0])
function covered(p){
  for(let i=0;i<faces.length;i+=3){
    const a=rays[faces[i]],b=rays[faces[i+1]],c=rays[faces[i+2]]
    const d=area(a,b,c)
    if(Math.abs(d)<1e-12)continue
    if(area(a,b,p)/d>=-1e-6&&area(b,c,p)/d>=-1e-6&&area(c,a,p)/d>=-1e-6)return true
  }
  return false
}
let opticalSamples=0
for(let u=-16;u<=16;u++)for(let v=-16;v<=16;v++){
  const rise=v*8.85/16,depth=80.1-.1035*rise
  assert(covered([u*10.2/(16*depth),(6.6+rise)/depth]),'outside aperture '+u+' '+v)
  opticalSamples++
}
console.log({anchors:Object.keys(references).length,opticalSamples})
