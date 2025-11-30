// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "AnimNotify_PunchImpact.generated.h"

/**
 * Animation notify for punch impact
 * Triggers damage detection at the point of punch impact
 */
UCLASS()
class UAnimNotify_PunchImpact : public UAnimNotify
{
	GENERATED_BODY()

public:

	/** Damage amount for this punch */
	UPROPERTY(EditAnywhere, Category="Punch")
	float Damage = 10.0f;

	/** Knockback impulse for this punch */
	UPROPERTY(EditAnywhere, Category="Punch")
	float KnockbackImpulse = 200.0f;

	/** Socket or bone name to trace from */
	UPROPERTY(EditAnywhere, Category="Punch")
	FName TraceSocket = TEXT("hand_r");

public:

	// Called when the notify is triggered
	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation) override;

	// Get a description for debugging
	virtual FString GetNotifyName_Implementation() const override;
};