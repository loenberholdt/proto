#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interactable.h"
#include "InventoryComponent.h"
#include "StorageChest.generated.h"

class UStaticMeshComponent;

UCLASS()
class THIRDPERSONPROTO_API AStorageChest : public AActor, public IInteractable
{
	GENERATED_BODY()

public:
	AStorageChest();

	virtual void Interact_Implementation(APawn* Interactor) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Chest")
	TObjectPtr<UStaticMeshComponent> Mesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Chest")
	TObjectPtr<UInventoryComponent> Inventory;

	// Fill these in per chest in the level (Details panel) to test.
	UPROPERTY(EditAnywhere, Category = "Chest")
	TArray<FInventorySlot> StartingItems;

protected:
	virtual void BeginPlay() override;
};