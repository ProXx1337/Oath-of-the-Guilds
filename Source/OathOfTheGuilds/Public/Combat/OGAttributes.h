#pragma once
#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystemComponent.h"
#include "OGAttributes.generated.h"

#define OG_ATTR_ACCESSORS(Class, Property) \
    GAMEPLAYATTRIBUTE_PROPERTY_GETTER(Class, Property) \
    GAMEPLAYATTRIBUTE_VALUE_GETTER(Property) \
    GAMEPLAYATTRIBUTE_VALUE_SETTER(Property) \
    GAMEPLAYATTRIBUTE_VALUE_INITTER(Property)

UCLASS()
class OATHOFTHEGUILDS_API UOGAttributes : public UAttributeSet
{
    GENERATED_BODY()
public:
    UOGAttributes();
    UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_Health, Category="Combat")
    FGameplayAttributeData Health;
    OG_ATTR_ACCESSORS(UOGAttributes, Health)
    UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_MaxHealth, Category="Combat")
    FGameplayAttributeData MaxHealth;
    OG_ATTR_ACCESSORS(UOGAttributes, MaxHealth)
    UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_Energy, Category="Combat")
    FGameplayAttributeData Energy;
    OG_ATTR_ACCESSORS(UOGAttributes, Energy)
    UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_MaxEnergy, Category="Combat")
    FGameplayAttributeData MaxEnergy;
    OG_ATTR_ACCESSORS(UOGAttributes, MaxEnergy)

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
    virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
    virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;
protected:
    UFUNCTION() void OnRep_Health(const FGameplayAttributeData& OldValue);
    UFUNCTION() void OnRep_MaxHealth(const FGameplayAttributeData& OldValue);
    UFUNCTION() void OnRep_Energy(const FGameplayAttributeData& OldValue);
    UFUNCTION() void OnRep_MaxEnergy(const FGameplayAttributeData& OldValue);
};
#undef OG_ATTR_ACCESSORS
