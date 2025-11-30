// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "AnimNotify_DodgeEnd.generated.h"

/**
 * Animation notify for dodge end
 * Removes invulnerability after dodge
 */
UCLASS()
class UAnimNotify_DodgeEnd : public UAnimNotify
{
	GENERATED_BODY()

public:

	// Called when the notify is triggered
	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation) override;

	// Get a description for debugging
	virtual FString GetNotifyName_Implementation() const override;
};