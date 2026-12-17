#pragma once
#include "CoreMinimal.h"
#include "GameplayEffect.h"
#include "OGEffects.generated.h"

class UAbilitySystemComponent;

UCLASS()
class OATHOFTHEGUILDS_API UOGHealthEffect : public UGameplayEffect
{
    GENERATED_BODY()
public:
    UOGHealthEffect();
};

UCLASS()
class OATHOFTHEGUILDS_API UOGEnergyEffect : public UGameplayEffect
{
    GENERATED_BODY()
public:
    UOGEnergyEffect();
};

// Signed instant deltas; server only. Negative health = damage.
namespace OGEffects
{
    void Health(UAbilitySystemComponent* Source, UAbilitySystemComponent* Target, float Delta);
    void Energy(UAbilitySystemComponent* Source, UAbilitySystemComponent* Target, float Delta);
}
