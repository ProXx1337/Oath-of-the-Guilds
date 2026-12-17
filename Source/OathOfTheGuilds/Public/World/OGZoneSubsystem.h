#pragma once
#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "OGZoneSubsystem.generated.h"

// A travel boundary for one party per server. No matchmaker or allocation service yet.
UCLASS()
class OATHOFTHEGUILDS_API UOGZoneSubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()
public:
    UFUNCTION(BlueprintPure, Category="Zones") FString ResolveZoneMap(FName ZoneId) const;
    // Must run in authoritative trusted game code. No client RPC.
    UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category="Zones") bool TravelParty(FName ZoneId);
};
