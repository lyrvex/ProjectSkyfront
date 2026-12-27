#include "SkyJet.h"
#include "TerrainTiles.h"

// Source samples stay in memory for water and normals. Only active triangles and
// their vertices are uploaded. Shoreline tiles keep their original resolution.
void ASkyJet::StreamGround(bool Initial)
{
    using namespace SkyTiles;
    if(TerrainTiles.Num()!=Count*Count || TerrainSamples.Num()!=Width*Width)return;
    int Budget=Initial?Count*Count:3;
    // Reuse temporary arrays across all changed tiles in this update.
    TArray<int32> Faces,Lookup;
    TArray<FVector> Points,Normals;
    for(int Id=0;Id<Count*Count && Budget;Id++){
        const int Row=Id/Count,Col=Id%Count;
        int& Old=TerrainLevels[Id];
        if(Old<0)continue;
        auto Source=[&](int N){return (Row*Side+N/(Side+1))*Width+Col*Side+N%(Side+1);};
        bool Coast=false;
        if(Initial){
            double MinZ=1.e10,MaxZ=-1.e10;
            for(int K=0;K<(Side+1)*(Side+1);K++){
                const double Z=TerrainSamples[Source(K)].Z;
                MinZ=FMath::Min(MinZ,Z);MaxZ=FMath::Max(MaxZ,Z);
            }
            if(MaxZ<SkyfrontSim::Sea*100.){Old=-1;continue;}
            Coast=MinZ<=SkyfrontSim::Sea*100. || (MinZ<0. && MaxZ>=-.0121*100.);
        }
        const int Stride=Coast?1:desired(Row,Col,East,North,Flight.Height,Old);
        if(Stride==Old)continue;
        Old=Coast?-1:Stride;--Budget;
        Faces.Reset(6*Side*Side);
        Points.Reset((Side+1)*(Side+1));
        Normals.Reset((Side+1)*(Side+1));
        Lookup.Init(-1,(Side+1)*(Side+1));
        auto Vertex=[&](int K){
            int32& Index=Lookup[K];
            if(Index<0){Index=Points.Add(TerrainSamples[Source(K)]);Normals.Add(TerrainNormals[Source(K)]);}
            return Index;
        };
        visit(Stride,[&](int A,int B,int C){
            if(FMath::Max3(TerrainSamples[Source(A)].Z,TerrainSamples[Source(B)].Z,TerrainSamples[Source(C)].Z)<SkyfrontSim::Sea*100.)return;
            Faces.Add(Vertex(A));Faces.Add(Vertex(B));Faces.Add(Vertex(C));
        });
        auto* Patch=TerrainTiles[Id].Get();
        if(!Patch){
            Patch=NewObject<UProceduralMeshComponent>(this);
            Patch->SetAbsolute(true,true,true);
            Patch->SetCollisionEnabled(ECollisionEnabled::NoCollision);
            Patch->SetCastShadow(false);
            Patch->SetMaterial(0,GroundMaterial);
            Patch->RegisterComponent();
            TerrainTiles[Id]=Patch;
        }
        Patch->CreateMeshSection(0,Points,Faces,Normals,TArray<FVector2D>(),TArray<FColor>(),TArray<FProcMeshTangent>(),false);
    }
}