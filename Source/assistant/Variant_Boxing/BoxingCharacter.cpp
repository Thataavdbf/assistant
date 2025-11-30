// Copyright Epic Games, Inc. All Rights Reserved.

#include "Variant_Boxing/BoxingCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/InputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/SpringArmComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Components/WidgetComponent.h"
#include "Variant_Combat/UI/CombatLifeBar.h"
#include "TimerManager.h"

DEFINE_LOG_CATEGORY(LogBoxingCharacter);

ABoxingCharacter::ABoxingCharacter()
{
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
		
	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true; // Character moves in the direction of input...	
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f); // ...at this rotation rate
	GetCharacterMovement()->JumpZVelocity = 700.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;

	// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f; // The camera follows at this distance behind the character	
	CameraBoom->bUsePawnControlRotation = true; // Rotate the arm based on the controller

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName); // Attach the camera to the end of the boom and let the boom adjust to match the controller orientation
	FollowCamera->bUsePawnControlRotation = false; // Camera does not rotate relative to arm

	// Create life bar widget component
	LifeBar = CreateDefaultSubobject<UWidgetComponent>(TEXT("LifeBar"));
	LifeBar->SetupAttachment(RootComponent);
	LifeBar->SetWidgetSpace(EWidgetSpace::Screen);
	LifeBar->SetDrawSize(FVector2D(200, 20));

	// Initialize health and stamina
	CurrentHealth = MaxHealth;
	CurrentStamina = MaxStamina;
}

void ABoxingCharacter::BeginPlay()
{
	Super::BeginPlay();

	// Add Input Mapping Context
	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			// Subsystem->AddMappingContext(BoxingMappingContext, 0);
		}
	}

	// Initialize life bar widget
	if (LifeBarWidget)
	{
		LifeBarWidget->SetLifePercent(CurrentHealth / MaxHealth);
		LifeBarWidget->SetFillColor(LifeBarColor);
	}

	// Start stamina regeneration
	GetWorldTimerManager().SetTimer(StaminaRegenTimer, this, &ABoxingCharacter::RegenerateStamina, 0.1f, true);
}

void ABoxingCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Update life bar
	if (LifeBarWidget)
	{
		LifeBarWidget->SetLifePercent(CurrentHealth / MaxHealth);
	}
}

void ABoxingCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
	{
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Triggered, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ABoxingCharacter::Move);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ABoxingCharacter::Look);

		// Boxing actions
		EnhancedInputComponent->BindAction(JabAction, ETriggerEvent::Started, this, &ABoxingCharacter::JabPressed);
		EnhancedInputComponent->BindAction(CrossAction, ETriggerEvent::Started, this, &ABoxingCharacter::CrossPressed);
		EnhancedInputComponent->BindAction(HookAction, ETriggerEvent::Started, this, &ABoxingCharacter::HookPressed);
		EnhancedInputComponent->BindAction(UppercutAction, ETriggerEvent::Started, this, &ABoxingCharacter::UppercutPressed);
		EnhancedInputComponent->BindAction(BlockAction, ETriggerEvent::Started, this, &ABoxingCharacter::BlockPressed);
		EnhancedInputComponent->BindAction(BlockAction, ETriggerEvent::Completed, this, &ABoxingCharacter::BlockReleased);
		EnhancedInputComponent->BindAction(DodgeAction, ETriggerEvent::Started, this, &ABoxingCharacter::DodgePressed);
	}
}

void ABoxingCharacter::Move(const FInputActionValue& Value)
{
	FVector2D MovementVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		// Find out which way is forward
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// Get forward vector
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	
		// Get right vector 
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		// Add movement 
		AddMovementInput(ForwardDirection, MovementVector.Y);
		AddMovementInput(RightDirection, MovementVector.X);
	}
}

void ABoxingCharacter::Look(const FInputActionValue& Value)
{
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		// Add yaw and pitch input to controller
		AddControllerYawInput(LookAxisVector.X);
		AddControllerPitchInput(LookAxisVector.Y);
	}
}

void ABoxingCharacter::JabPressed()
{
	DoJab();
}

void ABoxingCharacter::CrossPressed()
{
	DoCross();
}

void ABoxingCharacter::HookPressed()
{
	DoHook();
}

void ABoxingCharacter::UppercutPressed()
{
	DoUppercut();
}

void ABoxingCharacter::BlockPressed()
{
	DoBlockStart();
}

void ABoxingCharacter::BlockReleased()
{
	DoBlockEnd();
}

void ABoxingCharacter::DodgePressed()
{
	DoDodge();
}

void ABoxingCharacter::DoMove(float Right, float Forward)
{
	if (Controller != nullptr)
	{
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		AddMovementInput(ForwardDirection, Forward);
		AddMovementInput(RightDirection, Right);
	}
}

void ABoxingCharacter::DoLook(float Yaw, float Pitch)
{
	if (Controller != nullptr)
	{
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}
}

void ABoxingCharacter::DoJab()
{
	if (bIsAttacking || bIsDodging || !HasEnoughStamina(AttackStaminaCost))
		return;

	Jab();
}

void ABoxingCharacter::DoCross()
{
	if (bIsAttacking || bIsDodging || !HasEnoughStamina(AttackStaminaCost))
		return;

	Cross();
}

void ABoxingCharacter::DoHook()
{
	if (bIsAttacking || bIsDodging || !HasEnoughStamina(AttackStaminaCost))
		return;

	Hook();
}

void ABoxingCharacter::DoUppercut()
{
	if (bIsAttacking || bIsDodging || !HasEnoughStamina(AttackStaminaCost))
		return;

	Uppercut();
}

void ABoxingCharacter::DoBlockStart()
{
	if (bIsAttacking || bIsDodging)
		return;

	bIsBlocking = true;
}

void ABoxingCharacter::DoBlockEnd()
{
	bIsBlocking = false;
}

void ABoxingCharacter::DoDodge()
{
	if (bIsAttacking || bIsDodging || !HasEnoughStamina(DodgeStaminaCost))
		return;

	Dodge();
}

void ABoxingCharacter::Jab()
{
	if (!JabMontage)
		return;

	bIsAttacking = true;
	ConsumeStamina(AttackStaminaCost);
	
	PlayAnimMontage(JabMontage);
}

void ABoxingCharacter::Cross()
{
	if (!CrossMontage)
		return;

	bIsAttacking = true;
	ConsumeStamina(AttackStaminaCost);
	
	PlayAnimMontage(CrossMontage);
}

void ABoxingCharacter::Hook()
{
	if (!HookMontage)
		return;

	bIsAttacking = true;
	ConsumeStamina(AttackStaminaCost);
	
	PlayAnimMontage(HookMontage);
}

void ABoxingCharacter::Uppercut()
{
	if (!UppercutMontage)
		return;

	bIsAttacking = true;
	ConsumeStamina(AttackStaminaCost);
	
	PlayAnimMontage(UppercutMontage);
}

void ABoxingCharacter::Dodge()
{
	if (!DodgeMontage)
		return;

	bIsDodging = true;
	ConsumeStamina(DodgeStaminaCost);
	
	PlayAnimMontage(DodgeMontage);
}

void ABoxingCharacter::AttackMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
	bIsAttacking = false;
}

void ABoxingCharacter::RegenerateStamina()
{
	if (CurrentStamina < MaxStamina && !bIsBlocking && !bIsAttacking)
	{
		CurrentStamina = FMath::Min(CurrentStamina + StaminaRegenRate * 0.1f, MaxStamina);
		bHasStamina = true;
	}
}

bool ABoxingCharacter::HasEnoughStamina(float RequiredStamina)
{
	return CurrentStamina >= RequiredStamina;
}

void ABoxingCharacter::ConsumeStamina(float Amount)
{
	CurrentStamina = FMath::Max(CurrentStamina - Amount, 0.0f);
	
	if (CurrentStamina <= 0.0f)
	{
		bHasStamina = false;
		StaminaDepleted();
	}
}

void ABoxingCharacter::DoAttackTrace(FName DamageSourceBone)
{
	// Implementation for attack tracing
	FVector StartLocation = GetActorLocation();
	FVector EndLocation = StartLocation + GetActorForwardVector() * PunchTraceDistance;

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);

	FHitResult HitResult;
	if (GetWorld()->SweepSingleByChannel(HitResult, StartLocation, EndLocation, FQuat::Identity, ECC_Pawn, FCollisionShape::MakeSphere(PunchTraceRadius), QueryParams))
	{
		if (AActor* HitActor = HitResult.GetActor())
		{
			// Apply damage to hit actor
			FVector DamageImpulse = GetActorForwardVector() * PunchKnockbackImpulse;
			ApplyDamage(JabDamage, this, HitResult.ImpactPoint, DamageImpulse);
		}
	}
}

void ABoxingCharacter::CheckCombo()
{
	// Boxing doesn't typically use combos like other fighting games
}

void ABoxingCharacter::CheckChargedAttack()
{
	// Boxing doesn't typically use charged attacks
}

void ABoxingCharacter::ApplyDamage(float Damage, AActor* DamageCauser, const FVector& DamageLocation, const FVector& DamageImpulse)
{
	if (bIsBlocking)
	{
		Damage *= 0.1f; // Block reduces damage to 10%
	}

	CurrentHealth = FMath::Max(CurrentHealth - Damage, 0.0f);
	
	if (CurrentHealth <= 0.0f)
	{
		HandleDeath();
	}

	ReceivedDamage(Damage, DamageLocation, DamageImpulse);
}

void ABoxingCharacter::HandleDeath()
{
	// Handle death - knockout
	UE_LOG(LogBoxingCharacter, Log, TEXT("Boxing character has been knocked out!"));
}

void ABoxingCharacter::ApplyHealing(float Healing, AActor* Healer)
{
	CurrentHealth = FMath::Min(CurrentHealth + Healing, MaxHealth);
}

void ABoxingCharacter::NotifyDanger(const FVector& DangerLocation, AActor* DangerSource)
{
	// React to incoming attacks - could trigger dodge or block
}

float ABoxingCharacter::TakeDamage(float Damage, struct FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	const float ActualDamage = Super::TakeDamage(Damage, DamageEvent, EventInstigator, DamageCauser);
	
	if (ActualDamage > 0.f)
	{
		ApplyDamage(ActualDamage, DamageCauser, GetActorLocation(), FVector::ZeroVector);
	}

	return ActualDamage;
}

void ABoxingCharacter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	
	GetWorldTimerManager().ClearTimer(StaminaRegenTimer);
}

void ABoxingCharacter::NotifyControllerChanged()
{
	Super::NotifyControllerChanged();

	// Add Input Mapping Context
	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			// Subsystem->AddMappingContext(BoxingMappingContext, 0);
		}
	}
}