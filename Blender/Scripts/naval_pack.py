# Export three articulated groups, each split by surface treatment.
out=root/'Unreal/Skyfront/Content/FlightData/Station.bin'
groups={}
for ob in scene.objects:
    pivot=ob.get('pivot',0)
    key=pivot,list(colors).index(ob.active_material.name)
    verts,idx=groups.setdefault(key,({},[]))
    mesh=ob.data
    mesh.calc_loop_triangles()
    normals=mesh.corner_normals
    for tri in mesh.loop_triangles:
        rows=[]
        for i in reversed(tri.loops):
            pos=mesh.vertices[mesh.loops[i].vertex_index].co*100
            rows.append(tuple(round(a,5) for a in (*pos,*normals[i].vector)))
        if len(set(v[:3] for v in rows))==3:
            idx.extend(verts.setdefault(v,len(verts)) for v in rows)
with out.open('wb') as f:
    f.write(struct.pack('<II',0x53463333,len(groups)))
    for (pivot,slot),(verts,idx) in sorted(groups.items()):
        assert 3<=len(verts)<=400000 and 3<=len(idx)<=1500000
        f.write(struct.pack('<II3fII',pivot,slot,*list(colors.values())[slot],len(verts),len(idx)))
        for v in verts:f.write(struct.pack('<6f',*v))
        f.write(struct.pack('<%di'%len(idx),*idx))
        print('Station',pivot,slot,len(verts),len(idx)//3)
