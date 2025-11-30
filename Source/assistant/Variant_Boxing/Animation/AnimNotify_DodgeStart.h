// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "AnimNotify_DodgeStart.generated.h"

/**
 * Animation notify for dodge start
 * Makes character invulnerable during dodge
 */
UCLASS()
class UAnimNotify_DodgeStart : public UAnimNotify
{
	GENERATED_BODY()

public:

	// Called when the notify is triggered
	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation) override;

	// Get a description for debugging
	virtual FString GetNotifyName_Implementation() const override;
};