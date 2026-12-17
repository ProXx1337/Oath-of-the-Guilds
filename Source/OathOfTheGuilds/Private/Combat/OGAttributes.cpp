#include "Combat/OGAttributes.h"
#include "GameplayEffectExtension.h"
#include "Net/UnrealNetwork.h"

UOGAttributes::UOGAttributes()
{
    InitMaxHealth(120.f); InitHealth(120.f);
    InitMaxEnergy(100.f); InitEnergy(100.f);
}
void UOGAttributes::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME_CONDITION_NOTIFY(UOGAttributes, Health, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UOGAttributes, MaxHealth, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UOGAttributes, Energy, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UOGAttributes, MaxEnergy, COND_None, REPNOTIFY_Always);
}
void UOGAttributes::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
    Super::PreAttributeChange(Attribute, NewValue);
    if (Attribute == GetHealthAttribute()) NewValue = FMath::Clamp(NewValue, 0.f, GetMaxHealth());
    if (Attribute == GetEnergyAttribute()) NewValue = FMath::Clamp(NewValue, 0.f, GetMaxEnergy());
    if (Attribute == GetMaxHealthAttribute() || Attribute == GetMaxEnergyAttribute()) NewValue = FMath::Max(1.f, NewValue);
}
void UOGAttributes::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
    Super::PostGameplayEffectExecute(Data);
    SetHealth(FMath::Clamp(GetHealth(), 0.f, GetMaxHealth()));
    SetEnergy(FMath::Clamp(GetEnergy(), 0.f, GetMaxEnergy()));
}
void UOGAttributes::OnRep_Health(const FGameplayAttributeData& OldValue) { GAMEPLAYATTRIBUTE_REPNOTIFY(UOGAttributes, Health, OldValue); }
void UOGAttributes::OnRep_MaxHealth(const FGameplayAttributeData& OldValue) { GAMEPLAYATTRIBUTE_REPNOTIFY(UOGAttributes, MaxHealth, OldValue); }
void UOGAttributes::OnRep_Energy(const FGameplayAttributeData& OldValue) { GAMEPLAYATTRIBUTE_REPNOTIFY(UOGAttributes, Energy, OldValue); }
void UOGAttributes::OnRep_MaxEnergy(const FGameplayAttributeData& OldValue) { GAMEPLAYATTRIBUTE_REPNOTIFY(UOGAttributes, MaxEnergy, OldValue); }
