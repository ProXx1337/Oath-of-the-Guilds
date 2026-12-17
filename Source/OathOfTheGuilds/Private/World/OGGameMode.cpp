#include "World/OGGameMode.h"
#include "World/OGArenaBlock.h"
#include "Characters/OGCharacter.h"
#include "UI/OGHUD.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/DirectionalLight.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/Controller.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerStart.h"
#include "GameFramework/PlayerController.h"

AOGGameMode::AOGGameMode()
{
    DefaultPawnClass = AOGCharacter::StaticClass();
    HUDClass = AOGHUD::StaticClass();
    bUseSeamlessTravel = false;
}
void AOGGameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
    Super::InitGame(MapName,Options,ErrorMessage);
    if (bBuildTestArena) BuildArena();
}
AOGCharacter* AOGGameMode::SpawnCombatant(FVector Location, EOGFaction Team, EOGClass Class, const FString& Label, AOGCharacter* Leader)
{
    const FTransform Transform(FRotator::ZeroRotator,Location);
    AOGCharacter* C = GetWorld()->SpawnActorDeferred<AOGCharacter>(AOGCharacter::StaticClass(), Transform, nullptr, nullptr, ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn);
    if (!C) return nullptr;
    C->Faction=Team; C->CharacterClass=Class; C->DisplayName=Label; C->PartyLeader=Leader; C->bDemoCompanion=(Leader!=nullptr);
    C->FinishSpawning(Transform);
    if (!C->GetController()) C->SpawnDefaultController();
    return C;
}
void AOGGameMode::BuildArena()
{
    auto Block = [this](FVector Pos, FVector Scale)
    {
        AOGArenaBlock* Actor = GetWorld()->SpawnActor<AOGArenaBlock>(Pos,FRotator::ZeroRotator);
        if (Actor) Actor->Configure(Scale);
    };
    Block(FVector(0,0,-50),FVector(42,28,1));
    Block(FVector(0,1380,130),FVector(42,0.4f,2.6f));
    Block(FVector(0,-1380,130),FVector(42,0.4f,2.6f));
    Block(FVector(2080,0,130),FVector(0.4f,28,2.6f));
    Block(FVector(-2080,0,130),FVector(0.4f,28,2.6f));
    for (int32 I=0; I<5; ++I)
    {
        Block(FVector(500+I*240,-1050,180),FVector(0.85f,0.85f,3.6f));
        Block(FVector(500+I*240,1050,180),FVector(0.85f,0.85f,3.6f));
    }
    Block(FVector(1450,650,80),FVector(2,2,1.6f));
    for (int32 I=0; I<8; ++I)
    {
        const FVector P(-1250.f,-700.f + I*200.f,100.f);
        GetWorld()->SpawnActor<APlayerStart>(P,FRotator::ZeroRotator);
    }
    ADirectionalLight* Light=GetWorld()->SpawnActor<ADirectionalLight>(FVector(0,0,500),FRotator(-55,-35,0));
    if (Light)
    {
        Light->GetLightComponent()->SetMobility(EComponentMobility::Movable);
        Light->GetLightComponent()->SetIntensity(8.f);
        Light->SetReplicates(true);
    }
    SpawnCombatant(FVector(200,-320,100),EOGFaction::Hostile,EOGClass::Ironward,TEXT("Grabschinder"));
    SpawnCombatant(FVector(520,260,100),EOGFaction::Hostile,EOGClass::Ironward,TEXT("Ascheknecht"));
    SpawnCombatant(FVector(1100,0,100),EOGFaction::Hostile,EOGClass::Emberweaver,TEXT("Nachtseher"));
}
void AOGGameMode::HandleStartingNewPlayer_Implementation(APlayerController* NewPlayer)
{
    Super::HandleStartingNewPlayer_Implementation(NewPlayer);
    AOGCharacter* Leader = NewPlayer ? Cast<AOGCharacter>(NewPlayer->GetPawn()) : nullptr;
    if (!Leader || !bSpawnDemoCompanions) return;
    for (TActorIterator<AOGCharacter> It(GetWorld()); It; ++It)
        if (It->PartyLeader.Get()==Leader) return;
    const FVector P=Leader->GetActorLocation();
    SpawnCombatant(P+FVector(-130,-115,0),EOGFaction::Party,EOGClass::Ironward,TEXT("Mara"),Leader);
    SpawnCombatant(P+FVector(-130,115,0),EOGFaction::Party,EOGClass::Emberweaver,TEXT("Iven"),Leader);
}
void AOGGameMode::Logout(AController* Exiting)
{
    APawn* Leaving = Exiting ? Exiting->GetPawn() : nullptr;
    TArray<AOGCharacter*> Followers;
    if (Leaving)
        for (TActorIterator<AOGCharacter> It(GetWorld()); It; ++It)
            if (It->PartyLeader.Get()==Leaving) Followers.Add(*It);
    for (AOGCharacter* F : Followers)
    {
        if (AController* AI=F->GetController()) AI->Destroy();
        F->Destroy();
    }
    Super::Logout(Exiting);
}
