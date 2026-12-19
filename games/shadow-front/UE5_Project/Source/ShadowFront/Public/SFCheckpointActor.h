#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SFCheckpointActor.generated.h"
class UBoxComponent;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSFCheckpointReached, FString, CheckpointId);
UCLASS()
class SHADOWFRONT_API ASFCheckpointActor : public AActor
{
	GENERATED_BODY()
public:
	ASFCheckpointActor();
	UPROPERTY(BlueprintAssignable) FOnSFCheckpointReached OnCheckpointReached;
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category="SF|Checkpoint") FString CheckpointId = TEXT("CP1");
protected:
	UPROPERTY(VisibleAnywhere) TObjectPtr<UBoxComponent> TriggerBox;
	UFUNCTION() void OnOverlap(UPrimitiveComponent* OverlappedComp,AActor* OtherActor,UPrimitiveComponent* OtherComp,int32 OtherBodyIndex,bool bFromSweep,const FHitResult& SweepResult);
private:
	bool bTriggered=false;
};
