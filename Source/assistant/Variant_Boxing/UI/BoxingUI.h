// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "BoxingUI.generated.h"

class ABoxingCharacter;
class ABoxingGameMode;

/**
 * Main UI widget for boxing game
 * Displays health bars, stamina bars, round timer, and round information
 */
UCLASS()
class UBoxingUI : public UUserWidget
{
	GENERATED_BODY()

public:

	/** Sets the player health percentage */
	UFUNCTION(BlueprintImplementableEvent, Category="Boxing UI")
	void SetPlayerHealth(float Percent);

	/** Sets the opponent health percentage */
	UFUNCTION(BlueprintImplementableEvent, Category="Boxing UI")
	void SetOpponentHealth(float Percent);

	/** Sets the player stamina percentage */
	UFUNCTION(BlueprintImplementableEvent, Category="Boxing UI")
	void SetPlayerStamina(float Percent);

	/** Sets the opponent stamina percentage */
	UFUNCTION(BlueprintImplementableEvent, Category="Boxing UI")
	void SetOpponentStamina(float Percent);

	/** Sets the round timer display */
	UFUNCTION(BlueprintImplementableEvent, Category="Boxing UI")
	void SetRoundTimer(float TimeRemaining);

	/** Sets the current round number */
	UFUNCTION(BlueprintImplementableEvent, Category="Boxing UI")
	void SetCurrentRound(int32 Round);

	/** Sets the total rounds */
	UFUNCTION(BlueprintImplementableEvent, Category="Boxing UI")
	void SetTotalRounds(int32 TotalRounds);

	/** Shows break time UI */
	UFUNCTION(BlueprintImplementableEvent, Category="Boxing UI")
	void ShowBreakTime();

	/** Shows fight time UI */
	UFUNCTION(BlueprintImplementableEvent, Category="Boxing UI")
	void ShowFightTime();

	/** Shows knockout result */
	UFUNCTION(BlueprintImplementableEvent, Category="Boxing UI")
	void ShowKnockout(bool bPlayerWon);

	/** Shows decision result */
	UFUNCTION(BlueprintImplementableEvent, Category="Boxing UI")
	void ShowDecision(bool bPlayerWon);

protected:

	/** Reference to player character */
	UPROPERTY(BlueprintReadOnly, Category="Boxing UI")
	TObjectPtr<ABoxingCharacter> PlayerCharacter;

	/** Reference to opponent character */
	UPROPERTY(BlueprintReadOnly, Category="Boxing UI")
	TObjectPtr<ABoxingCharacter> OpponentCharacter;

	/** Reference to game mode */
	UPROPERTY(BlueprintReadOnly, Category="Boxing UI")
	TObjectPtr<ABoxingGameMode> GameMode;

protected:

	/** Widget initialization */
	virtual void NativeConstruct() override;

	/** Widget tick for updating UI */
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

private:

	/** Find references to characters and game mode */
	void FindReferences();

	/** Update all UI elements */
	void UpdateUI();
};