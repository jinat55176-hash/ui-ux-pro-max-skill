#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "SFGameMode.generated.h"
UCLASS()
class SHADOWFRONT_API ASFGameMode : public AGameModeBase
{
	GENERATED_BODY()
public:
	ASFGameMode();
	UFUNCTION(BlueprintCallable, Category="SF|Flow") void StartMission(const FString& MissionId);
	UFUNCTION(BlueprintCallable, Category="SF|Flow") void ReachCheckpoint(const FString& CheckpointId);
	UFUNCTION(BlueprintCallable, Category="SF|Flow") void RespawnAtCheckpoint();
	UFUNCTION(BlueprintCallable, Category="SF|Flow") void CompleteMission();
protected:
	virtual void BeginPlay() override;
private:
	FString CurrentMissionId=TEXT("M1");
	FString CurrentCheckpointId=TEXT("");
	FVector CheckpointLocation=FVector::ZeroVector;
	FRotator CheckpointRotation=FRotator::ZeroRotator;
	bool bHasCheckpoint=false;
};
