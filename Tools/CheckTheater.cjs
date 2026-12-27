// Validate the on-disk Blender contract and nine map overlays without starting Unreal.
const fs=require('node:fs'),path=require('node:path'),assert=require('node:assert/strict')
const load=ext=>fs.readFileSync(path.join(__dirname,'..','Unreal/Skyfront/Content/FlightData/Theater.'+ext))
const data=load('bin'),count=data.readUInt32LE(0)
assert(count>0 && count<=256)
let offset=4
const bounds=Array.from({length:31},()=>({lo:[Infinity,Infinity,Infinity],hi:[-Infinity,-Infinity,-Infinity]}))
for(let section=0;section<count;section++){
  const id=data.readUInt32LE(offset),size=data.readUInt32LE(offset+4)
  assert(id<31 && size>0 && size<=200000 && size%3===0)
  for(let c=0;c<3;c++){
    const tint=data.readFloatLE(offset+8+4*c)
    assert(tint>=0 && tint<=1)
  }
  offset+=20
  for(let n=0;n<size;n++,offset+=24){
    const vector=Array.from({length:6},(_,i)=>data.readFloatLE(offset+i*4))
    assert(vector.every(Number.isFinite))
    assert(Math.abs(Math.hypot(...vector.slice(3))-1)<.001)
    for(let i=0;i<3;i++){
      bounds[id].lo[i]=Math.min(bounds[id].lo[i],vector[i]*.01)
      bounds[id].hi[i]=Math.max(bounds[id].hi[i],vector[i]*.01)
    }
  }
}
assert.equal(offset,data.length)
for(const [i,b] of bounds.entries()) assert(b.hi.every((x,j)=>x>b.lo[j]),'module '+i)
for(const [i,length] of [2600,1050,1200,900].entries()){
  const b=bounds[i]
  assert(Math.abs(b.hi[0]-b.lo[0]-length)<(i===3?16:.01))
}
// All structural pieces must meet the terrain. The two rotors sit on their masts.
for(const [id,b] of bounds.entries()){
  if(id<17 || id===26 || id===28)continue
  assert(b.lo[2]<.15 && b.lo[2]>-.75,'ground contact '+id)
}
assert(bounds[20].hi[0]<32 && bounds[21].hi[0]<32,'stand spacing')
assert(bounds[20].lo[1]+208>182 && bounds[21].lo[1]+208>182,'apron clearance')
assert(bounds[25].hi[2]>=bounds[26].lo[2] && bounds[26].hi[2]<52,'summit bearing')
assert(bounds[27].hi[2]>=bounds[28].lo[2] && bounds[28].hi[2]<12,'portable antenna')
assert(bounds[4].hi[2]>15 && bounds[23].hi[2]<3,'separate fuel profiles')
const chart=load('bgra')
assert.equal(chart.length,2048*2048*4)
let markers=0
for(const [y,xs] of [[0,[-2700,1200,5100]],[12000,[-17400,1200,20100]],[25200,[-17400,1200,20100]]]){
  for(const x of xs){
    const r=Math.floor((41200-x)*2048/80000),c=Math.floor((y+40000)*2048/80000)
    assert.equal(chart[4*(r*2048+c)+1],254,'runway '+x+' '+y)
    markers++
  }
}
console.log({modules:bounds.length,sections:count,triangles:(data.length-4-20*count)/72,markers})
