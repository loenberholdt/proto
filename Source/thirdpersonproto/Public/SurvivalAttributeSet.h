#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystemComponent.h"
#include "SurvivalAttributeSet.generated.h"

// This macro writes the Get, Set and Init functions for each attribute,
// so we do not have to type four functions for every stat.
#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

UCLASS()
class THIRDPERSONPROTO_API USurvivalAttributeSet : public UAttributeSet
{
	GENERATED_BODY()

public:
	USurvivalAttributeSet();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;

	// ---- Health ----
	UPROPERTY(BlueprintReadOnly, Category = "Vitals", ReplicatedUsing = OnRep_Health)
	FGameplayAttributeData Health;
	ATTRIBUTE_ACCESSORS(USurvivalAttributeSet, Health)

		UPROPERTY(BlueprintReadOnly, Category = "Vitals", ReplicatedUsing = OnRep_MaxHealth)
	FGameplayAttributeData MaxHealth;
	ATTRIBUTE_ACCESSORS(USurvivalAttributeSet, MaxHealth)

		// ---- Stamina ----
		UPROPERTY(BlueprintReadOnly, Category = "Vitals", ReplicatedUsing = OnRep_Stamina)
	FGameplayAttributeData Stamina;
	ATTRIBUTE_ACCESSORS(USurvivalAttributeSet, Stamina)

		UPROPERTY(BlueprintReadOnly, Category = "Vitals", ReplicatedUsing = OnRep_MaxStamina)
	FGameplayAttributeData MaxStamina;
	ATTRIBUTE_ACCESSORS(USurvivalAttributeSet, MaxStamina)

		// ---- Focus (mana) ----
		UPROPERTY(BlueprintReadOnly, Category = "Vitals", ReplicatedUsing = OnRep_Focus)
	FGameplayAttributeData Focus;
	ATTRIBUTE_ACCESSORS(USurvivalAttributeSet, Focus)

		UPROPERTY(BlueprintReadOnly, Category = "Vitals", ReplicatedUsing = OnRep_MaxFocus)
	FGameplayAttributeData MaxFocus;
	ATTRIBUTE_ACCESSORS(USurvivalAttributeSet, MaxFocus)

		// ---- Survival (0 = empty, 100 = full) ----
		UPROPERTY(BlueprintReadOnly, Category = "Survival", ReplicatedUsing = OnRep_Hunger)
	FGameplayAttributeData Hunger;
	ATTRIBUTE_ACCESSORS(USurvivalAttributeSet, Hunger)

		UPROPERTY(BlueprintReadOnly, Category = "Survival", ReplicatedUsing = OnRep_Thirst)
	FGameplayAttributeData Thirst;
	ATTRIBUTE_ACCESSORS(USurvivalAttributeSet, Thirst)
		
		UPROPERTY(BlueprintReadOnly, Category = "Survival", ReplicatedUsing = OnRep_Sleep)
	FGameplayAttributeData Sleep;
	ATTRIBUTE_ACCESSORS(USurvivalAttributeSet, Sleep)

protected:
	// These run on other players' machines when a value changes (multiplayer).
	UFUNCTION() void OnRep_Health(const FGameplayAttributeData& OldValue);
	UFUNCTION() void OnRep_MaxHealth(const FGameplayAttributeData& OldValue);
	UFUNCTION() void OnRep_Stamina(const FGameplayAttributeData& OldValue);
	UFUNCTION() void OnRep_MaxStamina(const FGameplayAttributeData& OldValue);
	UFUNCTION() void OnRep_Focus(const FGameplayAttributeData& OldValue);
	UFUNCTION() void OnRep_MaxFocus(const FGameplayAttributeData& OldValue);
	UFUNCTION() void OnRep_Hunger(const FGameplayAttributeData& OldValue);
	UFUNCTION() void OnRep_Thirst(const FGameplayAttributeData& OldValue);
	UFUNCTION() void OnRep_Sleep(const FGameplayAttributeData& OldValue);
};