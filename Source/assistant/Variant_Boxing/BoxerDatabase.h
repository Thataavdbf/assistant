// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "BoxerDatabase.generated.h"

class UBoxerStats;

/**
 * Database manager for all boxers in the game
 */
UCLASS(BlueprintType)
class UBoxerDatabase : public UObject
{
	GENERATED_BODY()

public:
	/** Get all boxers in a specific weight class */
	UFUNCTION(BlueprintCallable, Category = "Boxer Database")
	static TArray<UBoxerStats*> GetBoxersByWeightClass(EWeightClass WeightClass);

	/** Get all available boxers */
	UFUNCTION(BlueprintCallable, Category = "Boxer Database")
	static TArray<UBoxerStats*> GetAllBoxers();

	/** Get a random boxer from a weight class */
	UFUNCTION(BlueprintCallable, Category = "Boxer Database")
	static UBoxerStats* GetRandomBoxer(EWeightClass WeightClass);

	/** Get boxer by name */
	UFUNCTION(BlueprintCallable, Category = "Boxer Database")
	static UBoxerStats* GetBoxerByName(const FString& BoxerName);

private:
	/** Array of all boxer data assets */
	static TArray<TSoftObjectPtr<UBoxerStats>> AllBoxerAssets;

	/** Initialize the database if needed */
	static void InitializeDatabase();
};