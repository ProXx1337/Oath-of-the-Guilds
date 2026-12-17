#include "Characters/OGCharacter.h"
#include "Combat/OGEffects.h"
#include "AIController.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/InputComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "Net/UnrealNetwork.h"
#include "UObject/ConstructorHelpers.h"

AOGCharacter::AOGCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    bReplicates = true;
    SetReplicateMovement(true);
    GetCapsuleComponent()->InitCapsuleSize(34.f, 88.f);
    bUseControllerRotationYaw = false;
    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0, 540, 0);
    GetCharacterMovement()->MaxWalkSpeed = 450.f;
    GetCharacterMovement()->JumpZVelocity = 500.f;
    AutoPossessAI = EAutoPossessAI::Disabled;
    AIControllerClass = AAIController::StaticClass();

    AbilitySystem = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("GAS"));
    AbilitySystem->SetIsReplicated(true);
    AbilitySystem->SetReplicationMode(EGameplayEffectReplicationMode::Minimal);
    Attributes = CreateDefaultSubobject<UOGAttributes>(TEXT("Attributes"));
    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(GetRootComponent());
    CameraBoom->TargetArmLength = 420.f;
    CameraBoom->SocketOffset = FVector(0, 45, 70);
    CameraBoom->bUsePawnControlRotation = true;
    Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
    Camera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    Camera->bUsePawnControlRotation = false;

    PlaceholderBody = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PlaceholderBody"));
    PlaceholderBody->SetupAttachment(GetRootComponent());
    PlaceholderBody->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Body(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    if (Body.Succeeded()) PlaceholderBody->SetStaticMesh(Body.Object);
    PlaceholderBody->SetRelativeScale3D(FVector(0.65f, 0.65f, 1.6f));

    Nameplate = CreateDefaultSubobject<UTextRenderComponent>(TEXT("Nameplate"));
    Nameplate->SetupAttachment(GetRootComponent());
    Nameplate->SetRelativeLocation(FVector(0,0,115));
    Nameplate->SetHorizontalAlignment(EHTA_Center);
    Nameplate->SetWorldSize(23.f);
    CooldownEnds.Init(0.f, OGLoadouts::SlotCount);
}
void AOGCharacter::BeginPlay()
{
    Super::BeginPlay();
    AbilitySystem->InitAbilityActorInfo(this,this);
    if (HasAuthority()) GrantLoadout();
}
void AOGCharacter::PossessedBy(AController* NewController)
{
    Super::PossessedBy(NewController);
    AbilitySystem->InitAbilityActorInfo(this,this);
}
void AOGCharacter::OnRep_Controller()
{
    Super::OnRep_Controller();
    AbilitySystem->InitAbilityActorInfo(this,this);
}
void AOGCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(AOGCharacter, CharacterClass);
    DOREPLIFETIME(AOGCharacter, Faction);
    DOREPLIFETIME(AOGCharacter, DisplayName);
    DOREPLIFETIME(AOGCharacter, PartyLeader);
    DOREPLIFETIME_CONDITION(AOGCharacter, SelectedTarget, COND_OwnerOnly);
    DOREPLIFETIME_CONDITION(AOGCharacter, CooldownEnds, COND_OwnerOnly);
}
void AOGCharacter::GrantLoadout()
{
    if (!HasAuthority()) return;
    for (const FGameplayAbilitySpecHandle& Handle : GrantedSlots) AbilitySystem->ClearAbility(Handle);
    GrantedSlots.Reset();
    for (TSubclassOf<UOGAbility> Skill : OGLoadouts::ForClass(CharacterClass))
        GrantedSlots.Add(AbilitySystem->GiveAbility(FGameplayAbilitySpec(Skill, 1)));
}
float AOGCharacter::ServerTime() const
{
    if (const AGameStateBase* GS = GetWorld()->GetGameState()) return GS->GetServerWorldTimeSeconds();
    return GetWorld()->GetTimeSeconds();
}
bool AOGCharacter::IsAlive() const { return Attributes && Attributes->GetHealth() > 0.f; }
float AOGCharacter::CooldownRemaining(int32 Slot) const
{
    return CooldownEnds.IsValidIndex(Slot) ? FMath::Max(0.f, CooldownEnds[Slot] - ServerTime()) : 0.f;
}
bool AOGCharacter::IsEnemy(const AOGCharacter* Other) const
{
    return IsValid(Other) && Other != this && Other->Faction != Faction && Other->IsAlive();
}
AOGCharacter* AOGCharacter::NearestEnemy(float Radius) const
{
    AOGCharacter* Best = nullptr;
    float BestSq = FMath::Square(Radius);
    for (TActorIterator<AOGCharacter> It(GetWorld()); It; ++It)
    {
        AOGCharacter* Other = *It;
        const float Sq = FVector::DistSquared(GetActorLocation(), Other->GetActorLocation());
        if (IsEnemy(Other) && Sq < BestSq) { Best = Other; BestSq = Sq; }
    }
    return Best;
}
AOGCharacter* AOGCharacter::ResolveAbilityTarget(const UOGAbility& Skill) const
{
    if (!IsAlive()) return nullptr;
    if (Skill.Kind != EOGEffectKind::Damage) return const_cast<AOGCharacter*>(this);
    AOGCharacter* Target = SelectedTarget.Get();
    if (!IsEnemy(Target) || FVector::DistSquared(GetActorLocation(),Target->GetActorLocation()) > FMath::Square(Skill.Range)) return nullptr;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(OGLineOfSight), false, this);
    Params.AddIgnoredActor(Target);
    if (GetWorld()->LineTraceTestByChannel(GetActorLocation(), Target->GetActorLocation(), ECC_Visibility, Params)) return nullptr;
    return Target;
}
int32 AOGCharacter::FindGrantedSlot(FGameplayAbilitySpecHandle Handle) const { return GrantedSlots.Find(Handle); }
bool AOGCharacter::CanUseSkill(int32 Slot, const UOGAbility& Skill) const
{
    return HasAuthority() && IsAlive() && GrantedSlots.IsValidIndex(Slot) &&
        CooldownRemaining(Slot) <= 0.f && Attributes->GetEnergy() >= FMath::Max(0.f,Skill.EnergyCost);
}
void AOGCharacter::StartSlotCooldown(int32 Slot, float Duration)
{
    if (HasAuthority() && CooldownEnds.IsValidIndex(Slot)) { CooldownEnds[Slot] = ServerTime()+Duration; ForceNetUpdate(); }
}
void AOGCharacter::ActivateSlotAuthority(int32 Slot)
{
    if (HasAuthority() && IsAlive() && GrantedSlots.IsValidIndex(Slot)) AbilitySystem->TryActivateAbility(GrantedSlots[Slot]);
}
void AOGCharacter::CycleTargetAuthority()
{
    if (!HasAuthority() || !IsAlive()) return;
    TArray<AOGCharacter*> Candidates;
    for (TActorIterator<AOGCharacter> It(GetWorld()); It; ++It)
        if (IsEnemy(*It) && FVector::DistSquared(GetActorLocation(), It->GetActorLocation()) <= FMath::Square(2500.f))
            Candidates.Add(*It);
    Candidates.Sort([this](const AOGCharacter& A, const AOGCharacter& B) {
        const float DA = FVector::DistSquared(GetActorLocation(), A.GetActorLocation());
        const float DB = FVector::DistSquared(GetActorLocation(), B.GetActorLocation());
        return DA == DB ? A.GetName() < B.GetName() : DA < DB;
    });
    const int32 Current = Candidates.IndexOfByKey(SelectedTarget.Get());
    SelectedTarget = Candidates.Num() ? Candidates[(Current+1)%Candidates.Num()] : nullptr;
    ForceNetUpdate();
}
void AOGCharacter::SwitchClassAuthority()
{
    if (!HasAuthority() || !IsAlive()) return;
    for (int32 I=0; I<OGLoadouts::SlotCount; ++I) if (CooldownRemaining(I)>0.f) return;
    CharacterClass = CharacterClass == EOGClass::Ironward ? EOGClass::Emberweaver : EOGClass::Ironward;
    GrantLoadout();
    ForceNetUpdate();
}
void AOGCharacter::RequestSkill(int32 Slot) { if (HasAuthority()) ActivateSlotAuthority(Slot); else if (IsLocallyControlled()) ServerSkill(Slot); }
void AOGCharacter::RequestNextTarget() { if (HasAuthority()) CycleTargetAuthority(); else if (IsLocallyControlled()) ServerNextTarget(); }
void AOGCharacter::RequestClearTarget() { if (HasAuthority()) SelectedTarget=nullptr; else if (IsLocallyControlled()) ServerClearTarget(); }
void AOGCharacter::RequestClassChange() { if (HasAuthority()) SwitchClassAuthority(); else if (IsLocallyControlled()) ServerClassChange(); }
void AOGCharacter::ServerSkill_Implementation(int32 Slot) { ActivateSlotAuthority(Slot); }
void AOGCharacter::ServerNextTarget_Implementation() { CycleTargetAuthority(); }
void AOGCharacter::ServerClearTarget_Implementation() { SelectedTarget=nullptr; }
void AOGCharacter::ServerClassChange_Implementation() { SwitchClassAuthority(); }

void AOGCharacter::MoveForward(float Value)
{
    if (!Controller || !IsAlive()) return;
    AddMovementInput(FRotationMatrix(FRotator(0,Controller->GetControlRotation().Yaw,0)).GetUnitAxis(EAxis::X),Value);
}
void AOGCharacter::MoveRight(float Value)
{
    if (!Controller || !IsAlive()) return;
    AddMovementInput(FRotationMatrix(FRotator(0,Controller->GetControlRotation().Yaw,0)).GetUnitAxis(EAxis::Y),Value);
}
void AOGCharacter::SetupPlayerInputComponent(UInputComponent* Input)
{
    Super::SetupPlayerInputComponent(Input);
    Input->BindAxis("MoveForward",this,&AOGCharacter::MoveForward);
    Input->BindAxis("MoveRight",this,&AOGCharacter::MoveRight);
    Input->BindAxis("Turn",this,&APawn::AddControllerYawInput);
    Input->BindAxis("LookUp",this,&APawn::AddControllerPitchInput);
    Input->BindAction("Jump",IE_Pressed,this,&ACharacter::Jump);
    Input->BindAction("Jump",IE_Released,this,&ACharacter::StopJumping);
    Input->BindAction("TargetNext",IE_Pressed,this,&AOGCharacter::RequestNextTarget);
    Input->BindAction("ClearTarget",IE_Pressed,this,&AOGCharacter::RequestClearTarget);
    Input->BindAction("SwitchClass",IE_Pressed,this,&AOGCharacter::RequestClassChange);
    Input->BindAction("Skill1",IE_Pressed,this,&AOGCharacter::Skill1);
    Input->BindAction("Skill2",IE_Pressed,this,&AOGCharacter::Skill2);
    Input->BindAction("Skill3",IE_Pressed,this,&AOGCharacter::Skill3);
    Input->BindAction("Skill4",IE_Pressed,this,&AOGCharacter::Skill4);
    Input->BindAction("Skill5",IE_Pressed,this,&AOGCharacter::Skill5);
    Input->BindAction("Skill6",IE_Pressed,this,&AOGCharacter::Skill6);
    Input->BindAction("Skill7",IE_Pressed,this,&AOGCharacter::Skill7);
    Input->BindAction("Skill8",IE_Pressed,this,&AOGCharacter::Skill8);
}

void AOGCharacter::ThinkAI(float DeltaSeconds)
{
    if (!Cast<AAIController>(Controller)) return;
    const float Now = ServerTime();
    if (Now >= NextAIThink)
    {
        NextAIThink = Now+0.4f;
        if (IsValid(PartyLeader) && PartyLeader->IsAlive() && IsEnemy(PartyLeader->SelectedTarget.Get()))
            SelectedTarget = PartyLeader->SelectedTarget;
        else
            SelectedTarget = NearestEnemy(Faction == EOGFaction::Hostile ? 950.f : 800.f);
        if (Attributes->GetHealth() < 65.f) ActivateSlotAuthority(6);
        if (Attributes->GetEnergy() < 20.f) ActivateSlotAuthority(7);
        if (IsEnemy(SelectedTarget.Get()))
        {
            ActivateSlotAuthority(0);
            if (Faction==EOGFaction::Party) ActivateSlotAuthority(1);
        }
    }
    if (IsValid(PartyLeader) && PartyLeader->IsAlive() && FVector::DistSquared(GetActorLocation(), PartyLeader->GetActorLocation()) > FMath::Square(1000.f))
    { AddMovementInput((PartyLeader->GetActorLocation()-GetActorLocation()).GetSafeNormal2D()); return; }
    if (IsEnemy(SelectedTarget.Get()))
    {
        const float Desired = CharacterClass == EOGClass::Emberweaver ? 700.f : 170.f;
        const FVector Delta = SelectedTarget->GetActorLocation()-GetActorLocation();
        if (Delta.SizeSquared2D()>FMath::Square(Desired)) AddMovementInput(Delta.GetSafeNormal2D());
    }
    else if (IsValid(PartyLeader) && PartyLeader->IsAlive())
    {
        const FVector Delta = PartyLeader->GetActorLocation()-GetActorLocation();
        if (Delta.SizeSquared2D()>FMath::Square(260.f)) AddMovementInput(Delta.GetSafeNormal2D());
    }
}
void AOGCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (GetNetMode()!=NM_DedicatedServer)
    {
        Nameplate->SetText(FText::FromString(FString::Printf(TEXT("%s %d/%d"), *DisplayName, FMath::RoundToInt(Attributes->GetHealth()), FMath::RoundToInt(Attributes->GetMaxHealth()))));
        Nameplate->SetTextRenderColor(!IsAlive() ? FColor::Silver : Faction==EOGFaction::Hostile ? FColor(230,85,80) : FColor(100,220,200));
        if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
        {
            FVector Eye; FRotator Rot; PC->GetPlayerViewPoint(Eye,Rot);
            Nameplate->SetWorldRotation((Eye-Nameplate->GetComponentLocation()).Rotation());
        }
    }
    if (!HasAuthority()) return;
    if (bDemoCompanion && !IsValid(PartyLeader.Get()))
    {
        if (AController* AI=GetController()) AI->Destroy();
        Destroy();
        return;
    }
    if (!IsAlive())
    {
        if (GetCharacterMovement()->MovementMode!=MOVE_None) GetCharacterMovement()->DisableMovement();
        SelectedTarget=nullptr;
        return;
    }
    if (!IsEnemy(SelectedTarget.Get())) SelectedTarget=nullptr;
    if (ServerTime()>=NextEnergyTick)
    {
        NextEnergyTick=ServerTime()+1.f;
        if (Attributes->GetEnergy()<Attributes->GetMaxEnergy()) OGEffects::Energy(AbilitySystem,AbilitySystem,4.f);
    }
    ThinkAI(DeltaSeconds);
}
