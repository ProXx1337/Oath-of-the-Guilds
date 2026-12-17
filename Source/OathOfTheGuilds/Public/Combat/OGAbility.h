#pragma once
#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "OGAbility.generated.h"

UENUM(BlueprintType)
enum class EOGEffectKind : uint8 { Damage, SelfHeal, SelfEnergy };

UCLASS(Abstract, Blueprintable)
class OATHOFTHEGUILDS_API UOGAbility : public UGameplayAbility
{
    GENERATED_BODY()
public:
    UOGAbility();
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Skill") FText SkillName;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Skill") EOGEffectKind Kind = EOGEffectKind::Damage;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Skill", meta=(ClampMin="0")) float Power = 10.f;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Skill", meta=(ClampMin="0")) float EnergyCost = 8.f;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Skill", meta=(ClampMin="0.1")) float Cooldown = 2.f;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Skill", meta=(ClampMin="1")) float Range = 220.f;

    virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
        const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
};
