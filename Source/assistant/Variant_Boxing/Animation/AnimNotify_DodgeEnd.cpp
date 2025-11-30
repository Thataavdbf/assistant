// Copyright Epic Games, Inc. All Rights Reserved.

#include "Variant_Boxing/Animation/AnimNotify_DodgeEnd.h"
#include "Variant_Boxing/BoxingCharacter.h"

void UAnimNotify_DodgeEnd::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation)
{
	if (!MeshComp)
		return;

	ABoxingCharacter* BoxingCharacter = Cast<ABoxingCharacter>(MeshComp->GetOwner());
	if (!BoxingCharacter)
		return;

	// Remove dodge state - character becomes vulnerable again
	// This would need to be implemented in the character class
	// BoxingCharacter->SetDodgeInvulnerability(false);
}

FString UAnimNotify_DodgeEnd::GetNotifyName_Implementation() const
{
	return TEXT("DodgeEnd");
}