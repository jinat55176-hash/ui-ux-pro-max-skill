#pragma once
#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "SFSaveGame.generated.h"
UCLASS()
class SHADOWFRONT_API USFSaveGame : public USaveGame
{
	GENERATED_BODY()
public:
	UPROPERTY(BlueprintReadWrite) FString CurrentMissionId = TEXT("M1");
	UPROPERTY(BlueprintReadWrite) FString CheckpointId = TEXT("");
	UPROPERTY(BlueprintReadWrite) TArray<FString> UnlockedWeaponIds;
	UPROPERTY(BlueprintReadWrite) int32 TotalScore = 0;
	UPROPERTY(BlueprintReadWrite) TArray<FString> CompletedMissionIds;
};
