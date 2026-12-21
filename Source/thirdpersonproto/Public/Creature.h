#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Creature.generated.h"

class UCreatureDefinition;
class UStaticMeshComponent;

UCLASS()
class THIRDPERSONPROTO_API ACreature : public ACharacter
{
	GENERATED_BODY()

public:
	ACreature();

	// Unreal's built-in damage system routes Apply Damage here.
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent,
		AController* EventInstigator, AActor* DamageCauser) override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Creature")
	TObjectPtr<UCreatureDefinition> Definition;

	// Placeholder look until real models exist.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Creature")
	TObjectPtr<UStaticMeshComponent> Body;

	UFUNCTION(BlueprintPure, Category = "Creature")
	float GetHealth() const { return Health; }

protected:
	virtual void BeginPlay() override;

	void Die(AController* Killer);

private:
	float Health = 0.f;
	bool bDead = false;
};