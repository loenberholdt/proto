#include "SurvivalPlayerState.h"
#include "AbilitySystemComponent.h"
#include "Engine/Engine.h"
#include "InventoryComponent.h"
#include "HotbarComponent.h"
#include "ItemDefinition.h"

ASurvivalPlayerState::ASurvivalPlayerState()
{
	AbilitySystemComponent = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);

	AttributeSet = CreateDefaultSubobject<USurvivalAttributeSet>(TEXT("AttributeSet"));
	Inventory = CreateDefaultSubobject<UInventoryComponent>(TEXT("Inventory"));
	Hotbar = CreateDefaultSubobject<UHotbarComponent>(TEXT("Hotbar"));
}

UAbilitySystemComponent* ASurvivalPlayerState::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void ASurvivalPlayerState::DebugAddStat(EVitalStat Stat, float Amount)
{
	// The clamping in the attribute set keeps each value inside its range.
	switch (Stat)
	{
	case EVitalStat::Health:  AttributeSet->SetHealth(AttributeSet->GetHealth() + Amount); break;
	case EVitalStat::Stamina: AttributeSet->SetStamina(AttributeSet->GetStamina() + Amount); break;
	case EVitalStat::Focus:   AttributeSet->SetFocus(AttributeSet->GetFocus() + Amount); break;
	case EVitalStat::Hunger:  AttributeSet->SetHunger(AttributeSet->GetHunger() + Amount); break;
	case EVitalStat::Thirst:  AttributeSet->SetThirst(AttributeSet->GetThirst() + Amount); break;
	case EVitalStat::Sleep:   AttributeSet->SetSleep(AttributeSet->GetSleep() + Amount); break;
	}

	DebugPrintStats();
}

void ASurvivalPlayerState::DebugPrintStats() const
{
	if (!GEngine)
	{
		return;
	}

	// The number in each call is a message ID, so each line updates in place instead of stacking up.
	GEngine->AddOnScreenDebugMessage(101, 10.f, FColor::Red, FString::Printf(TEXT("Health  %.0f / %.0f"), GetHealth(), GetMaxHealth()));
	GEngine->AddOnScreenDebugMessage(102, 10.f, FColor::Green, FString::Printf(TEXT("Stamina %.0f / %.0f"), GetStamina(), GetMaxStamina()));
	GEngine->AddOnScreenDebugMessage(103, 10.f, FColor::Cyan, FString::Printf(TEXT("Focus   %.0f / %.0f"), GetFocus(), GetMaxFocus()));
	GEngine->AddOnScreenDebugMessage(104, 10.f, FColor::Orange, FString::Printf(TEXT("Hunger  %.0f / 100"), GetHunger()));
	GEngine->AddOnScreenDebugMessage(105, 10.f, FColor::Yellow, FString::Printf(TEXT("Thirst  %.0f / 100"), GetThirst()));
	GEngine->AddOnScreenDebugMessage(106, 10.f, FColor::Purple, FString::Printf(TEXT("Sleep   %.0f / 100"), GetSleep()));
}
void ASurvivalPlayerState::BeginPlay()
{
	Super::BeginPlay();

	// Only the server manages the hotbar contents.
	if (HasAuthority() && Inventory)
	{
		Inventory->OnInventoryChanged.AddDynamic(this, &ASurvivalPlayerState::HandleInventoryChanged);
	}
}

void ASurvivalPlayerState::HandleInventoryChanged()
{
	if (!HasAuthority() || !Inventory || !Hotbar) return;

	// 1. Usable items you pick up go on the bar. Raw materials stay in the bag.
	for (const FInventorySlot& Slot : Inventory->Slots)
	{
		if (Slot.IsEmpty()) continue;

		switch (Slot.Item->Category)
		{
		case EItemCategory::Tool:
		case EItemCategory::Weapon:
		case EItemCategory::Food:
		case EItemCategory::Potion:
		case EItemCategory::Placeable:
			Hotbar->AutoAssign(Slot.Item);
			break;
		default:
			break;
		}
	}

	// 2. Items you no longer have leave the bar. Copy first, since we change the array as we go.
	const TArray<TObjectPtr<UItemDefinition>> OnBar = Hotbar->Slots;
	for (UItemDefinition* Item : OnBar)
	{
		if (Item && Inventory->GetItemCount(Item) == 0)
		{
			Hotbar->ClearItem(Item);
		}
	}
}