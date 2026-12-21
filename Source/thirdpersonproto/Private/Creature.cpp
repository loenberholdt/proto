#include "Creature.h"
#include "CreatureDefinition.h"
#include "ItemDefinition.h"
#include "InventoryComponent.h"
#include "SurvivalPlayerState.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/Engine.h"
#include "UObject/ConstructorHelpers.h"

ACreature::ACreature()
{
	GetCapsuleComponent()->InitCapsuleSize(25.f, 30.f);

	Body = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body"));
	Body->SetupAttachment(RootComponent);
	Body->SetCollisionEnabled(ECollisionEnabled::NoCollision); // the capsule handles hits

	static ConstructorHelpers::FObjectFinder<UStaticMesh> Sphere(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	if (Sphere.Succeeded())
	{
		Body->SetStaticMesh(Sphere.Object);
		Body->SetRelativeScale3D(FVector(0.5f));
	}
}

void ACreature::BeginPlay()
{
	Super::BeginPlay();

	Health = Definition ? Definition->MaxHealth : 10.f;
	if (Definition)
	{
		GetCharacterMovement()->MaxWalkSpeed = Definition->WalkSpeed;
	}
}

float ACreature::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,
	AController* EventInstigator, AActor* DamageCauser)
{
	// Only the server decides what happens.
	if (!HasAuthority() || bDead) return 0.f;

	const float Actual = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	if (Actual <= 0.f) return 0.f;

	Health -= Actual;
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(310, 2.f, FColor::Orange,
			FString::Printf(TEXT("Creature hit: %.0f left"), FMath::Max(Health, 0.f)));
	}

	if (Health <= 0.f)
	{
		Die(EventInstigator);
	}
	return Actual;
}

void ACreature::Die(AController* Killer)
{
	bDead = true;

	ASurvivalPlayerState* PS = Killer ? Killer->GetPlayerState<ASurvivalPlayerState>() : nullptr;
	if (PS && PS->Inventory && Definition)
	{
		for (const FCreatureDrop& Drop : Definition->HuntDrops)
		{
			if (!Drop.Item || FMath::FRand() > Drop.Chance) continue;

			const int32 Amount = FMath::RandRange(Drop.MinCount, FMath::Max(Drop.MinCount, Drop.MaxCount));
			PS->Inventory->AddItem(Drop.Item, Amount);
		}
		PS->Inventory->DebugPrint();
	}

	Destroy(); // later: death animation and a lootable body
}