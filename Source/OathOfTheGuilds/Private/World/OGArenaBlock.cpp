#include "World/OGArenaBlock.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Net/UnrealNetwork.h"
#include "UObject/ConstructorHelpers.h"

AOGArenaBlock::AOGArenaBlock()
{
    bReplicates=true;
    bAlwaysRelevant=true;
    SetReplicateMovement(true);
    Mesh=CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Block"));
    SetRootComponent(Mesh);
    Mesh->SetMobility(EComponentMobility::Movable);
    Mesh->SetCollisionProfileName(TEXT("BlockAll"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (Cube.Succeeded()) Mesh->SetStaticMesh(Cube.Object);
}
void AOGArenaBlock::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(AOGArenaBlock,BlockScale);
}
void AOGArenaBlock::BeginPlay(){ Super::BeginPlay(); OnRep_BlockScale(); }
void AOGArenaBlock::Configure(FVector Scale)
{
    if (!HasAuthority()) return;
    BlockScale=Scale;
    OnRep_BlockScale();
    ForceNetUpdate();
}
void AOGArenaBlock::OnRep_BlockScale(){ SetActorScale3D(BlockScale); }
