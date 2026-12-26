#pragma once
namespace SkyfrontSim {
// Fictional Naval E balance parameters, kilograms. Slot order follows Station().
struct Loadout {
    int Mask=63,Fuel=100,Decoys=30,Base=0,Job=-1;
    bool Loaded(int I)const{return (Mask&(1<<I))!=0;}
    int Count()const{int N=0;for(int I=0;I<6;I++)N+=Loaded(I);return N;}
    int Weight()const{
        int Mass=14500+65*Fuel+Decoys;
        for(int I=0;I<6;I++) if(Loaded(I)) Mass+=I<2?85:150;
        return Mass;
    }
    double Agility()const{return 1.+(21800.-Weight())/130000.;}
    bool Valid()const{return Mask>=0 && Mask<=63 && Fuel>=25 && Fuel<=100 && Decoys>=0 && Decoys<=30 &&
        (Base==0 || Base==1) && Job>=-1 && Job<=4 && !(Job==4 && Base!=0);}
};
}
