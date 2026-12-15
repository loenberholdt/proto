#include "HotbarComponent.h"
#include "ItemDefinition.h"
#include "Net/UnrealNetwork.h"
#include "Engine/Engine.h"

UHotbarComponent::UHotbarComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
}

void UHotbarComponent::BeginPlay()
{
	Super::BeginPlay();

	if (GetOwner() && GetOwner()->HasAuthority())
	{
		Slots.SetNum(NumSlots);
	}
}

void UHotbarComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UHotbarComponent, Slots);
	DOREPLIFETIME(UHotbarComponent, SelectedIndex);
}

void UHotbarComponent::OnRep_Hotbar()
{
	// TEMPORARY feedback until the HUD slots exist.
	if (GEngine)
	{
		const UItemDefinition* Held = GetSelectedItem();
		GEngine->AddOnScreenDebugMessage(400, 3.f, FColor::Cyan,
			FString::Printf(TEXT("Held: [%d] %s"), SelectedIndex + 1,
				Held ? *Held->DisplayName.ToString() : TEXT("(empty)")));
	}
	OnHotbarChanged.Broadcast();
}

UItemDefinition* UHotbarComponent::GetSelectedItem() const
{
	return Slots.IsValidIndex(SelectedIndex) ? Slots[SelectedIndex].Get() : nullptr;
}

void UHotbarComponent::ServerAssignSlot_Implementation(int32 SlotIndex, UItemDefinition* Item)
{
	if (!Slots.IsValidIndex(SlotIndex)) return;

	// An item lives in one slot at a time: moving it clears its old slot.
	if (Item)
	{
		for (TObjectPtr<UItemDefinition>& Other : Slots)
		{
			if (Other == Item) Other = nullptr;
		}
	}
	Slots[SlotIndex] = Item;
	OnRep_Hotbar(); // the server doesn't get OnRep automatically
}

void UHotbarComponent::ServerSelectSlot_Implementation(int32 SlotIndex)
{
	if (!Slots.IsValidIndex(SlotIndex)) return;
	SelectedIndex = SlotIndex;
	OnRep_Hotbar();
}

void UHotbarComponent::ServerCycle_Implementation(int32 Direction)
{
	if (Direction == 0 || Slots.Num() == 0) return;
	const int32 N = Slots.Num();
	SelectedIndex = ((SelectedIndex + Direction) % N + N) % N;
	OnRep_Hotbar();
}

void UHotbarComponent::AutoAssign(UItemDefinition* Item)
{
	if (!Item || !GetOwner() || !GetOwner()->HasAuthority()) return;
	if (Slots.Contains(Item)) return; // already on the bar

	for (int32 i = 0; i < Slots.Num(); ++i)
	{
		if (!Slots[i])
		{
			Slots[i] = Item;
			OnRep_Hotbar();
			return;
		}
	}
}

void UHotbarComponent::ClearItem(UItemDefinition* Item)
{
	if (!Item || !GetOwner() || !GetOwner()->HasAuthority()) return;

	bool bChanged = false;
	for (TObjectPtr<UItemDefinition>& Slot : Slots)
	{
		if (Slot == Item)
		{
			Slot = nullptr;
			bChanged = true;
		}
	}
	if (bChanged) OnRep_Hotbar();
}