#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "SFCompanionCharacter.generated.h"
UCLASS()
class SHADOWFRONT_API ASFCompanionCharacter : public ACharacter
{
	GENERATED_BODY()
public:
	ASFCompanionCharacter();
	UFUNCTION(BlueprintCallable, Category="SF|Companion") void SetFollowTarget(AActor* NewTarget);
	UFUNCTION(BlueprintPure, Category="SF|Companion") AActor* GetFollowTarget() const { return FollowTarget; }
protected:
	virtual void Tick(float DeltaSeconds) override;
	UPROPERTY(EditDefaultsOnly, Category="SF|Companion") float FollowDistanceCm = 220.f;
	UPROPERTY(EditDefaultsOnly, Category="SF|Companion") float TeleportIfStuckCm = 3000.f;
	UPROPERTY(EditDefaultsOnly, Category="SF|Companion") float SupportFireRangeCm = 1600.f;
private:
	TWeakObjectPtr<AActor> FollowTarget;
	float StuckTimer = 0.f;
	FVector LastLocation = FVector::ZeroVector;
};
