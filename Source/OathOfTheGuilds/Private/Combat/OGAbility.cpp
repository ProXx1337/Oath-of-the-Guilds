#include "Combat/OGAbility.h"
#include "Characters/OGCharacter.h"
#include "Combat/OGEffects.h"

UOGAbility::UOGAbility()
{
    InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
    NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::ServerOnly;
}
void UOGAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
        const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
    AOGCharacter* C = ActorInfo ? Cast<AOGCharacter>(ActorInfo->AvatarActor.Get()) : nullptr;
    AOGCharacter* Target = C ? C->ResolveAbilityTarget(*this) : nullptr;
    const int32 Slot = C ? C->FindGrantedSlot(Handle) : INDEX_NONE;
    if (!C || !C->HasAuthority() || !Target || !C->CanUseSkill(Slot, *this) ||
        !CommitAbility(Handle, ActorInfo, ActivationInfo))
    {
        EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
        return;
    }
    UAbilitySystemComponent* SourceASC = C->GetAbilitySystemComponent();
    UAbilitySystemComponent* TargetASC = Target->GetAbilitySystemComponent();
    OGEffects::Energy(SourceASC, SourceASC, -FMath::Max(0.f, EnergyCost));
    // Starter cooldown bookkeeping is replicated separately from GAS for the HUD.
    C->StartSlotCooldown(Slot, FMath::Max(0.1f, Cooldown));
    switch (Kind)
    {
        case EOGEffectKind::Damage: OGEffects::Health(SourceASC, TargetASC, -FMath::Max(0.f, Power)); break;
        case EOGEffectKind::SelfHeal: OGEffects::Health(SourceASC, SourceASC, FMath::Max(0.f, Power)); break;
        case EOGEffectKind::SelfEnergy: OGEffects::Energy(SourceASC, SourceASC, FMath::Max(0.f, Power)); break;
    }
    EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}
