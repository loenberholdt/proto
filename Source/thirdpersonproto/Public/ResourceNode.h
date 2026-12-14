#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ResourceNode.generated.h"

class UStaticMeshComponent;
class UItemDefinition;

UENUM(BlueprintType)
enum class EToolMode : uint8
{
	Chop,
	Mine,
	Dig,
	Cut
};

UCLASS()
class THIRDPERSONPROTO_API AResourceNode : public AActor
{
	GENERATED_BODY()

public:
	AResourceNode();

	// Server only. Returns true if the swing counted.
	UFUNCTION(BlueprintCallable, Category = "Resource")
	bool Harvest(APawn* Harvester, int32 ToolTier, float Power);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Resource")
	TObjectPtr<UStaticMeshComponent> Mesh;

	// Which Versi-tool mode this needs (used for animation and upgrades later).
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Resource")
	EToolMode ToolMode = EToolMode::Chop;

	// Minimum Versi-tool tier that can harvest this.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Resource", meta = (ClampMin = "0"))
	int32 RequiredTier = 1;

	// Total "work" needed. Each swing removes the tool's Power.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Resource")
	float MaxHealth = 100.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Drops")
	TObjectPtr<UItemDefinition> DropItem;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Drops")
	int32 DropMin = 2;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Drops")
	int32 DropMax = 4;

protected:
	virtual void BeginPlay() override;

private:
	float Health = 0.f;
};