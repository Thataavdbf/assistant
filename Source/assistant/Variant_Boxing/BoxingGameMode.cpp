// Copyright Epic Games, Inc. All Rights Reserved.

#include "Variant_Boxing/BoxingGameMode.h"
#include "TimerManager.h"

ABoxingGameMode::ABoxingGameMode()
{
	PrimaryActorTick.bCanEverTick = true;
	TimeRemainingInRound = RoundDuration;
}

void ABoxingGameMode::BeginPlay()
{
	Super::BeginPlay();
	StartNewRound();
}

void ABoxingGameMode::StartNewRound()
{
	bIsBreakTime = false;
	TimeRemainingInRound = RoundDuration;
	
	GetWorldTimerManager().SetTimer(
		RoundTimer,
		this,
		&ABoxingGameMode::EndRound,
		RoundDuration,
		false
	);
}

void ABoxingGameMode::EndRound()
{
	if (CurrentRound >= RoundsPerMatch)
	{
		// Match ended - determine winner
		UE_LOG(LogTemp, Log, TEXT("Boxing match ended after %d rounds"), RoundsPerMatch);
		return;
	}

	StartBreak();
}

void ABoxingGameMode::StartBreak()
{
	bIsBreakTime = true;
	CurrentRound++;
	
	GetWorldTimerManager().SetTimer(
		RoundTimer,
		this,
		&ABoxingGameMode::StartNewRound,
		BreakDuration,
		false
	);
}