#include "SurvivalAttributeSet.h"
#include "Net/UnrealNetwork.h"

USurvivalAttributeSet::USurvivalAttributeSet()
{
	// Temporary starting values. Later these come from data (class and level).
	InitMaxHealth(100.f);
	InitHealth(100.f);
	InitMaxStamina(100.f);
	InitStamina(100.f);
	InitMaxFocus(100.f);
	InitFocus(100.f);
	InitHunger(100.f);
	InitThirst(100.f);
	InitSleep(100.f);
}

void USurvivalAttributeSet::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME_CONDITION_NOTIFY(USurvivalAttributeSet, Health, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(USurvivalAttributeSet, MaxHealth, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(USurvivalAttributeSet, Stamina, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(USurvivalAttributeSet, MaxStamina, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(USurvivalAttributeSet, Focus, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(USurvivalAttributeSet, MaxFocus, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(USurvivalAttributeSet, Hunger, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(USurvivalAttributeSet, Thirst, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(USurvivalAttributeSet, Sleep, COND_None, REPNOTIFY_Always);
}

void USurvivalAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);

	// Keep every stat inside its allowed range, whatever changes it.
	if (Attribute == GetHealthAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.f, GetMaxHealth());
	}
	else if (Attribute == GetStaminaAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.f, GetMaxStamina());
	}
	else if (Attribute == GetFocusAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.f, GetMaxFocus());
	}
	else if (Attribute == GetHungerAttribute() || Attribute == GetThirstAttribute() || Attribute == GetSleepAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.f, 100.f);

	}
}

void USurvivalAttributeSet::OnRep_Health(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(USurvivalAttributeSet, Health, OldValue);
}
void USurvivalAttributeSet::OnRep_MaxHealth(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(USurvivalAttributeSet, MaxHealth, OldValue);
}
void USurvivalAttributeSet::OnRep_Stamina(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(USurvivalAttributeSet, Stamina, OldValue);
}
void USurvivalAttributeSet::OnRep_MaxStamina(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(USurvivalAttributeSet, MaxStamina, OldValue);
}
void USurvivalAttributeSet::OnRep_Focus(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(USurvivalAttributeSet, Focus, OldValue);
}
void USurvivalAttributeSet::OnRep_MaxFocus(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(USurvivalAttributeSet, MaxFocus, OldValue);
}
void USurvivalAttributeSet::OnRep_Hunger(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(USurvivalAttributeSet, Hunger, OldValue);
}
void USurvivalAttributeSet::OnRep_Thirst(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(USurvivalAttributeSet, Thirst, OldValue);
}
void USurvivalAttributeSet::OnRep_Sleep(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(USurvivalAttributeSet, Sleep, OldValue);
}