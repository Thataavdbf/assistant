// Copyright Epic Games, Inc. All Rights Reserved.

#include "Variant_Boxing/Animation/AnimNotify_DodgeStart.h"
#include "Variant_Boxing/BoxingCharacter.h"

void UAnimNotify_DodgeStart::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation)
{
	if (!MeshComp)
		return;

	ABoxingCharacter* BoxingCharacter = Cast<ABoxingCharacter>(MeshComp->GetOwner());
	if (!BoxingCharacter)
		return;

	// Set dodge state - character becomes invulnerable
	// This would need to be implemented in the character class
	// BoxingCharacter->SetDodgeInvulnerability(true);
}

FString UAnimNotify_DodgeStart::GetNotifyName_Implementation() const
{
	return TEXT("DodgeStart");
}