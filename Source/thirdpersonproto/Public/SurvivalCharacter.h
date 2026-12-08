#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "SurvivalCharacter.generated.h"

UCLASS()
class THIRDPERSONPROTO_API ASurvivalCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Runs on the server when a player takes control of this character.
	virtual void PossessedBy(AController* NewController) override;

	// Runs on a client when its Player State arrives over the network.
	virtual void OnRep_PlayerState() override;

protected:
	void InitAbilityActor();
};