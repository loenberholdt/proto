#include "ResourceNode.h"
#include "ItemDefinition.h"
#include "InventoryComponent.h"
#include "SurvivalPlayerState.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/Engine.h"
#include "GameFramework/Pawn.h"
#include "UObject/ConstructorHelpers.h"

AResourceNode::AResourceNode()
{
	bReplicates = true;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	RootComponent = Mesh;

	// Placeholder look: an engine cube. Blueprint children swap in real meshes.
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMesh.Succeeded())
	{
		Mesh->SetStaticMesh(CubeMesh.Object);
	}
}

void AResourceNode::BeginPlay()
{
	Super::BeginPlay();
	Health = MaxHealth;
}

bool AResourceNode::Harvest(APawn* Harvester, int32 ToolTier, float Power)
{
	// Only the server decides what happens.
	if (!HasAuthority() || !Harvester) return false;
	// Held items with no tool power (a carrot, say) can't harvest.
	if (Power <= 0.f) return false;

	if (ToolTier < RequiredTier)
	{
		if (GEngine) GEngine->AddOnScreenDebugMessage(300, 3.f, FColor::Red,
			FString::Printf(TEXT("Your tool is too weak (needs tier %d)"), RequiredTier));
		return false;
	}

	Health -= Power;
	if (Health > 0.f)
	{
		if (GEngine) GEngine->AddOnScreenDebugMessage(300, 2.f, FColor::White,
			FString::Printf(TEXT("Hit! %.0f / %.0f left"), Health, MaxHealth));
		return true;
	}

	// Depleted: pay out to the harvester, then remove the node.
	ASurvivalPlayerState* PS = Harvester->GetPlayerState<ASurvivalPlayerState>();
	if (PS && PS->Inventory && DropItem)
	{
		const int32 Amount = FMath::RandRange(DropMin, FMath::Max(DropMin, DropMax));
		const int32 Leftover = PS->Inventory->AddItem(DropItem, Amount);
		if (Leftover > 0 && GEngine)
		{
			GEngine->AddOnScreenDebugMessage(301, 3.f, FColor::Orange,
				FString::Printf(TEXT("Inventory full: lost %d"), Leftover));
		}
		PS->Inventory->DebugPrint();
	}

	Destroy();
	return true;
}