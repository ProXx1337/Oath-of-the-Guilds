#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "OGGameMode.generated.h"

class AOGCharacter;
enum class EOGClass : uint8;
enum class EOGFaction : uint8;

UCLASS()
class OATHOFTHEGUILDS_API AOGGameMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    AOGGameMode();
    virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;
    virtual void HandleStartingNewPlayer_Implementation(APlayerController* NewPlayer) override;
    virtual void Logout(AController* Exiting) override;

    // Disable in a derived GameMode once authored maps exist.
    UPROPERTY(EditDefaultsOnly, Category="Prototype") bool bBuildTestArena = true;
    UPROPERTY(EditDefaultsOnly, Category="Prototype") bool bSpawnDemoCompanions = true;
protected:
    void BuildArena();
    AOGCharacter* SpawnCombatant(FVector Location, EOGFaction Team, EOGClass Class, const FString& Label, AOGCharacter* Leader = nullptr);
};
