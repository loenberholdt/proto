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

	// What you can get by killing it.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Drops")
	TArray<FCreatureDrop> HuntDrops;
};