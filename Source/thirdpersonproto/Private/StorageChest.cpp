#include "StorageChest.h"
#include "ItemDefinition.h"
#include "SurvivalPlayerState.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/Pawn.h"
#include "UObject/ConstructorHelpers.h"

AStorageChest::AStorageChest()
{
	bReplicates = true;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	RootComponent = Mesh;

	// Placeholder look: a squashed engine cube.
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMesh.Succeeded())
	{
		Mesh->SetStaticMesh(CubeMesh.Object);
		Mesh->SetRelativeScale3D(FVector(1.f, 0.6f, 0.6f));
	}

	Inventory = CreateDefaultSubobject<UInventoryComponent>(TEXT("Inventory"));
}

void AStorageChest::BeginPlay()
{
	// Super first: it starts the Inventory component, which creates the empty slots.
	Super::BeginPlay();

	if (HasAuthority())
	{
		for (const FInventorySlot& Entry : StartingItems)
		{
			Inventory->AddItem(Entry.Item, Entry.Count);
		}
	}
}

void AStorageChest::Interact_Implementation(APawn* Interactor)
{
	// Only the server moves items.
	if (!HasAuthority() || !Interactor) return;

	ASurvivalPlayerState* PS = Interactor->GetPlayerState<ASurvivalPlayerState>();
	if (!PS || !PS->Inventory) return;

	// For now: "take everything". A proper chest window comes with the UI.
	for (FInventorySlot& Slot : Inventory->Slots)
	{
		if (Slot.IsEmpty()) continue;

		UItemDefinition* Item = Slot.Item;
		const int32 Count = Slot.Count;
		const int32 Leftover = PS->Inventory->AddItem(Item, Count);
		const int32 Moved = Count - Leftover;
		if (Moved > 0)
		{
			Inventory->RemoveItem(Item, Moved);
		}
	}

	PS->Inventory->DebugPrint();
}