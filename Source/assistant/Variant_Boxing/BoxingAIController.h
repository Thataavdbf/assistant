// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "BoxingAIController.generated.h"

class UStateTreeAIComponent;
class ABoxingCharacter;

/**
 * AI Controller for boxing opponents
 * Uses StateTree for AI behavior
 */
UCLASS()
class ABoxingAIController : public AAIController
{
	GENERATED_BODY()

	/** StateTree Component */
	UPROPERTY(VisibleAnywhere, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UStateTreeAIComponent* StateTreeAI;

	/** Distance at which AI will start attacking */
	UPROPERTY(EditAnywhere, Category="Boxing AI", meta = (ClampMin = 0, ClampMax = 500, Units="cm"))
	float AttackRange = 150.0f;

	/** Distance at which AI will try to maintain from player */
	UPROPERTY(EditAnywhere, Category="Boxing AI", meta = (ClampMin = 0, ClampMax = 500, Units="cm"))
	float PreferredDistance = 200.0f;

	/** Chance to block when player attacks (0-1) */
	UPROPERTY(EditAnywhere, Category="Boxing AI", meta = (ClampMin = 0, ClampMax = 1))
	float BlockChance = 0.6f;

	/** Chance to dodge when player attacks (0-1) */
	UPROPERTY(EditAnywhere, Category="Boxing AI", meta = (ClampMin = 0, ClampMax = 1))
	float DodgeChance = 0.3f;

	/** Time between AI attacks */
	UPROPERTY(EditAnywhere, Category="Boxing AI", meta = (ClampMin = 0, ClampMax = 10, Units="s"))
	float AttackCooldown = 2.0f;

	/** Reference to the controlled boxing character */
	UPROPERTY(VisibleAnywhere, Category="Boxing AI")
	TObjectPtr<ABoxingCharacter> BoxingCharacter;

	/** Reference to the player character */
	UPROPERTY(VisibleAnywhere, Category="Boxing AI")
	TObjectPtr<ABoxingCharacter> PlayerCharacter;

	/** Timer for attack cooldown */
	FTimerHandle AttackCooldownTimer;

public:

	/** Constructor */
	ABoxingAIController();

protected:

	/** Called when AI possesses a pawn */
	virtual void OnPossess(APawn* InPawn) override;

	/** Called every frame */
	virtual void Tick(float DeltaTime) override;

	/** Find the player character */
	void FindPlayer();

	/** Decide what action to take */
	void DecideAction();

	/** Move towards player */
	void MoveToPlayer();

	/** Move away from player */
	void MoveAwayFromPlayer();

	/** Perform a random attack */
	void PerformAttack();

	/** Try to block incoming attack */
	void TryBlock();

	/** Try to dodge incoming attack */
	void TryDodge();

public:

	/** Get distance to player */
	UFUNCTION(BlueprintPure, Category="Boxing AI")
	float GetDistanceToPlayer() const;

	/** Check if AI can attack */
	UFUNCTION(BlueprintPure, Category="Boxing AI")
	bool CanAttack() const;

	/** Check if player is in attack range */
	UFUNCTION(BlueprintPure, Category="Boxing AI")
	bool IsPlayerInRange() const;

	/** Reset attack cooldown */
	UFUNCTION(BlueprintCallable, Category="Boxing AI")
	void ResetAttackCooldown();
};