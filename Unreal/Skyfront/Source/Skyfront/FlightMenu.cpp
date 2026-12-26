#include "SkyJet.h"
#include "MenuArt.h"
#include "MenuLayout.h"
#include "Camera/CameraComponent.h"
#include "Engine/Canvas.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/KismetSystemLibrary.h"
#include "UnrealClient.h"

namespace {
constexpr float IntroLength=5.f;
}

bool ASkyJet::HandleMenu(APlayerController* PC,float Dt)
{
    using namespace SkyMenu;
    const bool Test=FParse::Param(FCommandLine::Get(),TEXT("SkyMenuTest"));
    auto Press=[this,PC,Test](FKey K){return !ImpactTest && !Test && PC->WasInputKeyJustPressed(K);};
    if(Test){
        ++MenuFrame;
        const TCHAR* Shot=nullptr;
        switch(MenuFrame){
        case 165: Shot=TEXT("Intro"); break;
        case 350: Shot=TEXT("Start"); break;
        case 400: Shot=TEXT("Controls"); break;
        case 461: Shot=TEXT("Settings"); break;
        case 490: Shot=TEXT("Flight"); break;
        case 550: Shot=TEXT("Pause"); break;
        case 620: Shot=TEXT("Resume"); break;
        case 650: Shot=TEXT("Practice"); break;
        case 680: Shot=TEXT("Approach000"); break;
        case 730: Shot=TEXT("Approach180"); break;
        case 780: Shot=TEXT("RunwayReset"); break;
        case 800: FPlatformMisc::RequestExit(false); break;
        }
        if(Shot) FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(
            FPaths::ProjectDir()/TEXT("../../Builds/Menu")/(FString(Shot)+TEXT(".png"))),false,false);
        Dt=1.f/60;
    }
    const bool Escape=Press(EKeys::Escape) || MenuFrame==420 || MenuFrame==470 || MenuFrame==520 || MenuFrame==580 ||
        MenuFrame==635 || MenuFrame==690 || MenuFrame==740;
    const bool Click=Press(EKeys::LeftMouseButton);
    const bool Accept=Press(EKeys::Enter) || Press(EKeys::SpaceBar) || MenuFrame==370 || MenuFrame==440 || MenuFrame==480 ||
        MenuFrame==660 || MenuFrame==710 || MenuFrame==760;
    const bool Cycle=Press(EKeys::M) || MenuFrame==640 || MenuFrame==700 || MenuFrame==750;
    auto Cursor=[PC](bool Show){
        PC->bShowMouseCursor=Show;
        if(Show) PC->SetInputMode(FInputModeGameAndUI().SetHideCursorDuringCapture(false).SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock));
        else PC->SetInputMode(FInputModeGameOnly());
    };
    if(Screen==Flying){
        if(!Escape) return false;
        Screen=Paused;
        SelectedMode=ActiveMode;
        Selection=0;
        Cursor(true);
        return true;
    }
    if(!MenuInitialized){Cursor(true);MenuInitialized=true;}
    const bool Pause=Screen==Paused;
    const bool Home=!Help && !OptionsOpen;
    const int Count=OptionsOpen?6:Help?1:(Pause?5:4);
    int W=0,H=0;
    PC->GetViewportSize(W,H);
    const float S=FlightUI::Scale(W,H);
    float X=0,Y=0;
    int Hover=-1;
    float Pointer=0;
    const bool Held=!Test && PC->IsInputKeyDown(EKeys::LeftMouseButton);
    if(!Held || Escape){DragSetting=-1;MenuOrbit=false;}
    if(Screen!=Intro && !Test && PC->GetMousePosition(X,Y)){
        X/=S; Y/=S;
        Pointer=X-OptionRow(W/S,H/S,0).X;
        Hover=HoverAt(W/S,H/S,X,Y,OptionsOpen,Help,Pause);
        if(Home && !Pause){
            const bool Stage=Y>90 && Y<H/S-184;
            if(Click && Held && Stage) MenuOrbit=true;
            if(MenuOrbit && Held && LastX>=0 && !Click){
                MenuYaw=FMath::UnwindDegrees(MenuYaw+(X-LastX)*.3f);
                MenuHeight=FMath::Clamp(MenuHeight+(Y-LastY)*2.f,105.f,980.f);
                Hover=-1;
            }
            if(Stage){
                const int Wheel=int(Press(EKeys::MouseScrollUp))-int(Press(EKeys::MouseScrollDown));
                MenuFov=FMath::Clamp(MenuFov-Wheel*3.f,30.f,69.f);
                if(Press(EKeys::MiddleMouseButton)){MenuYaw=0;MenuHeight=235;MenuFov=54;}
            }
        }
        if(DragSetting>=0) Hover=DragSetting;
        if(Hover>=0 && (Click || (LastX>=0 && (X!=LastX || Y!=LastY)))) Selection=Hover;
        LastX=X; LastY=Y;
    }
    if(Home && Screen!=Intro && !MenuOrbit && !Escape &&
       (Cycle || (Click && LastX>=0 && ModeButton(H/S).Has(X,Y)))){
        SelectedMode=SkyfrontSim::NextMode(SelectedMode);
        Selection=Pause?3:0;
        return true;
    }
    if(!Pause){
        MenuTime+=FMath::Min(Dt,.1f);
        const float T=FMath::Clamp(MenuTime/IntroLength,0.f,1.f);
        const double Ease=T*T*(3.-2.*T);
        const double Drift=FMath::Sin(FMath::Max(0.f,MenuTime-IntroLength)*.12f);
        const double Angle=FMath::DegreesToRadians(-139.+84.*Ease+MenuYaw+1.4*Drift);
        const double Range=1670.+710.*Ease+24.*Drift;
        const FVector Eye(Range*cos(Angle),Range*sin(Angle),690.+(MenuHeight-690.)*Ease);
        const FRotator Aim=(FVector(0,0,214)-Eye).Rotation();
        View->SetWorldLocationAndRotation(Eye,Aim+FRotator(0,-2.8*Ease,0));
        View->SetFieldOfView(float(46.+(MenuFov-46.)*Ease));
        View->PostProcessSettings.ColorSaturation.W=.66;
        View->PostProcessSettings.VignetteIntensity=.54f;
        if(Screen==Intro){
            if(T>=1 || Escape || Click || Accept){
                MenuTime=IntroLength;
                Screen=Start;
            }
            return true;
        }
    }
    if(DragSetting<0 && !MenuOrbit){
        if(Press(EKeys::Down) || Press(EKeys::S) || (Home && (Press(EKeys::Right) || Press(EKeys::D))) ||
           MenuFrame==365 || MenuFrame==427 || MenuFrame==433) Selection=(Selection+1)%Count;
        if(Press(EKeys::Up) || Press(EKeys::W) || (Home && (Press(EKeys::Left) || Press(EKeys::A))))
            Selection=(Selection+Count-1)%Count;
    }
    if(OptionsOpen){
        const bool Pick=Click && Hover>=0;
        if(Escape || (Selection==5 && (Accept || Pick))){
            DragSetting=-1;
            Settings(true);
            OptionsOpen=false;
            Selection=0;
        }else if(Selection<5){
            int Delta=int(Press(EKeys::Right) || Press(EKeys::D) || MenuFrame==450)
                -int(Press(EKeys::Left) || Press(EKeys::A));
            const int Unit=Selection==3?10:5;
            if(Pick && Pointer>=TrackLeft-6 && Pointer<=TrackLeft+TrackWidth+6)
                DragSetting=Selection;
            if(DragSetting>=0 && Hover==DragSetting){
                Selection=DragSetting;
                Options[Selection]=Slider(Pointer,MinSetting(Selection),MaxSetting(Selection),Unit);
            }else if(Pick && FMath::Abs(Pointer-MinusX)<=20) Delta=-1;
            else if(Pick && FMath::Abs(Pointer-PlusX)<=20) Delta=1;
            if(Delta){
                int& Level=Options[Selection];
                Level=FMath::Clamp(Level+Delta*Unit,MinSetting(Selection),MaxSetting(Selection));
            }
        }
        return true;
    }
    if(!Accept && !(Click && Hover>=0) && !Escape) return true;
    if(Help){Help=false;Selection=0;return true;}
    if(Escape && !Pause) return true;
    const int Choice=Escape?0:Selection;
    if(Choice==1){Help=true;Selection=0;return true;}
    if(Choice==2){
        Options[3]=FMath::RoundToInt(Sensitivity*100.);
        OptionsOpen=true;
        Selection=0;
        return true;
    }
    if(Choice==Count-1){
        UKismetSystemLibrary::QuitGame(this,PC,EQuitPreference::Quit,false);
        return true;
    }
    RestartFromMenu=Pause?Choice==3:SelectedMode!=SkyfrontSim::FlightMode::Free;
    if(RestartFromMenu) ActiveMode=SelectedMode;
    else SelectedMode=ActiveMode;
    if(!Pause){
        View->PostProcessSettings.ColorSaturation.W=.992;
        View->PostProcessSettings.VignetteIntensity=.34f;
    }
    MenuOrbit=false;
    LastX=-1;
    Screen=Flying;
    Cursor(false);
    return false;
}

void ASkyHUD::DrawMenu(const ASkyJet& J)
{
    using namespace SkyMenu;
    FDisplay UI(Canvas);
    const float W=UI.W,H=UI.H,Mid=W*.5f;
    const auto Rule=Alpha(Mist,.29f);
    const bool Pause=J.Screen==ASkyJet::Paused, Sub=J.Help || J.OptionsOpen;

    if(J.Screen==ASkyJet::Intro){
        UI.Fill(0,0,W,H,Alpha(Ink,FMath::Max(.16f,1.f-J.MenuTime*1.35f)));
        Shade(UI,H-235,235,0,.98f);
        UI.Fill(0,0,W,30,Ink);
        UI.Fill(0,H-30,W,30,Ink);
        Brand(UI,Margin,H-104,1.9f);
        UI.Label(TEXT("ENTER    /    ÜBERSPRINGEN"),W-Margin-182,H-98,13,White);
        UI.Fill(Margin,H-54,W-2*Margin,2,Rule);
        UI.Fill(Margin,H-54,(W-2*Margin)*FMath::Clamp(J.MenuTime/IntroLength,0.f,1.f),2,Lime);
        return;
    }

    if(Sub || Pause) UI.Fill(0,0,W,H,Alpha(Ink,Sub?.91f:.54f));
    Shade(UI,0,Sub?110:260,.94f,0);
    Shade(UI,H-252,252,0,.98f);
    Brand(UI,Margin,44,1.f);
    UI.Fill(Margin,86,W-2*Margin,1,Rule);
    if(!Sub){
        UI.Fill(0,H-184,W,184,Alpha(Ink,.70f));
        UI.Fill(Margin,H-184,W-2*Margin,1,Rule);
    }
    const Rect CTA=Action(W,H);
    const bool Primary=J.Selection==(J.OptionsOpen?5:0);
    const auto Text=Primary?Ink:White;
    const TCHAR* Command=J.Help?TEXT("ZURÜCK"):J.OptionsOpen?TEXT("SPEICHERN"):Pause?TEXT("FORTSETZEN"):TEXT("FLUG STARTEN");
    UI.Fill(CTA.X,CTA.Y,CTA.W,CTA.H,Primary?Lime:Alpha(White,.14f));
    UI.Label(Command,CTA.X+24,CTA.Y+31,18,Text,false,TEXT("Black"));
    const float Dir=Sub?-1.f:1.f,Tip=CTA.X+208+Dir*11,Axis=CTA.Y+31;
    UI.Stroke(Tip-Dir*23,Axis,Tip,Axis,Text,2);
    for(float D:{-1.f,1.f}) UI.Stroke(Tip-Dir*8,Axis+D*8,Tip,Axis,Text,2);

    if(!Sub){
        const int Count=Pause?5:4;
        const TCHAR* Tabs[]={TEXT(""),TEXT("Steuerung"),TEXT("Einstellungen"),
            Pause?TEXT("Neu starten"):TEXT("Beenden"),TEXT("Beenden")};
        for(int I=1;I<Count;I++){
            const Rect T=Tab(W,I,Count);
            const bool Selected=J.Selection==I;
            UI.Label(Tabs[I],T.X+T.W*.5f,T.Y+27,17,Selected?Lime:White,true,TEXT("Bold"),true);
            if(Selected) UI.Fill(T.X+12,84,T.W-24,3,Lime);
        }
        if(Pause){
            UI.Label(TEXT("FLUGPAUSE"),Mid,H*.47f,62,White,true,TEXT("Black"),true);
            UI.Label(J.Wrecked?TEXT("Freie Kamera"):FString::Printf(TEXT("%.0f km/h     /     %.0f m über Grund"),
                std::hypot(J.Flight.Speed,J.Flight.Climb)*3.6,J.Flight.Height-J.Ground),Mid,H*.47f+56,18,White,true);
            if(J.LastLanding.Recorded && !J.Failed){
                const auto& Result=J.LastLanding;
                const FString Point=Result.OnStrip?
                    FString::Printf(TEXT("%.0f m ab Schwelle    /    %.1f m Abstand zur Mittellinie"),Result.FromThreshold,Result.Offset):TEXT("Gelände");
                UI.Label(FString::Printf(TEXT("Letztes Aufsetzen    /    %.2f m/s    /    %s    /    %s"),Result.Sink,
                    *Point,J.Wheels.Collapsed?TEXT("Fahrwerk gebrochen"):TEXT("Fahrwerk intakt")),
                    Mid,H*.47f+96,16,White,true,TEXT("Bold"),true);
            }
        }else{
            UI.Label(TEXT("NAVAL E"),Mid,135,34,White,true,TEXT("Black"),true);
            UI.Label(TEXT("N E   1 0 1"),Mid,169,14,White,true,TEXT("Bold"),true);
        }

        Map(UI,Margin,H-160);
        const auto Mode=J.SelectedMode;
        const bool Practice=Mode!=SkyfrontSim::FlightMode::Free;
        const bool Reverse=Mode==SkyfrontSim::FlightMode::Approach180;
        const float X=ModeButton(H).X+10;
        UI.Label(!Practice?TEXT("FREIER FLUG"):Reverse?TEXT("ANFLUG 180°"):TEXT("ANFLUG 000°"),
            X,H-133,31,White,false,TEXT("Black"));
        UI.Label(Practice?TEXT("1 600 m vor der Bahn    /    360 km/h"):TEXT("Inselgruppe    /    30 × 30 km"),
            X,H-95,16,White,false,TEXT("Medium"));
        UI.Label(Pause?TEXT("M    Modus für Neustart wechseln"):TEXT("M    Flugmodus wechseln"),X,H-63,14,Lime);
        if(Practice){
            const float D=Reverse?-1.f:1.f;
            const float MX=Margin+80,MY=H-104+D*23;
            UI.Tri({MX,MY-D*5},{MX-5,MY+D*5},{MX+5,MY+D*5},Lime,Lime,Lime);
        }
        if(!Pause){
            const float X0=Mid-12;
            const TCHAR* Actions[]={TEXT("Ziehen zum Drehen"),TEXT("Scrollen zum Zoomen"),TEXT("Ansicht zurücksetzen")};
            for(int I=0;I<3;I++){
                const float Y=H-136+I*30;
                MouseIcon(UI,X0+21,Y,I);
                UI.Label(Actions[I],X0+55,Y,15,Mist,false,TEXT("Medium"));
            }
        }else if(J.SelectedMode!=J.ActiveMode){
            UI.Label(TEXT("Neu starten übernimmt die Auswahl"),Mid+90,H-119,15,White,true);
            UI.Label(TEXT("ESC    Auswahl verwerfen"),Mid+90,H-89,15,Mist,true);
        }else UI.Label(TEXT("ESC   /   Fortsetzen"),Mid+65,H-104,15,White,true);
        UI.Label(TEXT("ENTER    Auswahl bestätigen"),CTA.X+CTA.W*.5f,H-47,13,Mist,true);
        return;
    }

    const float Left=(W-PanelW)*.5f,Top=H*.5f-210;
    UI.Label(J.Help?TEXT("STEUERUNG"):TEXT("EINSTELLUNGEN"),Left,Top+10,38,White,false,TEXT("Black"));
    UI.Label(J.Help?TEXT("TASTATUR   /   MAUS"):TEXT("TON   /   MAUS   /   GRAFIK"),W-Margin-110,44,14,Mist,true);
    UI.Fill(Left,Top+57,PanelW,1,Rule);
    if(J.OptionsOpen){
        const TCHAR* Labels[]={TEXT("Gesamtlautstärke"),TEXT("Menümusik"),TEXT("Fluggeräusche"),TEXT("Mausempfindlichkeit"),TEXT("Renderauflösung")};
        for(int I=0;I<5;I++){
            const Rect R=OptionRow(W,H,I);
            const float Y=R.Y+RowH*.5f;
            const bool On=I==J.Selection;
            const auto Accent=On?Lime:Mist;
            if(On){
                UI.Fill(R.X,R.Y,R.W,R.H,Alpha(White,.09f));
                UI.Fill(R.X,R.Y,3,R.H,Lime);
            }
            UI.Label(Labels[I],Left+20,Y,18,White,false,TEXT("Medium"));
            const float T=float(J.Options[I]-J.MinSetting(I))/(J.MaxSetting(I)-J.MinSetting(I));
            UI.Fill(Left+TrackLeft,Y-2,TrackWidth,4,Rule);
            UI.Fill(Left+TrackLeft,Y-2,T*TrackWidth,4,Accent);
            UI.Fill(Left+TrackLeft+T*TrackWidth-3,Y-10,6,20,Accent);
            UI.Label(FString::Printf(TEXT("%d %%"),J.Options[I]),Left+ValueX,Y,18,White,true);
            UI.Label(TEXT("−"),Left+MinusX,Y,24,Accent,true);
            UI.Label(TEXT("+"),Left+PlusX,Y,24,Accent,true);
        }
    }else{
        struct FBinding {const TCHAR* Keys; const TCHAR* Action;};
        const FBinding Bindings[]={
            {TEXT("W / S"),TEXT("Schub erhöhen oder senken")},{TEXT("MAUS"),TEXT("Nicken und rollen")},
            {TEXT("LEERTASTE"),TEXT("Steuerknüppel zentrieren")},{TEXT("A / D"),TEXT("Rollen")},
            {TEXT("Q / E"),TEXT("Seitenruder und Bodenlenkung")},{TEXT("SHIFT"),TEXT("Nachbrenner bei Vollgas")},
            {TEXT("C"),TEXT("Cockpit oder Außenansicht")},{TEXT("RECHTE MAUSTASTE"),TEXT("Freier Blick")},
            {TEXT("MAUSRAD"),TEXT("Empfindlichkeit oder Zoom")},{TEXT("G / B"),TEXT("Fahrwerk oder Bremse")},
            {TEXT("R / ESC"),TEXT("Neustart oder Pause")},{TEXT("WASD    Q / E"),TEXT("Wrackkamera bewegen")}
        };
        for(int I=0;I<12;I++){
            const float X=Left+(I/6)*494,Y=Top+112+44*(I%6);
            UI.Label(Bindings[I].Keys,X,Y,13,Lime);
            UI.Label(Bindings[I].Action,X+166,Y,16,White,false,TEXT("Medium"));
            UI.Fill(X,Y+22,440,1,Rule);
        }
    }
    UI.Label(J.OptionsOpen?TEXT("A / D   Wert ändern     |     ESC   Speichern und zurück"):TEXT("ESC     Zurück"),
        Margin,H-106,15,Mist,false,TEXT("Medium"));
}
