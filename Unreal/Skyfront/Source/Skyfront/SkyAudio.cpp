#include "SkyJet.h"
#include "Misc/FileHelper.h"
#include "Engine/Engine.h"
#include "GameFramework/GameUserSettings.h"
#include "SkySound.h"
#include "FlightEffects.h"
#include "Camera/CameraComponent.h"
#include "Misc/CommandLine.h"
#include "Sound/SoundWaveProcedural.h"
#include "Components/AudioComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/ConfigCacheIni.h"
#include "HAL/IConsoleManager.h"

struct FSkyAudioState {
    FCriticalSection Guard;
    SkySound::Mix Mix;
    SkySound::Synth Synth;
    TArray<uint8> Radio;
    int32 Cursor=-1;
    bool Started=false;
    int TornParts=0,LastSelection=-1;
};

void ASkyJet::Settings(bool Save)
{
    const TCHAR* Section=TEXT("Skyfront.Options");
    const TCHAR* Keys[]={TEXT("Master"),TEXT("Music"),TEXT("Effects"),TEXT("Mouse"),TEXT("ResolutionScale"),TEXT("DisplayMode")};
    const bool Test=FParse::Param(FCommandLine::Get(),TEXT("SkyMenuTest"));
    if(DisplayModes.IsEmpty()){
        FIntPoint Desktop=GEngine->GetGameUserSettings()->GetDesktopResolution();
        if(Desktop.X<=0 || Desktop.Y<=0) Desktop=FIntPoint(1920,1080);
        for(int Height:{720,1080,1440,2160}){
            const int Width=Height*16/9;
            if(Width<Desktop.X && Height<Desktop.Y) DisplayModes.Emplace(Width,Height);
        }
        DisplayModes.Add(Desktop);
    }
    const bool Benchmark=ImpactTest || FParse::Param(FCommandLine::Get(),TEXT("SkyWeatherTest"));
    if(!Test && !Benchmark){
        if(!Save){
            GConfig->GetInt(Section,TEXT("VisorMode"),VisorMode,GGameUserSettingsIni);
            GConfig->GetInt(Section,TEXT("VisorGain"),VisorGain,GGameUserSettingsIni);
            VisorMode=FMath::Clamp(VisorMode,0,2);
            VisorGain=FMath::Clamp(VisorGain,2,10);
        }
        for(int I=0;I<UE_ARRAY_COUNT(Keys);I++){
            if(Save) GConfig->SetInt(Section,Keys[I],Options[I],GGameUserSettingsIni);
            else GConfig->GetInt(Section,Keys[I],Options[I],GGameUserSettingsIni);
        }
        if(Save) GConfig->Flush(false,GGameUserSettingsIni);
    }
    for(int I=0;I<UE_ARRAY_COUNT(Keys);I++) Options[I]=FMath::Clamp(Options[I],MinSetting(I),MaxSetting(I));
    const TCHAR* ExtraKeys[]={TEXT("VSync"),TEXT("FrameLimit"),TEXT("Precipitation"),TEXT("Jet"),TEXT("Weapons"),TEXT("Comms"),
        TEXT("InvertPitch"),TEXT("Imperial"),TEXT("StickDeadzone"),TEXT("Amber"),TEXT("RadioCaptions"),TEXT("StormOverlay")};
    const int Limits[]={1,3,2,100,100,100,1,1,2,1,1,1};
    if(!Test && !Benchmark){
        for(int I=0;I<12;I++){
            if(!Save) GConfig->GetInt(Section,ExtraKeys[I],Extra[I],GGameUserSettingsIni);
            Extra[I]=FMath::Clamp(Extra[I],0,Limits[I]);
            if(Save) GConfig->SetInt(Section,ExtraKeys[I],Extra[I],GGameUserSettingsIni);
        }
        if(Save) GConfig->Flush(false,GGameUserSettingsIni);
        const TCHAR* DetailKeys[]={TEXT("TerrainRange"),TEXT("Shadows"),TEXT("AA"),TEXT("Shake"),TEXT("GEffects"),TEXT("RollAssist")};
        for(int I=0;I<6;++I){
            if(!Save)GConfig->GetInt(Section,DetailKeys[I],Detail[I],GGameUserSettingsIni);
            Detail[I]=FMath::Clamp(Detail[I],0,I<3?3:1);
            if(Save)GConfig->SetInt(Section,DetailKeys[I],Detail[I],GGameUserSettingsIni);
        }
        if(Save)GConfig->SetBool(Section,TEXT("Hotas"),UseHotas,GGameUserSettingsIni);
        else GConfig->GetBool(Section,TEXT("Hotas"),UseHotas,GGameUserSettingsIni);
        int GainSteps=4;
        if(!Save && GConfig->GetInt(Section,TEXT("Gamepad"),GainSteps,GGameUserSettingsIni))StickGain=GainSteps*.25;
        StickGain=FMath::Clamp(StickGain,.25,2.);
        if(Save)GConfig->SetInt(Section,TEXT("Gamepad"),FMath::RoundToInt(StickGain*4.),GGameUserSettingsIni);
        for(int I=0;I<16;++I){
            const auto BindName=FString::Printf(TEXT("Bind%d"),I);
            if(Save)GConfig->SetString(Section,*BindName,*Controls[I].ToString(),GGameUserSettingsIni);
            else{
                FString Value;
                if(GConfig->GetString(Section,*BindName,Value,GGameUserSettingsIni) && Value.Len()==1 && Value[0]>='A' && Value[0]<='Z' && Value!=TEXT("R") && Value!=TEXT("Y")){
                    FKey Candidate{FName(*Value)};
                    if(Candidate.IsValid())Controls[I]=Candidate;
                }
            }
        }
        if(Save)GConfig->Flush(false,GGameUserSettingsIni);
        if(auto* Range=IConsoleManager::Get().FindConsoleVariable(TEXT("r.ViewDistanceScale")))Range->Set(.5f+.25f*Detail[0],ECVF_SetByGameSetting);
        if(auto* Shadows=IConsoleManager::Get().FindConsoleVariable(TEXT("sg.ShadowQuality")))Shadows->Set(Detail[1],ECVF_SetByGameSetting);
        if(auto* AA=IConsoleManager::Get().FindConsoleVariable(TEXT("sg.AntiAliasingQuality")))AA->Set(Detail[2],ECVF_SetByGameSetting);
        if(auto* CloudSteps=IConsoleManager::Get().FindConsoleVariable(TEXT("r.VolumetricCloud.ViewRaySampleMaxCount")))CloudSteps->Set(64<<Extra[2],ECVF_SetByGameSetting);
        if(auto* Sync=IConsoleManager::Get().FindConsoleVariable(TEXT("r.VSync")))Sync->Set(Extra[0],ECVF_SetByGameSetting);
        if(auto* Cap=IConsoleManager::Get().FindConsoleVariable(TEXT("t.MaxFPS")))Cap->Set(Extra[1]*30.f,ECVF_SetByGameSetting);
    }
    Sensitivity=Options[3]*.01;
    if(Benchmark) return;
    if(!Test || Save){
        const FIntPoint Size=DisplayModes[Options[5]];
        const auto Mode=Size==DisplayModes.Last()?EWindowMode::WindowedFullscreen:EWindowMode::Windowed;
        UGameUserSettings::RequestResolutionChange(Size.X,Size.Y,Mode,false);
    }
    if(auto* CVar=IConsoleManager::Get().FindConsoleVariable(TEXT("r.ScreenPercentage")))
        CVar->Set(float(Options[4]),ECVF_SetByCode);
}

void ASkyJet::StartAudio()
{
    if(FParse::Param(FCommandLine::Get(),TEXT("NoSound"))) return;
    AudioState=MakeShared<FSkyAudioState,ESPMode::ThreadSafe>();
    UpdateAudio();
    FFileHelper::LoadFileToArray(AudioState->Radio,*(FPaths::ProjectContentDir()/TEXT("FlightData/Radio.wav")));
    auto* Wave=NewObject<USoundWaveProcedural>(this);
    Wave->SetSampleRate(SkySound::Rate);
    Wave->NumChannels=2;
    Wave->Duration=INDEFINITELY_LOOPING_DURATION;
    Wave->bLooping=false;
    // The audio thread owns the oscillators and never reads the pawn.
    Wave->OnSoundWaveProceduralUnderflow.BindLambda([State=AudioState](USoundWaveProcedural* Stream,int32 Count){
        SkySound::Mix Snapshot;
        {
            FScopeLock Scope(&State->Guard);
            Snapshot=State->Mix;
            State->Mix.cues=0;
            State->Mix.latch=false;
            State->Mix.blast=false;
            State->Mix.landing=0.;
        }
        TArray<int16,TInlineAllocator<4096>> Samples;
        const int Frames=(Count+1)/2;
        Samples.SetNumUninitialized(Frames*2);
        State->Synth.render(Snapshot,Samples.GetData(),Frames,true);
        if(Snapshot.cues&16)State->Cursor=0;
        // Fixed 48 kHz stereo PCM asset, mixed into the 32 kHz stereo engine stream.
        for(int I=0;State->Cursor>=0 && I<Frames;I++){
            const int Offset=44+4*(State->Cursor*3/2);
            if(Offset+4>State->Radio.Num()){State->Cursor=-1;break;}
            int16 Pair[2];FMemory::Memcpy(Pair,State->Radio.GetData()+Offset,4);
            for(int Channel=0;Channel<2;Channel++){
                auto& Sample=Samples[2*I+Channel];
                Sample=int16(FMath::Clamp(Sample+Pair[Channel]*.84*Snapshot.master*Snapshot.effects*Snapshot.radioLevel,-32767.,32767.));
            }
            ++State->Cursor;
        }
        Stream->QueueAudio(reinterpret_cast<const uint8*>(Samples.GetData()),Samples.Num()*sizeof(int16));
        if(!State->Started){
            State->Started=true;
            UE_LOG(LogTemp,Display,TEXT("SKYAUDIO first buffer %d samples"),Count);
        }
    });
    AudioPlayer=UGameplayStatics::SpawnSound2D(this,Wave,1.f,1.f,0.f,nullptr,false,false);
}

void ASkyJet::UpdateAudio()
{
    if(!AudioState) return;
    FScopeLock Scope(&AudioState->Guard);
    auto& M=AudioState->Mix;
    M.jetLevel=.01*Extra[3];M.weaponLevel=.01*Extra[4];M.radioLevel=.01*Extra[5];
    const int Current=(Screen==Start || Screen==Paused) && !Hangar?Selection:-1;
    if(Current>=0 && AudioState->LastSelection>=0 && Current!=AudioState->LastSelection)M.cues|=SkySound::MenuTick;
    AudioState->LastSelection=Current;
    M.cues|=WeaponCues;
    WeaponCues=0;
    M.master=.01*Options[0]; M.music=.01*Options[1]; M.effects=.01*Options[2];
    M.menu=Screen==Intro || Screen==Start;
    M.paused=Screen==Paused;
    M.inside=Cockpit;
    M.rain=Weather.Rain;
    M.firing=Arms.Firing && !Failed;
    M.shift=1.;M.bearing=0.;
    const FVector Listener=View->GetComponentLocation()*.01;
    const FVector AircraftVelocity(std::cos(Heading)*Flight.Speed,std::sin(Heading)*Flight.Speed,Flight.Climb);
    double Nearest=1500.;
    for(int I=0;I<FArmament::Stations;I++){
        const auto& R=Arms.Shots[I];
        if(R.Life<3.25 || Sortie.type(I)==SkyfrontSim::Loadout::Bomb)continue;
        const FVector Delta=R.Position-Listener;
        if(Delta.Size()>=Nearest)continue;
        Nearest=Delta.Size();
        const double Recede=FVector::DotProduct(R.Direction*R.Speed-AircraftVelocity,Delta.GetSafeNormal());
        M.shift=FlightEffects::doppler(Recede);
        M.bearing=FVector::DotProduct(Delta.GetSafeNormal(),View->GetRightVector());
    }
    const double Delay=Weather.BoltAge()-1.6;
    M.thunder=(Weather.Mode==4 || ((Weather.Mode==6 || Weather.Mode==9) && Weather.Local>.5)) && Delay>0.?std::min(1.,Delay*18.)*std::exp(-Delay):0.;
    M.speed=Failed?0.:std::hypot(Flight.Speed,Flight.Climb);
    M.power=Failed?0.:Systems.Available(Power);
    M.boost=Failed?0.:Flight.Boost;
    M.warning=Failed || Flight.Grounded?0:Flight.Stall?2:(Flight.Height-Ground<65 && Flight.Climb< -6.)?1:0;
    const bool Moving=Wheels.Extension>0. && Wheels.Extension<1.;
    if(M.gear && !Moving) M.latch=true;
    M.gear=Moving;
    const int Torn=Damaged && !Wrecked?Fragments.Num()-LooseStart:0;
    if(Torn>AudioState->TornParts){
        M.latch=true;
        M.landing=.85;
    }
    AudioState->TornParts=Torn;
    if(Wrecked && !M.wreck) M.blast=true;
    M.wreck=Wrecked;
    if(!Failed && !M.rolling && Flight.Grounded && HasFlown)
        M.landing=std::clamp(.3+Flight.TouchdownRate*.13,.3,1.);
    M.rolling=Flight.Grounded;
}

void ASkyJet::EndPlay(const EEndPlayReason::Type Reason)
{
    if(AudioPlayer) AudioPlayer->Stop();
    AudioState.Reset();
    Super::EndPlay(Reason);
}
