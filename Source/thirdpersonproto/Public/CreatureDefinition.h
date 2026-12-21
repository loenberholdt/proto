#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "CreatureDefinition.generated.h"

class UItemDefinition;

/** One possible drop when a creature is hunted. */
USTRUCT(BlueprintType)
struct FCreatureDrop
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UItemDefinition> Item = nullptr;

	// 0 to 1: 0.35 means a 35% chance.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float Chance = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "1"))
	int32 MinCount = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "1"))
	int32 MaxCount = 1;
};

/** One species. Create instances in the Content Browser. */
UCLASS(BlueprintType)
class THIRDPERSONPROTO_API UCreatureDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	virtual FPrimaryAssetId GetPrimaryAssetId() const override
	{
		return FPrimaryAssetId(FPrimaryAssetType("Creature"), GetFName());
	}

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Creature")
	FText DisplayName;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Creature", meta = (ClampMin = "1"))
	float MaxHealth = 30.f;

	// Centimeters per second.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement")
	float WalkSpeed = 150.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement")
	float RunSpeed = 550.f;

	// How far away it notices you, in cm.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Senses")
	float SenseRadius = 1500.f;

	// 1 = normal. Higher spooks faster (a rabbit), lower is bolder (a bear).
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Senses", meta = (ClampMin = "0.1"))
	float Skittishness = 1.f;

	// How far from its home spot it wanders while grazing.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement")
	float WanderRadius = 1000.f;

	// How far it runs each time it flees.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement")
	float FleeDistance = 1500.f;

	// --- Taming ---
// What you must hold to lure it. Leave empty for a creature that can't be tamed this way.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Taming")
	TObjectPtr<UItemDefinition> TamingItem = nullptr;

	// Seconds of patience needed.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Taming")
	float TamingTime = 6.f;

	// How close you must be, in cm.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Taming")
	float TamingRange = 600.f;

	// It only trusts you while its Spook stays below this.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Taming")
	float TameMaxSpook = 35.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Taming")
	bool bTameRequiresCrouch = true;

	// --- Companion ---
	// What a tamed one produces over time (the jackalope sheds antlers).
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Companion")
	TObjectPtr<UItemDefinition> ShedItem = nullptr;

	// 10800 = 180 minutes, per the GDD. We'll use a short number for testing.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Companion")
	float ShedIntervalSeconds = 10800.f;

	// What you can get by killing it.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Drops")
	TArray<FCreatureDrop> HuntDrops;
};