// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "BoxingGameMode.generated.h"

UCLASS()
class ABoxingGameMode : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	ABoxingGameMode();

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Boxing")
	int32 RoundsPerMatch = 12;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Boxing")
	float RoundDuration = 180.0f; // 3 minutes

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Boxing")
	float BreakDuration = 60.0f; // 1 minute

	UFUNCTION(BlueprintCallable, Category = "Boxing")
	void StartNewRound();

	UFUNCTION(BlueprintCallable, Category = "Boxing")
	void EndRound();

	UFUNCTION(BlueprintCallable, Category = "Boxing")
	void StartBreak();

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Boxing", meta = (AllowPrivateAccess = "true"))
	int32 CurrentRound = 1;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Boxing", meta = (AllowPrivateAccess = "true"))
	float TimeRemainingInRound = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Boxing", meta = (AllowPrivateAccess = "true"))
	bool bIsBreakTime = false;

	FTimerHandle RoundTimer;
};