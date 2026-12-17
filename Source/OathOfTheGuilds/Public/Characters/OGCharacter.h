#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "AbilitySystemComponent.h"
#include "Combat/OGAttributes.h"
#include "Characters/OGLoadouts.h"
#include "OGCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UTextRenderComponent;
class UStaticMeshComponent;

UCLASS()
class OATHOFTHEGUILDS_API AOGCharacter : public ACharacter, public IAbilitySystemInterface
{
    GENERATED_BODY()
public:
    AOGCharacter();
    virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override { return AbilitySystem; }
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    virtual void PossessedBy(AController* NewController) override;
    virtual void OnRep_Controller() override;
    virtual void SetupPlayerInputComponent(UInputComponent* Input) override;
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat") TObjectPtr<UAbilitySystemComponent> AbilitySystem;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat") TObjectPtr<UOGAttributes> Attributes;
    UPROPERTY(EditAnywhere, Replicated, BlueprintReadOnly, Category="Identity") EOGClass CharacterClass = EOGClass::Ironward;
    UPROPERTY(EditAnywhere, Replicated, BlueprintReadOnly, Category="Identity") EOGFaction Faction = EOGFaction::Party;
    UPROPERTY(EditAnywhere, Replicated, BlueprintReadOnly, Category="Identity") FString DisplayName = TEXT("Wanderer");
    UPROPERTY(Replicated, BlueprintReadOnly, Category="Party") TObjectPtr<AOGCharacter> PartyLeader;
    UPROPERTY(Replicated, BlueprintReadOnly, Category="Combat") TObjectPtr<AOGCharacter> SelectedTarget;
    UPROPERTY(Replicated) TArray<float> CooldownEnds;

    UFUNCTION(BlueprintPure, Category="Combat") bool IsAlive() const;
    UFUNCTION(BlueprintPure, Category="Combat") float CooldownRemaining(int32 Slot) const;
    UFUNCTION(BlueprintCallable, Category="Combat") void RequestSkill(int32 Slot);
    UFUNCTION(BlueprintCallable, Category="Combat") void RequestNextTarget();
    UFUNCTION(BlueprintCallable, Category="Combat") void RequestClearTarget();
    UFUNCTION(BlueprintCallable, Category="Identity") void RequestClassChange();

    AOGCharacter* ResolveAbilityTarget(const UOGAbility& Skill) const;
    int32 FindGrantedSlot(FGameplayAbilitySpecHandle Handle) const;
    bool CanUseSkill(int32 Slot, const UOGAbility& Skill) const;
    void StartSlotCooldown(int32 Slot, float Duration);
    void GrantLoadout();
    // Server-only lifecycle marker, so disconnected leaders cannot leave orphan helpers.
    bool bDemoCompanion = false;
    bool IsEnemy(const AOGCharacter* Other) const;
    AOGCharacter* NearestEnemy(float Radius) const;
    void ActivateSlotAuthority(int32 Slot);
    float ServerTime() const;

protected:
    UPROPERTY(VisibleAnywhere) TObjectPtr<USpringArmComponent> CameraBoom;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UCameraComponent> Camera;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> PlaceholderBody;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UTextRenderComponent> Nameplate;

    UFUNCTION(Server, Reliable) void ServerSkill(int32 Slot);
    UFUNCTION(Server, Reliable) void ServerNextTarget();
    UFUNCTION(Server, Reliable) void ServerClearTarget();
    UFUNCTION(Server, Reliable) void ServerClassChange();

private:
    TArray<FGameplayAbilitySpecHandle> GrantedSlots;
    float NextEnergyTick = 0.f;
    float NextAIThink = 0.f;
    void MoveForward(float Value);
    void MoveRight(float Value);
    void CycleTargetAuthority();
    void ThinkAI(float DeltaSeconds);
    void SwitchClassAuthority();
    void Skill1(){ RequestSkill(0); }
    void Skill2(){ RequestSkill(1); }
    void Skill3(){ RequestSkill(2); }
    void Skill4(){ RequestSkill(3); }
    void Skill5(){ RequestSkill(4); }
    void Skill6(){ RequestSkill(5); }
    void Skill7(){ RequestSkill(6); }
    void Skill8(){ RequestSkill(7); }
};
