#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "AbilitySystemInterface.h"
#include "SurvivalAttributeSet.h"
#include "SurvivalPlayerState.generated.h"

class UAbilitySystemComponent;

UCLASS()
class THIRDPERSONPROTO_API ASurvivalPlayerState : public APlayerState, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	ASurvivalPlayerState();

	// Required by the interface: lets the engine find this player's ability system.
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	USurvivalAttributeSet* GetSurvivalAttributes() const { return AttributeSet; }

	// Read-only values for Blueprints (the HUD will use these).
	UFUNCTION(BlueprintPure, Category = "Vitals") float GetHealth() const { return AttributeSet->GetHealth(); }
	UFUNCTION(BlueprintPure, Category = "Vitals") float GetMaxHealth() const { return AttributeSet->GetMaxHealth(); }
	UFUNCTION(BlueprintPure, Category = "Vitals") float GetStamina() const { return AttributeSet->GetStamina(); }
	UFUNCTION(BlueprintPure, Category = "Vitals") float GetMaxStamina() const { return AttributeSet->GetMaxStamina(); }
	UFUNCTION(BlueprintPure, Category = "Vitals") float GetFocus() const { return AttributeSet->GetFocus(); }
	UFUNCTION(BlueprintPure, Category = "Vitals") float GetMaxFocus() const { return AttributeSet->GetMaxFocus(); }
	UFUNCTION(BlueprintPure, Category = "Survival") float GetHunger() const { return AttributeSet->GetHunger(); }
	UFUNCTION(BlueprintPure, Category = "Survival") float GetThirst() const { return AttributeSet->GetThirst(); }
	UFUNCTION(BlueprintPure, Category = "Survival") float GetSleep() const { return AttributeSet->GetSleep(); }

	// Temporary test helper so we can change health from a Blueprint.
	UFUNCTION(BlueprintCallable, Category = "Vitals|Debug")
	void DebugAddHealth(float Amount);

protected:
	UPROPERTY(VisibleAnywhere, Category = "Abilities")
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;

	UPROPERTY()
	TObjectPtr<USurvivalAttributeSet> AttributeSet;
};