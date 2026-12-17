#include "World/OGZoneSubsystem.h"
#include "Engine/World.h"
#include "Misc/PackageName.h"

FString UOGZoneSubsystem::ResolveZoneMap(FName ZoneId) const
{
    if (ZoneId==FName(TEXT("Outpost"))) return TEXT("/Game/Maps/OG_Outpost");
    if (ZoneId==FName(TEXT("Wilds"))) return TEXT("/Game/Maps/OG_Wilds");
    if (ZoneId==FName(TEXT("Crypt"))) return TEXT("/Game/Maps/OG_Crypt");
    return FString();
}
bool UOGZoneSubsystem::TravelParty(FName ZoneId)
{
    UWorld* World=GetWorld();
    if (!World || World->GetNetMode()==NM_Client || !World->GetAuthGameMode()) return false;
    const FString Map=ResolveZoneMap(ZoneId);
    if (Map.IsEmpty() || !FPackageName::DoesPackageExist(Map))
    {
        UE_LOG(LogTemp,Warning,TEXT("OathOfTheGuilds zone map missing: %s"),*Map);
        return false;
    }
    return World->ServerTravel(Map + (World->GetNetMode()==NM_ListenServer ? TEXT("?listen") : TEXT("")));
}
