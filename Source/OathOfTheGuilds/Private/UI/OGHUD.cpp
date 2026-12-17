#include "UI/OGHUD.h"
#include "Characters/OGCharacter.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/Font.h"

void AOGHUD::DrawHUD()
{
    Super::DrawHUD();
    AOGCharacter* C = Cast<AOGCharacter>(GetOwningPawn());
    if (!C || !C->Attributes || !Canvas) return;
    const float W=Canvas->SizeX, H=Canvas->SizeY;
    if (W<250 || H<220) return;
    const FLinearColor Ink(0.9f,0.87f,0.78f,1);
    const FLinearColor Panel(0.025f,0.035f,0.045f,0.92f);
    UFont* Font=GEngine->GetSmallFont();
    const float Width=FMath::Min(860.f,W-24.f);
    const float X=(W-Width)/2.f, Y=H-140.f;
    DrawRect(Panel,X,Y,Width,130.f);
    DrawText(FString::Printf(TEXT("OATH OF THE GUILDS  |  %s  |  %s"),*C->DisplayName,*OGLoadouts::Name(C->CharacterClass)),Ink,X+10,Y+6,Font);
    const float BarW=(Width-30)/2.f;
    auto Bar=[this,Font,Ink,Y,BarW](float BX,float Value,float Max,FLinearColor Color,const TCHAR* Label)
    {
        const float Ratio=FMath::Clamp(Value/FMath::Max(Max,1.f),0.f,1.f);
        DrawRect(FLinearColor(0.14f,0.14f,0.14f,1),BX,Y+28,BarW,18);
        DrawRect(Color,BX,Y+28,BarW*Ratio,18);
        DrawText(FString::Printf(TEXT("%s %.0f / %.0f"),Label,Value,Max),Ink,BX+4,Y+28,Font);
    };
    Bar(X+10,C->Attributes->GetHealth(),C->Attributes->GetMaxHealth(),FLinearColor(0.6f,0.17f,0.13f),TEXT("LP"));
    Bar(X+20+BarW,C->Attributes->GetEnergy(),C->Attributes->GetMaxEnergy(),FLinearColor(0.12f,0.4f,0.6f),TEXT("EN"));
    const auto Loadout=OGLoadouts::ForClass(C->CharacterClass);
    const float SlotW=(Width-20.f)/8.f;
    for(int32 I=0; I<Loadout.Num(); ++I)
    {
        const UOGAbility* Skill=Loadout[I]->GetDefaultObject<UOGAbility>();
        const float SX=X+10+I*SlotW, CD=C->CooldownRemaining(I);
        const bool bReady=C->IsAlive() && CD<=0.f && C->Attributes->GetEnergy()>=Skill->EnergyCost;
        DrawRect(bReady?FLinearColor(0.16f,0.25f,0.25f,1):FLinearColor(0.2f,0.18f,0.17f,1),SX,Y+52,SlotW-3,58);
        DrawText(FString::Printf(TEXT("%d"),I+1),Ink,SX+4,Y+53,Font);
        DrawText(Skill->SkillName.ToString(),Ink,SX+4,Y+70,Font,FMath::Clamp(SlotW/95.f,0.48f,1.f));
        DrawText(CD>0?FString::Printf(TEXT("%.1fs"),CD):FString::Printf(TEXT("%.0f EN"),Skill->EnergyCost),Ink,SX+4,Y+88,Font,0.85f);
    }
    DrawText(TEXT("WASD / Maus | TAB Ziel | Q frei | C Klasse (alle CDs bereit)"),Ink,X+10,Y+112,Font,FMath::Clamp(Width/650.f,0.55f,1.f));
    if (IsValid(C->SelectedTarget.Get()))
    {
        AOGCharacter* T=C->SelectedTarget.Get();
        DrawRect(Panel,X,18,Width,46);
        DrawText(FString::Printf(TEXT("ZIEL: %s  |  LP %.0f / %.0f  |  %.1f m"),*T->DisplayName,T->Attributes->GetHealth(),T->Attributes->GetMaxHealth(),FVector::Distance(C->GetActorLocation(),T->GetActorLocation())/100.f),Ink,X+10,25,Font);
    }
    else DrawText(TEXT("TAB: Gegner in 25 m suchen"),Ink,X+10,26,Font);
    if (!C->IsAlive()) DrawText(TEXT("GEFALLEN - Test neu starten"),FLinearColor(1,0.3f,0.2f,1),X+20,H/2,Font,1.5f);
}
