#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Creature.generated.h"

class UCreatureDefinition;
class UStaticMeshComponent;

enum class ECreatureMode : uint8
{
	Grazing,
	Wandering,
	Fleeing
};

UCLASS()
class THIRDPERSONPROTO_API ACreature : public ACharacter
{
	GENERATED_BODY()

public:
	ACreature();

	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent,
		AController* EventInstigator, AActor* DamageCauser) override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Creature")
	TObjectPtr<UCreatureDefinition> Definition;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Creature")
	TObjectPtr<UStaticMeshComponent> Body;

	UFUNCTION(BlueprintPure, Category = "Creature")
	float GetHealth() const { return Health; }

	// 0 = calm, 100 = terrified.
	UFUNCTION(BlueprintPure, Category = "Creature")
	float GetSpook() const { return Spook; }

protected:
	virtual void BeginPlay() override;

	void Die(AController* Killer);

	// The brain: runs a few times a second, server only.
	void Think();
	void StartGraze();
	void StartWander();
	void StartFlee(const FVector& ThreatLocation);

	float ComputeThreat(const APawn* Pawn) const;
	bool PickNavPointAround(const FVector& Origin, float Radius, FVector& OutPoint) const;
	bool IsMoveIdle() const;

private:
	float Health = 0.f;
	bool bDead = false;

	ECreatureMode Mode = ECreatureMode::Grazing;
	float Spook = 0.f;
	float ModeEndTime = 0.f;
	FVector HomeLocation = FVector::ZeroVector;
	FTimerHandle ThinkTimer;

	static constexpr float ThinkInterval = 0.2f;
	static constexpr float SpookThreshold = 60.f; // flee above this
	static constexpr float CalmThreshold = 20.f;  // stop fleeing below this
};