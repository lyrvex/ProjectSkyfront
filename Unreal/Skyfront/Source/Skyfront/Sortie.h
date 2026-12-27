#pragma once
namespace SkyfrontSim {
// Fictional Naval E balance parameters, kilograms. Slot order follows Station().
struct Loadout {
    int Mask=63,Fuel=100,Decoys=30,Base=0,Job=-1;
    enum Kind {Air,Ground,Bomb,Pod,Tank,Kinds};
    int Payload[6]={};
    int Chaff=0;
    int Difficulty=1;
    int Scenario=0;
    int Team=0;
    int type(int i)const{return i<2?Air:Payload[i];}
    int amount(int kind)const{
        int n=0;for(int i=0;i<6;i++)if(Loaded(i) && type(i)==kind)++n;return n;
    }
    void cycle(int i){
        if(!Loaded(i)){Mask|=1<<i;Payload[i]=Air;}
        else if(i<2 || ++Payload[i]>=Kinds){Payload[i]=Air;Mask&=~(1<<i);}
    }
    void preset(int k){
        Mask=k==4?0:k==3?48:k==2?60:k==1?60:63;
        for(int i=2;i<6;i++)Payload[i]=k==1?(i<4?Pod:Bomb):k==2?Ground:k==3?Tank:Air;
    }
    bool Loaded(int I)const{return (Mask&(1<<I))!=0;}
    int Count()const{int N=0;for(int I=0;I<6;I++)N+=Loaded(I);return N;}
    int Weight()const{
        constexpr int Masses[]={150,295,250,195,640};
        int Mass=14500+65*Fuel+Decoys+Chaff;
        for(int I=0;I<6;I++) if(Loaded(I)) Mass+=I<2?85:Masses[type(I)];
        return Mass;
    }
    double Agility()const{return 1.+(21800.-Weight())/130000.;}
    bool Valid()const{
        for(int v:Payload)if(v<0 || v>=Kinds)return false;
        return Chaff>=0 && Chaff<=30 && Difficulty>=0 && Difficulty<=2 && Team>=0 && Team<=1 && Scenario>=0 && Scenario<=3 && Mask>=0 && Mask<=63 && Fuel>=25 && Fuel<=100 && Decoys>=0 && Decoys<=30 &&
        (Base>=0 && Base<=8) && Job>=-1 && Job<=4 && !(Job==4 && Base!=0);}
};
}
