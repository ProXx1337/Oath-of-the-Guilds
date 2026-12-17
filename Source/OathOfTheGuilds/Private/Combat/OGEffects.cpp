#include "Combat/OGEffects.h"
#include "Combat/OGAttributes.h"
#include "NativeGameplayTags.h"
#include "GameFramework/Actor.h"

UE_DEFINE_GAMEPLAY_TAG_STATIC(TAG_OG_Delta, "Data.OathOfTheGuilds.Delta");

static FGameplayModifierInfo MakeDeltaModifier(FGameplayAttribute Attribute)
{
    FGameplayModifierInfo Modifier;
    Modifier.Attribute = Attribute;
    Modifier.ModifierOp = EGameplayModOp::Additive;
    FSetByCallerFloat Caller;
    Caller.DataTag = TAG_OG_Delta;
    Modifier.ModifierMagnitude = FGameplayEffectModifierMagnitude(Caller);
    return Modifier;
}
UOGHealthEffect::UOGHealthEffect()
{
    DurationPolicy = EGameplayEffectDurationType::Instant;
    Modifiers.Add(MakeDeltaModifier(UOGAttributes::GetHealthAttribute()));
}
UOGEnergyEffect::UOGEnergyEffect()
{
    DurationPolicy = EGameplayEffectDurationType::Instant;
    Modifiers.Add(MakeDeltaModifier(UOGAttributes::GetEnergyAttribute()));
}
static void ApplyDelta(UAbilitySystemComponent* Source, UAbilitySystemComponent* Target, TSubclassOf<UGameplayEffect> Effect, float Delta)
{
    if (!Source || !Target || !Source->GetOwner() || !Source->GetOwner()->HasAuthority()) return;
    FGameplayEffectContextHandle Context = Source->MakeEffectContext();
    FGameplayEffectSpecHandle Spec = Source->MakeOutgoingSpec(Effect, 1.f, Context);
    if (!Spec.IsValid()) return;
    Spec.Data->SetSetByCallerMagnitude(TAG_OG_Delta, Delta);
    Source->ApplyGameplayEffectSpecToTarget(*Spec.Data.Get(), Target);
}
void OGEffects::Health(UAbilitySystemComponent* Source, UAbilitySystemComponent* Target, float Delta)
{
    ApplyDelta(Source, Target, UOGHealthEffect::StaticClass(), Delta);
}
void OGEffects::Energy(UAbilitySystemComponent* Source, UAbilitySystemComponent* Target, float Delta)
{
    ApplyDelta(Source, Target, UOGEnergyEffect::StaticClass(), Delta);
}
