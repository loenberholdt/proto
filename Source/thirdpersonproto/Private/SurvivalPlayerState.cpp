#include "SurvivalPlayerState.h"
#include "AbilitySystemComponent.h"

ASurvivalPlayerState::ASurvivalPlayerState()
{
	AbilitySystemComponent = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	AbilitySystemComponent->SetIsReplicated(true);
	// Mixed: the owning player sees full detail, other players see a lighter copy.
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);

	AttributeSet = CreateDefaultSubobject<USurvivalAttributeSet>(TEXT("AttributeSet"));
}

UAbilitySystemComponent* ASurvivalPlayerState::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void ASurvivalPlayerState::DebugAddHealth(float Amount)
{
	AttributeSet->SetHealth(AttributeSet->GetHealth() + Amount);
}