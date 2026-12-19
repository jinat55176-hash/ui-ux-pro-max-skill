#include "SFPlayerCharacter.h"
#include "ShadowFront.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "InputActionValue.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"

ASFPlayerCharacter::ASFPlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	// First-person camera on a short spring arm so weapon viewmodel doesn't clip.
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(GetCapsuleComponent());
	SpringArm->TargetArmLength = 6.f;
	SpringArm->bUsePawnControlRotation = true;
	SpringArm->bDoCollisionTest = false;
	SpringArm->SocketOffset = FVector(0.f, 0.f, EyeHeightStanding);

	FPCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FPCamera"));
	FPCamera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);
	FPCamera->bUsePawnControlRotation = false;
	FPCamera->FieldOfView = 90.f;

	GetMesh()->SetVisibility(false); // first-person: hide own body; shadow mesh handled separately in BP

	UCharacterMovementComponent* MoveComp = GetCharacterMovement();
	MoveComp->MaxWalkSpeed = WalkSpeed;
	MoveComp->JumpZVelocity = 420.f;
	MoveComp->AirControl = 0.35f;

	// Capsule tuned for strafe/cover feel (half-height adjusted per stance).
	GetCapsuleComponent()->SetCapsuleSize(34.f, 88.f);
}

void ASFPlayerCharacter::BeginPlay()
{
	Super::BeginPlay();
	Health = MaxHealth;

	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
			ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			if (DefaultMappingContext)
			{
				Subsystem->AddMappingContext(DefaultMappingContext, 0);
			}
		}
	}
}

void ASFPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (IA_Move)   EIC->BindAction(IA_Move,   ETriggerEvent::Triggered, this, &ASFPlayerCharacter::Move);
		if (IA_Look)   EIC->BindAction(IA_Look,   ETriggerEvent::Triggered, this, &ASFPlayerCharacter::Look);
		if (IA_Jump)   EIC->BindAction(IA_Jump,   ETriggerEvent::Started,   this, &ASFPlayerCharacter::StartJump);
		if (IA_Jump)   EIC->BindAction(IA_Jump,   ETriggerEvent::Completed, this, &ASFPlayerCharacter::StopJump);
		if (IA_Crouch) EIC->BindAction(IA_Crouch, ETriggerEvent::Started,   this, &ASFPlayerCharacter::ToggleCrouch);
		if (IA_Prone)  EIC->BindAction(IA_Prone,  ETriggerEvent::Started,   this, &ASFPlayerCharacter::ToggleProne);
		if (IA_Sprint) EIC->BindAction(IA_Sprint, ETriggerEvent::Started,   this, &ASFPlayerCharacter::ToggleSprint);
		if (IA_Aim)    EIC->BindAction(IA_Aim,    ETriggerEvent::Started,   this, &ASFPlayerCharacter::StartAim);
		if (IA_Aim)    EIC->BindAction(IA_Aim,    ETriggerEvent::Completed, this, &ASFPlayerCharacter::StopAim);
	}
}

void ASFPlayerCharacter::Move(const FInputActionInstance& Instance)
{
	const FVector2D Value = Instance.GetValue().Get<FVector2D>();
	if (!Value.IsNearlyZero())
	{
		const FRotator YawRot(0.f, GetControlRotation().Yaw, 0.f);
		const FVector Forward = FRotationMatrix(YawRot).GetUnitAxis(EAxis::X);
		const FVector Right = FRotationMatrix(YawRot).GetUnitAxis(EAxis::Y);
		AddMovementInput(Forward, Value.Y);
		AddMovementInput(Right, Value.X);
	}
}

void ASFPlayerCharacter::Look(const FInputActionInstance& Instance)
{
	const FVector2D Value = Instance.GetValue().Get<FVector2D>();
	AddControllerYawInput(Value.X);
	AddControllerPitchInput(Value.Y);
}

void ASFPlayerCharacter::StartJump(const FInputActionInstance& Instance) { Jump(); }
void ASFPlayerCharacter::StopJump(const FInputActionInstance& Instance) { StopJumping(); }

void ASFPlayerCharacter::ToggleCrouch(const FInputActionInstance& Instance)
{
	SetStance(Stance == ESFStance::Crouching ? ESFStance::Standing : ESFStance::Crouching);
}

void ASFPlayerCharacter::ToggleProne(const FInputActionInstance& Instance)
{
	SetStance(Stance == ESFStance::Prone ? ESFStance::Standing : ESFStance::Prone);
}

void ASFPlayerCharacter::ToggleSprint(const FInputActionInstance& Instance)
{
	bSprintHeld = !bSprintHeld;
	ApplyMovementSpeed();
}

void ASFPlayerCharacter::StartAim(const FInputActionInstance& Instance) { SetAiming(true); }
void ASFPlayerCharacter::StopAim(const FInputActionInstance& Instance) { SetAiming(false); }

void ASFPlayerCharacter::SetStance(ESFStance NewStance)
{
	Stance = NewStance;
	ApplyCapsuleForStance();
	ApplyMovementSpeed();
	if (Stance != ESFStance::Standing)
	{
		// Going prone/crouch cancels sprint and aim (realistic handling).
		bSprintHeld = false;
		SetAiming(false);
	}
}

void ASFPlayerCharacter::SetAiming(bool bNewAiming)
{
	bIsAiming = bNewAiming && Stance == ESFStance::Standing;
	ApplyMovementSpeed();
	if (FPCamera)
	{
		FPCamera->FieldOfView = bIsAiming ? 55.f : 90.f;
	}
}

void ASFPlayerCharacter::ApplyMovementSpeed()
{
	UCharacterMovementComponent* MoveComp = GetCharacterMovement();
	switch (Stance)
	{
	case ESFStance::Crouching: MoveComp->MaxWalkSpeed = CrouchSpeed; break;
	case ESFStance::Prone:     MoveComp->MaxWalkSpeed = ProneSpeed;  break;
	case ESFStance::Standing:
	default:
		MoveComp->MaxWalkSpeed = (bSprintHeld && !bIsAiming) ? SprintSpeed : WalkSpeed;
		break;
	}
}

void ASFPlayerCharacter::ApplyCapsuleForStance()
{
	UCapsuleComponent* Capsule = GetCapsuleComponent();
	float HalfHeight = 88.f;
	float Eye = EyeHeightStanding;
	switch (Stance)
	{
	case ESFStance::Crouching: HalfHeight = 58.f; Eye = EyeHeightCrouch; break;
	case ESFStance::Prone:     HalfHeight = 34.f; Eye = EyeHeightProne;  break;
	case ESFStance::Standing:
	default: break;
	}
	Capsule->SetCapsuleHalfHeight(HalfHeight);
	if (SpringArm)
	{
		SpringArm->SocketOffset = FVector(0.f, 0.f, Eye);
	}
}

float ASFPlayerCharacter::ApplyCombatDamage(float DamageAmount)
{
	Health = FMath::Clamp(Health - DamageAmount, 0.f, MaxHealth);
	if (Health <= 0.f)
	{
		UE_LOG(LogShadowFront, Warning, TEXT("Player down — GameMode will respawn at checkpoint."));
	}
	return Health;
}

void ASFPlayerCharacter::RestoreHealth(float RestoreAmount)
{
	Health = FMath::Clamp(Health + RestoreAmount, 0.f, MaxHealth);
}

float ASFPlayerCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	const float Applied = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	return ApplyCombatDamage(Applied);
}
