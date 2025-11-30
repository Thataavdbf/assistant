// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "BoxerStats.generated.h"

UENUM(BlueprintType)
enum class EWeightClass : uint8
{
	Strawweight		UMETA(DisplayName = "Strawweight (105 lbs)"),
	Flyweight		UMETA(DisplayName = "Flyweight (112 lbs)"),
	Bantamweight	UMETA(DisplayName = "Bantamweight (118 lbs)"),
	Featherweight	UMETA(DisplayName = "Featherweight (126 lbs)"),
	Lightweight		UMETA(DisplayName = "Lightweight (135 lbs)"),
	Welterweight	UMETA(DisplayName = "Welterweight (147 lbs)")
};

/**
 * Data asset containing boxer statistics and attributes
 */
UCLASS()
class UBoxerStats : public UDataAsset
{
	GENERATED_BODY()

public:
	/** Boxer's name */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boxer Info")
	FString BoxerName;

	/** Boxer's nickname */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boxer Info")
	FString Nickname;

	/** Boxer's weight class */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boxer Info")
	EWeightClass WeightClass;

	/** Boxer's age */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boxer Info")
	int32 Age;

	/** Win-Loss-Draw record */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boxer Info")
	FString Record;

	/** Height in cm */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Physical")
	float Height;

	/** Reach in cm */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Physical")
	float Reach;

	// Offensive Stats
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Offensive", meta = (ClampMin = 0, ClampMax = 100))
	float JabPower = 50.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Offensive", meta = (ClampMin = 0, ClampMax = 100))
	float CrossPower = 60.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Offensive", meta = (ClampMin = 0, ClampMax = 100))
	float HookPower = 70.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Offensive", meta = (ClampMin = 0, ClampMax = 100))
	float UppercutPower = 80.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Offensive", meta = (ClampMin = 0, ClampMax = 100))
	float HandSpeed = 60.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Offensive", meta = (ClampMin = 0, ClampMax = 100))
	float PunchAccuracy = 70.0f;

	// Defensive Stats
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Defensive", meta = (ClampMin = 0, ClampMax = 100))
	float BlockSkill = 60.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Defensive", meta = (ClampMin = 0, ClampMax = 100))
	float DodgeAbility = 50.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Defensive", meta = (ClampMin = 0, ClampMax = 100))
	float Chin = 70.0f; // Ability to take punches

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Defensive", meta = (ClampMin = 0, ClampMax = 100))
	float Footwork = 60.0f;

	// Physical Stats
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Physical", meta = (ClampMin = 0, ClampMax = 100))
	float Stamina = 75.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Physical", meta = (ClampMin = 0, ClampMax = 100))
	float Strength = 65.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Physical", meta = (ClampMin = 0, ClampMax = 100))
	float Durability = 70.0f;

	// AI Behavior
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI Behavior", meta = (ClampMin = 0, ClampMax = 1))
	float AggressionLevel = 0.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI Behavior", meta = (ClampMin = 0, ClampMax = 1))
	float CounterPunchingTendency = 0.3f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI Behavior", meta = (ClampMin = 0, ClampMax = 1))
	float BodyShotTendency = 0.4f;

	// MetaHuman Reference (to be set manually)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Appearance")
	TSoftObjectPtr<class USkeletalMesh> MetaHumanMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Appearance")
	TSoftObjectPtr<class UAnimBlueprint> MetaHumanAnimBP;

public:
	/** Get overall boxer rating */
	UFUNCTION(BlueprintPure, Category = "Boxer Stats")
	float GetOverallRating() const;

	/** Get weight class name as string */
	UFUNCTION(BlueprintPure, Category = "Boxer Stats")
	FString GetWeightClassName() const;

	/** Get boxer's full display name */
	UFUNCTION(BlueprintPure, Category = "Boxer Stats")
	FString GetDisplayName() const;
};