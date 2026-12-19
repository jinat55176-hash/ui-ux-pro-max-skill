#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SFWeaponBase.generated.h"

class UStaticMeshComponent;
class USoundBase;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSFWeaponHit, bool, bWasHeadshot);


/** Data-driven weapon definition. One DataAsset per weapon (ARX-7, PDW-9, LR-12, P-9). */
USTRUCT(BlueprintType)
struct SHADOWFRONT_API FSFWeaponData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SF|Weapon")
	FName WeaponId = TEXT("ARX7");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SF|Weapon")
	int32 MagazineSize = 30;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SF|Weapon")
	int32 ReserveAmmo = 120;
	/** Hip-fire cone half-angle (degrees). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SF|Weapon")
	float HipSpreadDeg = 2.2f;
	/** ADS cone half-angle (degrees). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SF|Weapon")
	float AdsSpreadDeg = 0.35f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SF|Weapon")
	float DamagePerShot = 34.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SF|Weapon")
	float HeadshotMultiplier = 2.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SF|Weapon")
	float FireIntervalSec = 0.10f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SF|Weapon")
	float ReloadTimeSec = 2.1f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SF|Weapon")
	float RangeCm = 20000.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SF|Weapon", meta = (ClampMin = "1"))
	int32 PelletsPerShot = 1;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SF|Weapon")
	bool bAutomatic = true;
};

/**
 * Hitscan weapon base. Blueprint children supply mesh/muzzle/anim hooks;
 * this class owns ammo, spread, reload timing, damage application.
 * Ricochet/penetration/material-specific effects are Blueprint additions.
 */
UCLASS()
class SHADOWFRONT_API ASFWeaponBase : public AActor
{
	GENERATED_BODY()

public:
	ASFWeaponBase();

	UFUNCTION(BlueprintCallable, Category = "SF|Weapon")
	void Fire();

	UFUNCTION(BlueprintCallable, Category = "SF|Weapon")
	void StartReload();

	UFUNCTION(BlueprintPure, Category = "SF|Weapon")
	bool CanFire() const { return MagazineAmmo > 0 && !bReloading; }

	UFUNCTION(BlueprintPure, Category = "SF|Weapon")
	int32 GetMagazineAmmo() const { return MagazineAmmo; }

	UFUNCTION(BlueprintCallable, Category = "SF|Weapon")
	void SetWeaponData(const FSFWeaponData& NewData);

	/** Server-style additive ammo pickup (reserve pool). */
	UFUNCTION(BlueprintCallable, Category = "SF|Weapon")
	void AddReserveAmmo(int32 Amount);

protected:
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SF|Weapon")
	TObjectPtr<UStaticMeshComponent> WeaponMesh;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "SF|Weapon")
	FSFWeaponData WeaponData;

	UPROPERTY(EditDefaultsOnly, Category = "SF|Weapon")
	TObjectPtr<USoundBase> FireSound;

	UPROPERTY(EditDefaultsOnly, Category = "SF|Weapon")
	TObjectPtr<USoundBase> ReloadSound;

	UPROPERTY(EditDefaultsOnly, Category = "SF|Weapon")
	TObjectPtr<USoundBase> DryFireSound;

	/** Fired when a shot connects (hitmarker / sound hooks in BP). */
	UPROPERTY(BlueprintAssignable, Category = "SF|Weapon")
	FOnSFWeaponHit OnHit;

private:
	int32 MagazineAmmo = 0;
	int32 ReserveAmmo = 0;
	bool bReloading = false;
	float ReloadTimer = 0.f;
	float FireCooldown = 0.f;

	void CompleteReload();
	FVector ComputeShotDirection(bool bAiming) const;
};

