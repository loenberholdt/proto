#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "AbilitySystemInterface.h"
#include "SurvivalAttributeSet.h"
#include "SurvivalPlayerState.generated.h"

class UAbilitySystemComponent;
class UInventoryComponent;
class UHotbarComponent;

// A list of stats that shows up as a dropdown in Blueprints.
UENUM(BlueprintType)
enum class EVitalStat : uint8
{
	Health,
	Stamina,
	Focus,
	Hunger,
	Thirst,
	Sleep
};

UCLASS()
class THIRDPERSONPROTO_API ASurvivalPlayerState : public APlayerState, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	ASurvivalPlayerState();

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	USurvivalAttributeSet* GetSurvivalAttributes() const { return AttributeSet; }

	UFUNCTION(BlueprintPure, Category = "Vitals") float GetHealth() const { return AttributeSet->GetHealth(); }
	UFUNCTION(BlueprintPure, Category = "Vitals") float GetMaxHealth() const { return AttributeSet->GetMaxHealth(); }
	UFUNCTION(BlueprintPure, Category = "Vitals") float GetStamina() const { return AttributeSet->GetStamina(); }
	UFUNCTION(BlueprintPure, Category = "Vitals") float GetMaxStamina() const { return AttributeSet->GetMaxStamina(); }
	UFUNCTION(BlueprintPure, Category = "Vitals") float GetFocus() const { return AttributeSet->GetFocus(); }
	UFUNCTION(BlueprintPure, Category = "Vitals") float GetMaxFocus() const { return AttributeSet->GetMaxFocus(); }
	UFUNCTION(BlueprintPure, Category = "Survival") float GetHunger() const { return AttributeSet->GetHunger(); }
	UFUNCTION(BlueprintPure, Category = "Survival") float GetThirst() const { return AttributeSet->GetThirst(); }
	UFUNCTION(BlueprintPure, Category = "Survival") float GetSleep() const { return AttributeSet->GetSleep(); }

	// Temporary test helpers. Remove or hide these before release.
	UFUNCTION(BlueprintCallable, Category = "Vitals|Debug")
	void DebugAddStat(EVitalStat Stat, float Amount);

	UFUNCTION(BlueprintCallable, Category = "Vitals|Debug")
	void DebugPrintStats() const;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inventory")
	TObjectPtr<UInventoryComponent> Inventory;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Hotbar")
	TObjectPtr<UHotbarComponent> Hotbar;

protected:
	UPROPERTY(VisibleAnywhere, Category = "Abilities")
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;

	UPROPERTY()
	TObjectPtr<USurvivalAttributeSet> AttributeSet;

	virtual void BeginPlay() override;

	UFUNCTION()
	void HandleInventoryChanged();
};