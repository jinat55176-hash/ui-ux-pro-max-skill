#pragma once
#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "SFDialogueSubsystem.generated.h"
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnSFDialogueLine, FString, Speaker, FString, LineText);
UCLASS()
class SHADOWFRONT_API USFDialogueSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()
public:
	UPROPERTY(BlueprintAssignable) FOnSFDialogueLine OnLine;
	UFUNCTION(BlueprintCallable, Category="SF|Dialogue") void ShowLine(const FString& Speaker,const FString& LineText);
	UFUNCTION(BlueprintCallable, Category="SF|Dialogue") void PlayQueue(const TArray<FString>& Lines);
private:
	TArray<FString> Queue;
	float Timer=0.f;
};
