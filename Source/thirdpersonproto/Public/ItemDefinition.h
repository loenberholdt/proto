#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "ItemDefinition.generated.h"

class UTexture2D;

UENUM(BlueprintType)
enum class EItemCategory : uint8
{
	Resource,
	Tool,
	Weapon,
	Armor,
	Food,
	Potion,
	Placeable,
	Misc
};

UENUM(BlueprintType)
enum class EEquipSlot : uint8
{
	None,
	Head,
	Chest,
	Legs,
	Feet,
	Hands,
	MainHand,
	OffHand,
	Accessory
};

/** One item type. Create instances in the Content Browser; never edit at runtime. */
UCLASS(BlueprintType)
class THIRDPERSONPROTO_API UItemDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	// Lets Unreal identify this asset by type ("Item") and name.
	virtual FPrimaryAssetId GetPrimaryAssetId() const override
	{
		return FPrimaryAssetId(FPrimaryAssetType("Item"), GetFName());
	}

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item")
	FText DisplayName;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item", meta = (MultiLine = true))
	FText Description;

	// Soft pointer: the icon only loads when a UI actually needs it.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item")
	TSoftObjectPtr<UTexture2D> Icon;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item")
	EItemCategory Category = EItemCategory::Resource;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item", meta = (ClampMin = "1"))
	int32 MaxStackSize = 99;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item")
	int32 BaseValue = 1;

	// How much of a building's "Build Unit" budget this item is worth (placeholder values for now).
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Building")
	int32 BuildUnitValue = 1;

	// 0 = never spoils.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Spoilage")
	float SpoilTimeSeconds = 0.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Spoilage")
	TSoftObjectPtr<UItemDefinition> SpoiledItem;

	// How long this burns in a Furnace. 0 = not fuel.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Crafting")
	float FuelValue = 0.f;

	// For tools: what tier of resource node this can harvest.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Tool")
	int32 ToolTier = 0;

	// For tools: how much "work" one swing does to a resource node. 0 = not a harvesting tool.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Tool")
	float ToolPower = 0.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Equipment")
	EEquipSlot EquipSlot = EEquipSlot::None;

	// Flexible labels like Item.Material.Metal, used later by recipes and abilities.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item")
	FGameplayTagContainer ItemTags;
};