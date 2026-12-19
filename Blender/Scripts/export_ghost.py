import bpy
from pathlib import Path
out=Path(__file__).resolve().parents[2]/"Unreal/Skyfront/Source/Skyfront/Ghost.inl"
with out.open("w") as f:
    print("// Generated from SF22.blend by export_ghost.py",file=f)
    for o in bpy.context.scene.objects:
        if o.type!="MESH": continue
        m=o.data
        m.calc_loop_triangles()
        print("{ static constexpr double Coords[]={",file=f)
        for v in m.vertices:
            x,y,z=o.matrix_world@v.co*100
            print(f"{x:.3f},{y:.3f},{z:.3f},",file=f)
        print("}; static constexpr int32 Faces[]={",file=f)
        for t in m.loop_triangles:
            a,b,c=t.vertices
            print(f"{a},{c},{b},",file=f)
        r,g,b,_=o.active_material.diffuse_color
        print("}; V.Reset(); I.Reset(); I.Append(Faces,UE_ARRAY_COUNT(Faces));",file=f)
        print("for(int32 J=0;J<UE_ARRAY_COUNT(Coords);J+=3) V.Emplace(Coords[J],Coords[J+1],Coords[J+2]);",file=f)
        print(f"Part({r:.3f}f,{g:.3f}f,{b:.3f}f); }}",file=f)
