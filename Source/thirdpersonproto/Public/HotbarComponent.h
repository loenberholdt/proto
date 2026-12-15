#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HotbarComponent.generated.h"

class UItemDefinition;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnHotbarChanged);

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class THIRDPERSONPROTO_API UHotbarComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UHotbarComponent();

	// Put an item type into a slot (null clears it). Clients may call this; the server does the work.
	UFUNCTION(BlueprintCallable, Server, Reliable, Category = "Hotbar")
	void ServerAssignSlot(int32 SlotIndex, UItemDefinition* Item);

	UFUNCTION(BlueprintCallable, Server, Reliable, Category = "Hotbar")
	void ServerSelectSlot(int32 SlotIndex);

	// +1 = next slot, -1 = previous. Wraps around.
	UFUNCTION(BlueprintCallable, Server, Reliable, Category = "Hotbar")
	void ServerCycle(int32 Direction);

	UFUNCTION(BlueprintPure, Category = "Hotbar")
	UItemDefinition* GetSelectedItem() const;

	UPROPERTY(BlueprintAssignable, Category = "Hotbar")
	FOnHotbarChanged OnHotbarChanged;

	UPROPERTY(ReplicatedUsing = OnRep_Hotbar, BlueprintReadOnly, Category = "Hotbar")
	TArray<TObjectPtr<UItemDefinition>> Slots;

	UPROPERTY(ReplicatedUsing = OnRep_Hotbar, BlueprintReadOnly, Category = "Hotbar")
	int32 SelectedIndex = 0;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Hotbar", meta = (ClampMin = "1"))
	int32 NumSlots = 8;

	// Server only. Called by the Player State as the inventory changes.
	void AutoAssign(UItemDefinition* Item);
	void ClearItem(UItemDefinition* Item);

protected:
	virtual void BeginPlay() override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION()
	void OnRep_Hotbar();
};