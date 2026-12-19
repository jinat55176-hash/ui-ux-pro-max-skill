#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "SFPlayerCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;
struct FInputActionInstance;

/** Stance of the first-person controller. Crouch and prone change capsule + camera height. */
UENUM(BlueprintType)
enum class ESFStance : uint8
{
	Standing	UMETA(DisplayName = "Standing"),
	Crouching	UMETA(DisplayName = "Crouching"),
	Prone		UMETA(DisplayName = "Prone")
};

/**
 * SHADOW FRONT first-person player character (UE5).
 * Camera is attached to the capsule head bone pivot; crouch/prone lower the
 * capsule half-height and the eye offset. Weapon handled by SFWeaponBase
 * (Blueprint child or component). Sprint is disabled while aiming/crouched/prone.
 * Input is Enhanced Input — assign IA_*/IMC assets in the Blueprint child.
 */
UCLASS()
class SHADOWFRONT_API ASFPlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ASFPlayerCharacter();

	UFUNCTION(BlueprintPure, Category = "SF|Player")
	ESFStance GetStance() const { return Stance; }

	UFUNCTION(BlueprintPure, Category = "SF|Player")
	bool IsAiming() const { return bIsAiming; }

	UFUNCTION(BlueprintPure, Category = "SF|Player")
	float GetHealth01() const { return MaxHealth > 0.f ? FMath::Clamp(Health / MaxHealth, 0.f, 1.f) : 0.f; }

	/** Apply damage with armour multiplier; returns remaining health. */
	UFUNCTION(BlueprintCallable, Category = "SF|Player")
	float ApplyCombatDamage(float DamageAmount);

	/** Restore health (checkpoint respawn / medic event). */
	UFUNCTION(BlueprintCallable, Category = "SF|Player")
	void RestoreHealth(float RestoreAmount);

	UFUNCTION(BlueprintCallable, Category = "SF|Player")
	void SetStance(ESFStance NewStance);

	/** Called by weapon logic; blocks sprint while aiming. */
	UFUNCTION(BlueprintCallable, Category = "SF|Player")
	void SetAiming(bool bNewAiming);

protected:
	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;

	void Move(const FInputActionInstance& Instance);
	void Look(const FInputActionInstance& Instance);
	void StartJump(const FInputActionInstance& Instance);
	void StopJump(const FInputActionInstance& Instance);
	void ToggleCrouch(const FInputActionInstance& Instance);
	void ToggleProne(const FInputActionInstance& Instance);
	void ToggleSprint(const FInputActionInstance& Instance);
	void StartAim(const FInputActionInstance& Instance);
	void StopAim(const FInputActionInstance& Instance);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SF|Camera")
	TObjectPtr<UCameraComponent> FPCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SF|Camera")
	TObjectPtr<USpringArmComponent> SpringArm;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "SF|Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	UPROPERTY(EditDefaultsOnly, Category = "SF|Input")
	TObjectPtr<UInputAction> IA_Move;
	UPROPERTY(EditDefaultsOnly, Category = "SF|Input")
	TObjectPtr<UInputAction> IA_Look;
	UPROPERTY(EditDefaultsOnly, Category = "SF|Input")
	TObjectPtr<UInputAction> IA_Jump;
	UPROPERTY(EditDefaultsOnly, Category = "SF|Input")
	TObjectPtr<UInputAction> IA_Crouch;
	UPROPERTY(EditDefaultsOnly, Category = "SF|Input")
	TObjectPtr<UInputAction> IA_Prone;
	UPROPERTY(EditDefaultsOnly, Category = "SF|Input")
	TObjectPtr<UInputAction> IA_Sprint;
	UPROPERTY(EditDefaultsOnly, Category = "SF|Input")
	TObjectPtr<UInputAction> IA_Aim;

	UPROPERTY(EditDefaultsOnly, Category = "SF|Movement")
	float WalkSpeed = 360.f;
	UPROPERTY(EditDefaultsOnly, Category = "SF|Movement")
	float SprintSpeed = 640.f;
	UPROPERTY(EditDefaultsOnly, Category = "SF|Movement")
	float CrouchSpeed = 175.f;
	UPROPERTY(EditDefaultsOnly, Category = "SF|Movement")
	float ProneSpeed = 90.f;

	UPROPERTY(EditDefaultsOnly, Category = "SF|Health")
	float MaxHealth = 100.f;

	/** Eye height above capsule centre per stance (cm). */
	UPROPERTY(EditDefaultsOnly, Category = "SF|Camera")
	float EyeHeightStanding = 64.f;
	UPROPERTY(EditDefaultsOnly, Category = "SF|Camera")
	float EyeHeightCrouch = 38.f;
	UPROPERTY(EditDefaultsOnly, Category = "SF|Camera")
	float EyeHeightProne = 26.f;

private:
	ESFStance Stance = ESFStance::Standing;
	bool bIsAiming = false;
	bool bSprintHeld = false;
	float Health = 100.f;

	void ApplyMovementSpeed();
	void ApplyCapsuleForStance();
};
