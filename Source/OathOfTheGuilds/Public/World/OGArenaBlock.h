#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OGArenaBlock.generated.h"

class UStaticMeshComponent;

UCLASS()
class OATHOFTHEGUILDS_API AOGArenaBlock : public AActor
{
    GENERATED_BODY()
public:
    AOGArenaBlock();
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
    virtual void BeginPlay() override;
    void Configure(FVector Scale);
private:
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Mesh;
    UPROPERTY(ReplicatedUsing=OnRep_BlockScale) FVector BlockScale = FVector::OneVector;
    UFUNCTION() void OnRep_BlockScale();
};
