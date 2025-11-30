// Copyright Epic Games, Inc. All Rights Reserved.

#include "Variant_Boxing/BoxingPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "Variant_Boxing/BoxingCharacter.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"

void ABoxingPlayerController::BeginPlay()
{
	Super::BeginPlay();

	// Add input mapping contexts
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		for (UInputMappingContext* MappingContext : DefaultMappingContexts)
		{
			if (MappingContext)
			{
				Subsystem->AddMappingContext(MappingContext, 0);
			}
		}
	}

	// Create mobile controls if needed
	if (ShouldUseTouchControls() && MobileControlsWidgetClass)
	{
		MobileControlsWidget = CreateWidget<UUserWidget>(this, MobileControlsWidgetClass);
		if (MobileControlsWidget)
		{
			MobileControlsWidget->AddToViewport();
		}
	}
}

void ABoxingPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
}

void ABoxingPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	// Set up respawn transform to current location if not set
	if (RespawnTransform.GetLocation().IsZero())
	{
		RespawnTransform = InPawn->GetActorTransform();
	}

	// Bind to pawn destruction
	if (InPawn)
	{
		InPawn->OnDestroyed.AddDynamic(this, &ABoxingPlayerController::OnPawnDestroyed);
	}
}

void ABoxingPlayerController::SetRespawnTransform(const FTransform& NewRespawn)
{
	RespawnTransform = NewRespawn;
}

void ABoxingPlayerController::OnPawnDestroyed(AActor* DestroyedActor)
{
	// Respawn character after a delay
	if (CharacterClass)
	{
		FTimerHandle RespawnTimer;
		GetWorldTimerManager().SetTimer(RespawnTimer, [this]()
		{
			FActorSpawnParameters SpawnParams;
			SpawnParams.Owner = this;
			SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

			ABoxingCharacter* NewCharacter = GetWorld()->SpawnActor<ABoxingCharacter>(CharacterClass, RespawnTransform, SpawnParams);
			if (NewCharacter)
			{
				Possess(NewCharacter);
			}
		}, 3.0f, false);
	}
}

bool ABoxingPlayerController::ShouldUseTouchControls() const
{
	return bForceTouchControls || GetWorld()->GetNetMode() == NM_Standalone;
}