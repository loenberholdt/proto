#include "Creature.h"
#include "CreatureDefinition.h"
#include "ItemDefinition.h"
#include "InventoryComponent.h"
#include "SurvivalPlayerState.h"
#include "AIController.h"
#include "NavigationSystem.h"
#include "Navigation/PathFollowingComponent.h"
#include "DrawDebugHelpers.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Engine/StaticMesh.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "TimerManager.h"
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

	// Turn to face where it walks, and get an AI brain-controller even when spawned later.
	bUseControllerRotationYaw = false;
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 540.f, 0.f);
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
}

void ACreature::BeginPlay()
{
	Super::BeginPlay();

	Health = Definition ? Definition->MaxHealth : 10.f;
	HomeLocation = GetActorLocation();

	if (Definition)
	{
		GetCharacterMovement()->MaxWalkSpeed = Definition->WalkSpeed;
	}

	if (HasAuthority())
	{
		// Random first delay so creatures don't all think on the same frame.
		GetWorldTimerManager().SetTimer(ThinkTimer, this, &ACreature::Think,
			ThinkInterval, true, FMath::FRandRange(0.f, ThinkInterval));
		StartGraze();
	}
}

float ACreature::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,
	AController* EventInstigator, AActor* DamageCauser)
{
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
	else
	{
		// Getting hit maxes the meter and sends it running from whoever did it.
		Spook = 100.f;
		StartFlee(DamageCauser ? DamageCauser->GetActorLocation() : GetActorLocation());
	}
	return Actual;
}

void ACreature::Die(AController* Killer)
{
	bDead = true;
	GetWorldTimerManager().ClearTimer(ThinkTimer);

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

// ---------------------------------------------------------------- the brain

void ACreature::Think()
{
	if (bDead || !Definition) return;

	const float Now = GetWorld()->GetTimeSeconds();

	// 1. How scary is the scariest player right now?
	float Threat = 0.f;
	FVector ThreatLocation = GetActorLocation();
	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		const APlayerController* PC = It->Get();
		const APawn* P = PC ? PC->GetPawn() : nullptr;
		if (!P) continue;

		const float T = ComputeThreat(P);
		if (T > Threat)
		{
			Threat = T;
			ThreatLocation = P->GetActorLocation();
		}
	}

	// 2. Threat fills the meter; calm drains it.
	Spook = FMath::Clamp(Spook + (Threat * 60.f * Definition->Skittishness - 10.f) * ThinkInterval, 0.f, 100.f);

	// 3. Decide what to do.
	if (Mode != ECreatureMode::Fleeing)
	{
		if (Spook >= SpookThreshold)
		{
			StartFlee(ThreatLocation);
		}
		else if (Mode == ECreatureMode::Grazing)
		{
			if (Now >= ModeEndTime) StartWander();
		}
		else // Wandering
		{
			if (IsMoveIdle() || Now >= ModeEndTime) StartGraze();
		}
	}
	else
	{
		if (Spook <= CalmThreshold)
		{
			StartGraze();
		}
		else if (IsMoveIdle())
		{
			StartFlee(ThreatLocation); // arrived but still scared: keep running
		}
	}

#if !UE_BUILD_SHIPPING
	// Temporary tuning aid: shows the meter above its head.
	const TCHAR* ModeName = Mode == ECreatureMode::Fleeing ? TEXT("Flee")
		: Mode == ECreatureMode::Wandering ? TEXT("Wander") : TEXT("Graze");
	DrawDebugString(GetWorld(), GetActorLocation() + FVector(0.f, 0.f, 70.f),
		FString::Printf(TEXT("%s  Spook %.0f"), ModeName, Spook),
		nullptr, FColor::White, ThinkInterval + 0.05f);
#endif
}

float ACreature::ComputeThreat(const APawn* P) const
{
	const float Sense = Definition->SenseRadius;
	const float Dist = FVector::Dist(GetActorLocation(), P->GetActorLocation());
	if (Dist >= Sense) return 0.f;

	// Closer = scarier.
	float Threat = 1.f - Dist / Sense;

	// Fast = scarier. Standing still still counts a little.
	const float Speed = P->GetVelocity().Size2D();
	Threat *= FMath::Lerp(0.3f, 1.f, FMath::Clamp(Speed / 600.f, 0.f, 1.f));

	// Crouching is sneaky.
	if (const ACharacter* C = Cast<ACharacter>(P))
	{
		if (C->bIsCrouched) Threat *= 0.4f;
	}

	// Can it actually see you? Trees and rocks block the view.
	FHitResult Hit;
	FCollisionQueryParams Params(SCENE_QUERY_STAT(CreatureSight), false, this);
	Params.AddIgnoredActor(P);
	const bool bBlocked = GetWorld()->LineTraceSingleByChannel(Hit,
		GetActorLocation() + FVector(0.f, 0.f, 40.f),
		P->GetActorLocation() + FVector(0.f, 0.f, 60.f),
		ECC_Visibility, Params);
	if (bBlocked) Threat *= 0.3f;

	return Threat;
}

void ACreature::StartGraze()
{
	Mode = ECreatureMode::Grazing;
	ModeEndTime = GetWorld()->GetTimeSeconds() + FMath::FRandRange(3.f, 8.f);

	if (AAIController* AI = Cast<AAIController>(GetController()))
	{
		AI->StopMovement();
	}
	if (Definition) GetCharacterMovement()->MaxWalkSpeed = Definition->WalkSpeed;
}

void ACreature::StartWander()
{
	FVector Dest;
	AAIController* AI = Cast<AAIController>(GetController());
	if (AI && PickNavPointAround(HomeLocation, Definition->WanderRadius, Dest))
	{
		Mode = ECreatureMode::Wandering;
		ModeEndTime = GetWorld()->GetTimeSeconds() + 15.f; // give up if it gets stuck
		GetCharacterMovement()->MaxWalkSpeed = Definition->WalkSpeed;
		AI->MoveToLocation(Dest, 50.f);
	}
	else
	{
		StartGraze();
	}
}

void ACreature::StartFlee(const FVector& ThreatLocation)
{
	Mode = ECreatureMode::Fleeing;
	GetCharacterMovement()->MaxWalkSpeed = Definition->RunSpeed;

	FVector Away = GetActorLocation() - ThreatLocation;
	Away.Z = 0.f;
	Away = Away.GetSafeNormal();
	if (Away.IsNearlyZero())
	{
		Away = FVector(FMath::FRandRange(-1.f, 1.f), FMath::FRandRange(-1.f, 1.f), 0.f).GetSafeNormal();
	}

	AAIController* AI = Cast<AAIController>(GetController());
	if (!AI) return;

	FVector Dest;
	const FVector Target = GetActorLocation() + Away * Definition->FleeDistance;
	if (PickNavPointAround(Target, 400.f, Dest) ||
		PickNavPointAround(GetActorLocation(), Definition->FleeDistance, Dest))
	{
		AI->MoveToLocation(Dest, 50.f);
	}
}

bool ACreature::PickNavPointAround(const FVector& Origin, float Radius, FVector& OutPoint) const
{
	UNavigationSystemV1* Nav = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld());
	if (!Nav) return false;

	FNavLocation Result;
	if (!Nav->GetRandomReachablePointInRadius(Origin, Radius, Result)) return false;

	OutPoint = Result.Location;
	return true;
}

bool ACreature::IsMoveIdle() const
{
	const AAIController* AI = Cast<AAIController>(GetController());
	return !AI || AI->GetMoveStatus() == EPathFollowingStatus::Idle;
}