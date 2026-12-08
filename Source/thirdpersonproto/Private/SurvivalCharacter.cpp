#include "SurvivalCharacter.h"
#include "SurvivalPlayerState.h"
#include "AbilitySystemComponent.h"

void ASurvivalCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	InitAbilityActor();
}

void ASurvivalCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	InitAbilityActor();
}

void ASurvivalCharacter::InitAbilityActor()
{
	// Tell the ability system who owns it (the Player State) and which body it acts through (this character).
	if (ASurvivalPlayerState* PS = GetPlayerState<ASurvivalPlayerState>())
	{
		if (UAbilitySystemComponent* ASC = PS->GetAbilitySystemComponent())
		{
			ASC->InitAbilityActorInfo(PS, this);
		}
	}
}