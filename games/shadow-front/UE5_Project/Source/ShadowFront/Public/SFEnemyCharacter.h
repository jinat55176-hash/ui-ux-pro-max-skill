#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "SFEnemyCharacter.generated.h"

UENUM(BlueprintType)
enum class ESFAlertState : uint8 { Patrol UMETA(DisplayName="Patrol"), Suspicious UMETA(DisplayName="Suspicious"), Combat UMETA(DisplayName="Combat"), Searching UMETA(DisplayName="Searching") };

UCLASS()
class SHADOWFRONT_API ASFEnemyCharacter : public ACharacter
{
	GENERATED_BODY()
public:
	ASFEnemyCharacter();
	UFUNCTION(BlueprintPure, Category="SF|Enemy") ESFAlertState GetAlertState() const { return AlertState; }
	UFUNCTION(BlueprintCallable, Category="SF|Enemy") void SetAlertState(ESFAlertState NewState);
	UFUNCTION(BlueprintPure, Category="SF|Enemy") float GetHealth01() const { return MaxHealth>0.f?FMath::Clamp(Health/MaxHealth,0.f,1.f):0.f; }
	UFUNCTION(BlueprintCallable, Category="SF|Enemy") float ApplyEnemyDamage(float DamageAmount);
protected:
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;
	UPROPERTY(EditDefaultsOnly, Category="SF|Enemy") float MaxHealth = 100.f;
	UPROPERTY(EditDefaultsOnly, Category="SF|Enemy") float VisionRangeCm = 1800.f;
	UPROPERTY(EditDefaultsOnly, Category="SF|Enemy") float PreferredCombatRangeCm = 900.f;
private:
	ESFAlertState AlertState = ESFAlertState::Patrol;
	float Health = 100.f;
};
