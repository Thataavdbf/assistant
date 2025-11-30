// Copyright Epic Games, Inc. All Rights Reserved.

#include "Variant_Boxing/BoxingAIController.h"
#include "Variant_Boxing/BoxingCharacter.h"
#include "StateTreeComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Character.h"
#include "Engine/World.h"
#include "TimerManager.h"

ABoxingAIController::ABoxingAIController()
{
	StateTreeAI = CreateDefaultSubobject<UStateTreeAIComponent>(TEXT("StateTreeAI"));
	PrimaryActorTick.bCanEverTick = true;
}

void ABoxingAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	BoxingCharacter = Cast<ABoxingCharacter>(InPawn);
	if (BoxingCharacter)
	{
		FindPlayer();
	}
}

void ABoxingAIController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!BoxingCharacter || !PlayerCharacter)
	{
		FindPlayer();
		return;
	}

	DecideAction();
}

void ABoxingAIController::FindPlayer()
{
	// Find the player character
	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
	if (PlayerPawn)
	{
		PlayerCharacter = Cast<ABoxingCharacter>(PlayerPawn);
	}
}

void ABoxingAIController::DecideAction()
{
	if (!BoxingCharacter || !PlayerCharacter)
		return;

	float DistanceToPlayer = GetDistanceToPlayer();

	// If player is attacking, try to block or dodge
	if (PlayerCharacter->IsAttacking())
	{
		float RandomValue = FMath::FRand();
		if (RandomValue < BlockChance)
		{
			TryBlock();
		}
		else if (RandomValue < BlockChance + DodgeChance)
		{
			TryDodge();
		}
		return;
	}

	// If in attack range and can attack, perform attack
	if (IsPlayerInRange() && CanAttack())
	{
		PerformAttack();
		return;
	}

	// Move to maintain preferred distance
	if (DistanceToPlayer > PreferredDistance + 50.0f)
	{
		MoveToPlayer();
	}
	else if (DistanceToPlayer < PreferredDistance - 50.0f)
	{
		MoveAwayFromPlayer();
	}
}

void ABoxingAIController::MoveToPlayer()
{
	if (!PlayerCharacter)
		return;

	// Simple move towards player
	FVector PlayerLocation = PlayerCharacter->GetActorLocation();
	FVector CurrentLocation = BoxingCharacter->GetActorLocation();
	FVector Direction = (PlayerLocation - CurrentLocation).GetSafeNormal();

	// Move in that direction
	BoxingCharacter->AddMovementInput(Direction, 1.0f);
}

void ABoxingAIController::MoveAwayFromPlayer()
{
	if (!PlayerCharacter)
		return;

	// Simple move away from player
	FVector PlayerLocation = PlayerCharacter->GetActorLocation();
	FVector CurrentLocation = BoxingCharacter->GetActorLocation();
	FVector Direction = (CurrentLocation - PlayerLocation).GetSafeNormal();

	// Move in that direction
	BoxingCharacter->AddMovementInput(Direction, 1.0f);
}

void ABoxingAIController::PerformAttack()
{
	if (!BoxingCharacter || !CanAttack())
		return;

	// Choose a random attack type
	int32 AttackType = FMath::RandRange(0, 3);

	switch (AttackType)
	{
	case 0:
		BoxingCharacter->DoJab();
		break;
	case 1:
		BoxingCharacter->DoCross();
		break;
	case 2:
		BoxingCharacter->DoHook();
		break;
	case 3:
		BoxingCharacter->DoUppercut();
		break;
	}

	ResetAttackCooldown();
}

void ABoxingAIController::TryBlock()
{
	if (!BoxingCharacter)
		return;

	BoxingCharacter->DoBlockStart();
}

void ABoxingAIController::TryDodge()
{
	if (!BoxingCharacter)
		return;

	BoxingCharacter->DoDodge();
}

float ABoxingAIController::GetDistanceToPlayer() const
{
	if (!BoxingCharacter || !PlayerCharacter)
		return 0.0f;

	return FVector::Dist(BoxingCharacter->GetActorLocation(), PlayerCharacter->GetActorLocation());
}

bool ABoxingAIController::CanAttack() const
{
	if (!BoxingCharacter)
		return false;

	return !BoxingCharacter->IsAttacking() && 
		   !BoxingCharacter->IsDodging() && 
		   BoxingCharacter->GetCurrentStamina() > 20.0f;
}

bool ABoxingAIController::IsPlayerInRange() const
{
	return GetDistanceToPlayer() <= AttackRange;
}

void ABoxingAIController::ResetAttackCooldown()
{
	GetWorldTimerManager().SetTimer(AttackCooldownTimer, [this]()
	{
		// Cooldown finished
	}, AttackCooldown, false);
}