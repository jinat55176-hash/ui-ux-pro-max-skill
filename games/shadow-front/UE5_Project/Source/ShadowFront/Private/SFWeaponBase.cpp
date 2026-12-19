#include "SFWeaponBase.h"
#include "ShadowFront.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"
#include "DrawDebugHelpers.h"

ASFWeaponBase::ASFWeaponBase()
{
	PrimaryActorTick.bCanEverTick = true;
	WeaponMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WeaponMesh"));
	RootComponent = WeaponMesh;
	MagazineAmmo = WeaponData.MagazineSize;
	ReserveAmmo = WeaponData.ReserveAmmo;
}

void ASFWeaponBase::SetWeaponData(const FSFWeaponData& NewData)
{
	WeaponData = NewData;
	MagazineAmmo = WeaponData.MagazineSize;
	ReserveAmmo = WeaponData.ReserveAmmo;
	bReloading = false;
}

void ASFWeaponBase::AddReserveAmmo(int32 Amount)
{
	ReserveAmmo = FMath::Max(0, ReserveAmmo + Amount);
}

void ASFWeaponBase::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (FireCooldown > 0.f) FireCooldown -= DeltaSeconds;
	if (bReloading)
	{
		ReloadTimer -= DeltaSeconds;
		if (ReloadTimer <= 0.f)
		{
			CompleteReload();
		}
	}
}

void ASFWeaponBase::Fire()
{
	if (!CanFire() || FireCooldown > 0.f)
	{
		return;
	}
	ACharacter* OwnerChar = Cast<ACharacter>(GetOwner());
	if (!OwnerChar)
	{
		return;
	}
	const bool bAiming = false; // BP child reads player/pawn aiming state and passes via SetAiming if needed
	MagazineAmmo--;
	FireCooldown = WeaponData.FireIntervalSec;

	if (FireSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, FireSound, GetActorLocation());
	}

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);
	QueryParams.AddIgnoredActor(OwnerChar);
	QueryParams.bTraceComplex = false;

	const FVector Origin = OwnerChar->GetActorLocation() + FVector(0.f, 0.f, 60.f);
	const FVector BaseDir = OwnerChar->GetActorForwardVector();

	for (int32 Pellet = 0; Pellet < WeaponData.PelletsPerShot; ++Pellet)
	{
		const float SpreadDeg = bAiming ? WeaponData.AdsSpreadDeg : WeaponData.HipSpreadDeg;
		FVector ShotDir = (BaseDir + FVector(
			FMath::FRandRange(-SpreadDeg, SpreadDeg),
			FMath::FRandRange(-SpreadDeg, SpreadDeg),
			FMath::FRandRange(-SpreadDeg, SpreadDeg)) * 0.01745f).GetSafeNormal();
		const FVector End = Origin + ShotDir * WeaponData.RangeCm;

		FHitResult Hit;
		if (GetWorld()->LineTraceSingleByChannel(Hit, Origin, End, ECC_Visibility, QueryParams))
		{
			ShotDir = (Hit.Location - Origin).GetSafeNormal();
			bool bHeadshot = false;
			if (AActor* HitActor = Hit.GetActor())
			{
				// Simple head-chance: hits above 80% of capsule height count as headshots (BP can refine by bone).
				bHeadshot = Hit.BoneName == TEXT("head");
				const float Dmg = WeaponData.DamagePerShot * (bHeadshot ? WeaponData.HeadshotMultiplier : 1.f);
				HitActor->TakeDamage(Dmg, FDamageEvent(), OwnerChar->GetController(), this);
				OnHit.Broadcast(bHeadshot);
			}
		}
	}
}

void ASFWeaponBase::StartReload()
{
	if (bReloading || MagazineAmmo >= WeaponData.MagazineSize || ReserveAmmo <= 0)
	{
		return;
	}
	bReloading = true;
	ReloadTimer = WeaponData.ReloadTimeSec;
	if (ReloadSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, ReloadSound, GetActorLocation());
	}
}

void ASFWeaponBase::CompleteReload()
{
	bReloading = false;
	const int32 Needed = WeaponData.MagazineSize - MagazineAmmo;
	const int32 Taken = FMath::Min(Needed, ReserveAmmo);
	MagazineAmmo += Taken;
	ReserveAmmo -= Taken;
}

FVector ASFWeaponBase::ComputeShotDirection(bool bAiming) const
{
	ACharacter* OwnerChar = Cast<ACharacter>(GetOwner());
	if (!OwnerChar) return FVector::ForwardVector;
	const float SpreadDeg = bAiming ? WeaponData.AdsSpreadDeg : WeaponData.HipSpreadDeg;
	return (OwnerChar->GetActorForwardVector() + FVector(
		FMath::FRandRange(-SpreadDeg, SpreadDeg),
		FMath::FRandRange(-SpreadDeg, SpreadDeg),
		FMath::FRandRange(-SpreadDeg, SpreadDeg)) * 0.01745f).GetSafeNormal();
}
