#pragma once
#include "CoreMinimal.h"
#include "Combat/OGAbility.h"
#include "OGLoadouts.generated.h"

UENUM(BlueprintType)
enum class EOGClass : uint8 { Ironward, Emberweaver };

UENUM(BlueprintType)
enum class EOGFaction : uint8 { Party, Hostile };

namespace OGLoadouts
{
    constexpr int32 SlotCount = 8;
    TArray<TSubclassOf<UOGAbility>> ForClass(EOGClass Class);
    FString Name(EOGClass Class);
}
