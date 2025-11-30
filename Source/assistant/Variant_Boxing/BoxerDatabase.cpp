// Copyright Epic Games, Inc. All Rights Reserved.

#include "Variant_Boxing/BoxerDatabase.h"
#include "Variant_Boxing/BoxerStats.h"
#include "Engine/AssetManager.h"
#include "UObject/ConstructorHelpers.h"

TArray<TSoftObjectPtr<UBoxerStats>> UBoxerDatabase::AllBoxerAssets;

void UBoxerDatabase::InitializeDatabase()
{
	if (AllBoxerAssets.Num() > 0)
		return;

	// Initialize with all boxer data assets
	AllBoxerAssets.Add(TSoftObjectPtr<UBoxerStats>(TEXT("/Game/Data/Boxers/DA_Strawweight_Boxer1")));
	AllBoxerAssets.Add(TSoftObjectPtr<UBoxerStats>(TEXT("/Game/Data/Boxers/DA_Strawweight_Boxer2")));
	AllBoxerAssets.Add(TSoftObjectPtr<UBoxerStats>(TEXT("/Game/Data/Boxers/DA_Flyweight_Boxer1")));
	AllBoxerAssets.Add(TSoftObjectPtr<UBoxerStats>(TEXT("/Game/Data/Boxers/DA_Flyweight_Boxer2")));
	AllBoxerAssets.Add(TSoftObjectPtr<UBoxerStats>(TEXT("/Game/Data/Boxers/DA_Bantamweight_Boxer1")));
	AllBoxerAssets.Add(TSoftObjectPtr<UBoxerStats>(TEXT("/Game/Data/Boxers/DA_Bantamweight_Boxer2")));
	AllBoxerAssets.Add(TSoftObjectPtr<UBoxerStats>(TEXT("/Game/Data/Boxers/DA_Featherweight_Boxer1")));
	AllBoxerAssets.Add(TSoftObjectPtr<UBoxerStats>(TEXT("/Game/Data/Boxers/DA_Featherweight_Boxer2")));
	AllBoxerAssets.Add(TSoftObjectPtr<UBoxerStats>(TEXT("/Game/Data/Boxers/DA_Lightweight_Boxer1")));
	AllBoxerAssets.Add(TSoftObjectPtr<UBoxerStats>(TEXT("/Game/Data/Boxers/DA_Lightweight_Boxer2")));
	AllBoxerAssets.Add(TSoftObjectPtr<UBoxerStats>(TEXT("/Game/Data/Boxers/DA_Welterweight_Boxer1")));
	AllBoxerAssets.Add(TSoftObjectPtr<UBoxerStats>(TEXT("/Game/Data/Boxers/DA_Welterweight_Boxer2")));
}

TArray<UBoxerStats*> UBoxerDatabase::GetBoxersByWeightClass(EWeightClass WeightClass)
{
	InitializeDatabase();

	TArray<UBoxerStats*> Result;
	
	for (const TSoftObjectPtr<UBoxerStats>& AssetPtr : AllBoxerAssets)
	{
		if (UBoxerStats* BoxerStats = AssetPtr.LoadSynchronous())
		{
			if (BoxerStats->WeightClass == WeightClass)
			{
				Result.Add(BoxerStats);
			}
		}
	}

	return Result;
}

TArray<UBoxerStats*> UBoxerDatabase::GetAllBoxers()
{
	InitializeDatabase();

	TArray<UBoxerStats*> Result;
	
	for (const TSoftObjectPtr<UBoxerStats>& AssetPtr : AllBoxerAssets)
	{
		if (UBoxerStats* BoxerStats = AssetPtr.LoadSynchronous())
		{
			Result.Add(BoxerStats);
		}
	}

	return Result;
}

UBoxerStats* UBoxerDatabase::GetRandomBoxer(EWeightClass WeightClass)
{
	TArray<UBoxerStats*> BoxersInClass = GetBoxersByWeightClass(WeightClass);
	
	if (BoxersInClass.Num() > 0)
	{
		int32 RandomIndex = FMath::RandRange(0, BoxersInClass.Num() - 1);
		return BoxersInClass[RandomIndex];
	}

	return nullptr;
}

UBoxerStats* UBoxerDatabase::GetBoxerByName(const FString& BoxerName)
{
	InitializeDatabase();

	for (const TSoftObjectPtr<UBoxerStats>& AssetPtr : AllBoxerAssets)
	{
		if (UBoxerStats* BoxerStats = AssetPtr.LoadSynchronous())
		{
			if (BoxerStats->BoxerName == BoxerName)
			{
				return BoxerStats;
			}
		}
	}

	return nullptr;
}