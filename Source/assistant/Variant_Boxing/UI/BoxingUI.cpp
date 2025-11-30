// Copyright Epic Games, Inc. All Rights Reserved.

#include "Variant_Boxing/UI/BoxingUI.h"
#include "Variant_Boxing/BoxingCharacter.h"
#include "Variant_Boxing/BoxingGameMode.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Character.h"

void UBoxingUI::NativeConstruct()
{
	Super::NativeConstruct();
	FindReferences();
}

void UBoxingUI::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	UpdateUI();
}

void UBoxingUI::FindReferences()
{
	// Find player character
	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
	if (PlayerPawn)
	{
		PlayerCharacter = Cast<ABoxingCharacter>(PlayerPawn);
	}

	// Find game mode
	AGameModeBase* GM = UGameplayStatics::GetGameMode(this);
	if (GM)
	{
		GameMode = Cast<ABoxingGameMode>(GM);
	}

	// Find opponent character (would need to be set up in game mode or level)
	// For now, we'll leave this as null and it can be set from the game mode
}

void UBoxingUI::UpdateUI()
{
	// Update player health and stamina
	if (PlayerCharacter)
	{
		float PlayerHealthPercent = PlayerCharacter->GetCurrentHealth() / 100.0f;
		float PlayerStaminaPercent = PlayerCharacter->GetCurrentStamina() / 100.0f;
		
		SetPlayerHealth(PlayerHealthPercent);
		SetPlayerStamina(PlayerStaminaPercent);
	}

	// Update opponent health and stamina
	if (OpponentCharacter)
	{
		float OpponentHealthPercent = OpponentCharacter->GetCurrentHealth() / 100.0f;
		float OpponentStaminaPercent = OpponentCharacter->GetCurrentStamina() / 100.0f;
		
		SetOpponentHealth(OpponentHealthPercent);
		SetOpponentStamina(OpponentStaminaPercent);
	}

	// Update round information
	if (GameMode)
	{
		// These would need to be implemented in the game mode
		// SetRoundTimer(GameMode->GetTimeRemainingInRound());
		// SetCurrentRound(GameMode->GetCurrentRound());
		// SetTotalRounds(GameMode->GetRoundsPerMatch());
	}
}