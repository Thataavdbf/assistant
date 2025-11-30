// Copyright Epic Games, Inc. All Rights Reserved.

#include "Variant_Boxing/BoxerStats.h"

FString UBoxerStats::GetWeightClassName() const
{
	switch (WeightClass)
	{
	case EWeightClass::Strawweight:
		return TEXT("Strawweight");
	case EWeightClass::Flyweight:
		return TEXT("Flyweight");
	case EWeightClass::Bantamweight:
		return TEXT("Bantamweight");
	case EWeightClass::Featherweight:
		return TEXT("Featherweight");
	case EWeightClass::Lightweight:
		return TEXT("Lightweight");
	case EWeightClass::Welterweight:
		return TEXT("Welterweight");
	default:
		return TEXT("Unknown");
	}
}

float UBoxerStats::GetOverallRating() const
{
	return (JabPower + CrossPower + HookPower + UppercutPower + 
			HandSpeed + PunchAccuracy + BlockSkill + DodgeAbility + 
			Chin + Footwork + Stamina + Strength + Durability) / 13.0f;
}

FString UBoxerStats::GetDisplayName() const
{
	if (Nickname.IsEmpty())
	{
		return BoxerName;
	}
	return FString::Printf(TEXT("\"%s\" %s"), *Nickname, *BoxerName);
}