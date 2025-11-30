// Copyright Epic Games, Inc. All Rights Reserved.

#include "Variant_Boxing/Animation/AnimNotify_PunchImpact.h"
#include "Variant_Boxing/BoxingCharacter.h"
#include "Engine/World.h"
#include "Kismet/KismetSystemLibrary.h"

void UAnimNotify_PunchImpact::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation)
{
	if (!MeshComp)
		return;

	ABoxingCharacter* BoxingCharacter = Cast<ABoxingCharacter>(MeshComp->GetOwner());
	if (!BoxingCharacter)
		return;

	// Get socket location for trace start
	FVector TraceStart = MeshComp->GetSocketLocation(TraceSocket);
	FVector TraceEnd = TraceStart + MeshComp->GetForwardVector() * 100.0f;

	// Perform sphere trace for punch impact
	TArray<FHitResult> HitResults;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(BoxingCharacter);

	bool bHit = GetWorld()->SweepMultiByChannel(
		HitResults,
		TraceStart,
		TraceEnd,
		FQuat::Identity,
		ECC_Pawn,
		FCollisionShape::MakeSphere(30.0f),
		QueryParams
	);

	if (bHit)
	{
		for (const FHitResult& Hit : HitResults)
		{
			ABoxingCharacter* HitCharacter = Cast<ABoxingCharacter>(Hit.GetActor());
			if (HitCharacter && HitCharacter != BoxingCharacter)
			{
				// Apply damage and knockback
				FVector DamageImpulse = (Hit.ImpactPoint - BoxingCharacter->GetActorLocation()).GetSafeNormal() * KnockbackImpulse;
				HitCharacter->ApplyDamage(Damage, BoxingCharacter, Hit.ImpactPoint, DamageImpulse);
				
				// Trigger visual effects
				BoxingCharacter->DealtDamage(Damage, Hit.ImpactPoint);
				break; // Only hit first character
			}
		}
	}
}

FString UAnimNotify_PunchImpact::GetNotifyName_Implementation() const
{
	return TEXT("PunchImpact");
}