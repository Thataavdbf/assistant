// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Variant_Combat/Interfaces/CombatAttacker.h"
#include "Variant_Combat/Interfaces/CombatDamageable.h"
#include "Animation/AnimInstance.h"
#include "BoxingCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputAction;
struct FInputActionValue;
class UCombatLifeBar;
class UWidgetComponent;

DECLARE_LOG_CATEGORY_EXTERN(LogBoxingCharacter, Log, All);

/**
 * Boxing Character with specific boxing mechanics:
 * - Jab, Cross, Hook, Uppercut attacks
 * - Blocking and dodging
 * - Stamina system
 * - Health management
 */
UCLASS()
class ABoxingCharacter : public ACharacter, public ICombatAttacker, public ICombatDamageable
{
	GENERATED_BODY()

	/** Camera boom positioning the camera behind the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;

	/** Follow camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;

	/** Life bar widget component */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	UWidgetComponent* LifeBar;
	
protected:

	/** Jump Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	UInputAction* JumpAction;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	UInputAction* MoveAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	UInputAction* LookAction;

	/** Jab Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	UInputAction* JabAction;

	/** Cross Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	UInputAction* CrossAction;

	/** Hook Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	UInputAction* HookAction;

	/** Uppercut Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	UInputAction* UppercutAction;

	/** Block Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	UInputAction* BlockAction;

	/** Dodge Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	UInputAction* DodgeAction;

	/** Max amount of HP the character will have */
	UPROPERTY(EditAnywhere, Category="Boxing", meta = (ClampMin = 0, ClampMax = 100))
	float MaxHealth = 100.0f;

	/** Current amount of HP the character has */
	UPROPERTY(VisibleAnywhere, Category="Boxing")
	float CurrentHealth = 100.0f;

	/** Max amount of stamina the character will have */
	UPROPERTY(EditAnywhere, Category="Boxing", meta = (ClampMin = 0, ClampMax = 100))
	float MaxStamina = 100.0f;

	/** Current amount of stamina the character has */
	UPROPERTY(VisibleAnywhere, Category="Boxing")
	float CurrentStamina = 100.0f;

	/** Stamina drain rate for attacks */
	UPROPERTY(EditAnywhere, Category="Boxing", meta = (ClampMin = 0, ClampMax = 10))
	float AttackStaminaCost = 10.0f;

	/** Stamina drain rate for blocking */
	UPROPERTY(EditAnywhere, Category="Boxing", meta = (ClampMin = 0, ClampMax = 10))
	float BlockStaminaDrain = 5.0f;

	/** Stamina drain rate for dodging */
	UPROPERTY(EditAnywhere, Category="Boxing", meta = (ClampMin = 0, ClampMax = 50))
	float DodgeStaminaCost = 25.0f;

	/** Stamina regeneration rate */
	UPROPERTY(EditAnywhere, Category="Boxing", meta = (ClampMin = 0, ClampMax = 20))
	float StaminaRegenRate = 10.0f;

	/** Life bar widget fill color */
	UPROPERTY(EditAnywhere, Category="Boxing")
	FLinearColor LifeBarColor;

	/** Pointer to the life bar widget */
	UPROPERTY(EditAnywhere, Category="Boxing")
	TObjectPtr<UCombatLifeBar> LifeBarWidget;

	/** Distance ahead of the character that punch collision traces will extend */
	UPROPERTY(EditAnywhere, Category="Boxing|Attack", meta = (ClampMin = 0, ClampMax = 500, Units="cm"))
	float PunchTraceDistance = 100.0f;

	/** Radius of the sphere trace for punches */
	UPROPERTY(EditAnywhere, Category="Boxing|Attack", meta = (ClampMin = 0, ClampMax = 200, Units = "cm"))
	float PunchTraceRadius = 50.0f;

	/** Amount of damage a jab will deal */
	UPROPERTY(EditAnywhere, Category="Boxing|Attack", meta = (ClampMin = 0, ClampMax = 50))
	float JabDamage = 5.0f;

	/** Amount of damage a cross will deal */
	UPROPERTY(EditAnywhere, Category="Boxing|Attack", meta = (ClampMin = 0, ClampMax = 50))
	float CrossDamage = 8.0f;

	/** Amount of damage a hook will deal */
	UPROPERTY(EditAnywhere, Category="Boxing|Attack", meta = (ClampMin = 0, ClampMax = 50))
	float HookDamage = 10.0f;

	/** Amount of damage an uppercut will deal */
	UPROPERTY(EditAnywhere, Category="Boxing|Attack", meta = (ClampMin = 0, ClampMax = 50))
	float UppercutDamage = 12.0f;

	/** Amount of knockback impulse punches will apply */
	UPROPERTY(EditAnywhere, Category="Boxing|Attack", meta = (ClampMin = 0, ClampMax = 1000, Units = "cm/s"))
	float PunchKnockbackImpulse = 150.0f;

	/** AnimMontage that will play for jab attacks */
	UPROPERTY(EditAnywhere, Category="Boxing|Animation")
	UAnimMontage* JabMontage;

	/** AnimMontage that will play for cross attacks */
	UPROPERTY(EditAnywhere, Category="Boxing|Animation")
	UAnimMontage* CrossMontage;

	/** AnimMontage that will play for hook attacks */
	UPROPERTY(EditAnywhere, Category="Boxing|Animation")
	UAnimMontage* HookMontage;

	/** AnimMontage that will play for uppercut attacks */
	UPROPERTY(EditAnywhere, Category="Boxing|Animation")
	UAnimMontage* UppercutMontage;

	/** AnimMontage that will play for blocking */
	UPROPERTY(EditAnywhere, Category="Boxing|Animation")
	UAnimMontage* BlockMontage;

	/** AnimMontage that will play for dodging */
	UPROPERTY(EditAnywhere, Category="Boxing|Animation")
	UAnimMontage* DodgeMontage;

	/** If true, the character is currently attacking */
	bool bIsAttacking = false;

	/** If true, the character is currently blocking */
	bool bIsBlocking = false;

	/** If true, the character is currently dodging */
	bool bIsDodging = false;

	/** If true, the character has enough stamina for actions */
	bool bHasStamina = true;

	/** Attack montage ended delegate */
	FOnMontageEnded OnAttackMontageEnded;

	/** Timer for stamina regeneration */
	FTimerHandle StaminaRegenTimer;

public:
	
	/** Constructor */
	ABoxingCharacter();

protected:

	/** Called for movement input */
	void Move(const FInputActionValue& Value);

	/** Called for looking input */
	void Look(const FInputActionValue& Value);

	/** Called for jab input */
	void JabPressed();

	/** Called for cross input */
	void CrossPressed();

	/** Called for hook input */
	void HookPressed();

	/** Called for uppercut input */
	void UppercutPressed();

	/** Called for block input pressed */
	void BlockPressed();

	/** Called for block input released */
	void BlockReleased();

	/** Called for dodge input */
	void DodgePressed();

public:

	/** Handles move inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoMove(float Right, float Forward);

	/** Handles look inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoLook(float Yaw, float Pitch);

	/** Handles jab input from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJab();

	/** Handles cross input from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoCross();

	/** Handles hook input from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoHook();

	/** Handles uppercut input from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoUppercut();

	/** Handles block start from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoBlockStart();

	/** Handles block end from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoBlockEnd();

	/** Handles dodge from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoDodge();

protected:

	/** Performs a jab attack */
	void Jab();

	/** Performs a cross attack */
	void Cross();

	/** Performs a hook attack */
	void Cross();

	/** Performs an uppercut attack */
	void Uppercut();

	/** Performs a dodge */
	void Dodge();

	/** Called from a delegate when the attack montage ends */
	void AttackMontageEnded(UAnimMontage* Montage, bool bInterrupted);

	/** Regenerates stamina over time */
	void RegenerateStamina();

	/** Checks if character has enough stamina for an action */
	bool HasEnoughStamina(float RequiredStamina);

	/** Consumes stamina for an action */
	void ConsumeStamina(float Amount);

public:

	// ~begin CombatAttacker interface

	/** Performs the collision check for an attack */
	virtual void DoAttackTrace(FName DamageSourceBone) override;

	/** Performs the combo string check */
	virtual void CheckCombo() override;

	/** Performs the charged attack hold check */
	virtual void CheckChargedAttack() override;

	// ~end CombatAttacker interface

	// ~begin CombatDamageable interface

	/** Handles damage and knockback events */
	virtual void ApplyDamage(float Damage, AActor* DamageCauser, const FVector& DamageLocation, const FVector& DamageImpulse) override;

	/** Handles death events */
	virtual void HandleDeath() override;

	/** Handles healing events */
	virtual void ApplyHealing(float Healing, AActor* Healer) override;

	/** Allows reaction to incoming attacks */
	virtual void NotifyDanger(const FVector& DangerLocation, AActor* DangerSource) override;

	// ~end CombatDamageable interface

public:

	/** Overrides the default TakeDamage functionality */
	virtual float TakeDamage(float Damage, struct FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;

protected:

	/** Blueprint handler to play damage dealt effects */
	UFUNCTION(BlueprintImplementableEvent, Category="Boxing")
	void DealtDamage(float Damage, const FVector& ImpactPoint);

	/** Blueprint handler to play damage received effects */
	UFUNCTION(BlueprintImplementableEvent, Category="Boxing")
	void ReceivedDamage(float Damage, const FVector& ImpactPoint, const FVector& DamageDirection);

	/** Blueprint handler to play stamina depleted effects */
	UFUNCTION(BlueprintImplementableEvent, Category="Boxing")
	void StaminaDepleted();

protected:

	/** Initialization */
	virtual void BeginPlay() override;

	/** Cleanup */
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	/** Handles input bindings */
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	/** Handles possessed initialization */
	virtual void NotifyControllerChanged() override;

	/** Tick function for stamina management */
	virtual void Tick(float DeltaTime) override;

public:

	/** Returns CameraBoom subobject **/
	FORCEINLINE class USpringArmComponent* GetCameraBoom() const { return CameraBoom; }

	/** Returns FollowCamera subobject **/
	FORCEINLINE class UCameraComponent* GetFollowCamera() const { return FollowCamera; }

	/** Get current health */
	UFUNCTION(BlueprintPure, Category="Boxing")
	float GetCurrentHealth() const { return CurrentHealth; }

	/** Get current stamina */
	UFUNCTION(BlueprintPure, Category="Boxing")
	float GetCurrentStamina() const { return CurrentStamina; }

	/** Check if character is blocking */
	UFUNCTION(BlueprintPure, Category="Boxing")
	bool IsBlocking() const { return bIsBlocking; }

	/** Check if character is dodging */
	UFUNCTION(BlueprintPure, Category="Boxing")
	bool IsDodging() const { return bIsDodging; }
};