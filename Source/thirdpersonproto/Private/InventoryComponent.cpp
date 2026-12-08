#include "InventoryComponent.h"
#include "ItemDefinition.h"
#include "Net/UnrealNetwork.h"
#include "Engine/Engine.h"

UInventoryComponent::UInventoryComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
}

void UInventoryComponent::BeginPlay()
{
	Super::BeginPlay();

	// Only the server creates the empty slots; clients receive them.
	if (GetOwner() && GetOwner()->HasAuthority())
	{
		Slots.SetNum(NumSlots);
	}
}

void UInventoryComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UInventoryComponent, Slots);
}

void UInventoryComponent::OnRep_Slots()
{
	OnInventoryChanged.Broadcast();
}

int32 UInventoryComponent::AddItem(UItemDefinition* Item, int32 Count)
{
	if (!GetOwner() || !GetOwner()->HasAuthority() || !Item || Count <= 0)
	{
		return Count;
	}

	int32 Remaining = Count;
	const int32 MaxStack = FMath::Max(1, Item->MaxStackSize);

	// Pass 1: top up stacks of the same item.
	for (FInventorySlot& Slot : Slots)
	{
		if (Remaining <= 0) break;
		if (Slot.Item == Item && Slot.Count < MaxStack)
		{
			const int32 ToAdd = FMath::Min(MaxStack - Slot.Count, Remaining);
			Slot.Count += ToAdd;
			Remaining -= ToAdd;
		}
	}

	// Pass 2: use empty slots for whatever is left.
	for (FInventorySlot& Slot : Slots)
	{
		if (Remaining <= 0) break;
		if (Slot.IsEmpty())
		{
			const int32 ToAdd = FMath::Min(MaxStack, Remaining);
			Slot.Item = Item;
			Slot.Count = ToAdd;
			Remaining -= ToAdd;
		}
	}

	if (Remaining != Count)
	{
		OnRep_Slots(); // the server doesn't get OnRep automatically, so announce the change ourselves
	}
	return Remaining;
}

bool UInventoryComponent::RemoveItem(UItemDefinition* Item, int32 Count)
{
	if (!GetOwner() || !GetOwner()->HasAuthority() || !Item || Count <= 0)
	{
		return false;
	}
	if (GetItemCount(Item) < Count)
	{
		return false;
	}

	int32 Remaining = Count;
	for (int32 i = Slots.Num() - 1; i >= 0 && Remaining > 0; --i)
	{
		FInventorySlot& Slot = Slots[i];
		if (Slot.Item == Item)
		{
			const int32 Take = FMath::Min(Slot.Count, Remaining);
			Slot.Count -= Take;
			Remaining -= Take;
			if (Slot.Count <= 0)
			{
				Slot.Item = nullptr;
				Slot.Count = 0;
			}
		}
	}

	OnRep_Slots();
	return true;
}

int32 UInventoryComponent::GetItemCount(const UItemDefinition* Item) const
{
	int32 Total = 0;
	for (const FInventorySlot& Slot : Slots)
	{
		if (Slot.Item == Item && Item != nullptr)
		{
			Total += Slot.Count;
		}
	}
	return Total;
}

void UInventoryComponent::DebugPrint() const
{
	if (!GEngine) return;

	int32 Line = 0;
	for (int32 i = 0; i < Slots.Num(); ++i)
	{
		if (!Slots[i].IsEmpty())
		{
			GEngine->AddOnScreenDebugMessage(200 + Line, 5.f, FColor::Yellow,
				FString::Printf(TEXT("Slot %d: %s x%d"), i, *Slots[i].Item->DisplayName.ToString(), Slots[i].Count));
			++Line;
		}
	}
	if (Line == 0)
	{
		GEngine->AddOnScreenDebugMessage(200, 5.f, FColor::Yellow, TEXT("Inventory empty"));
	}
}