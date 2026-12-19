#pragma once
#include "CoreMinimal.h"
#include "AIController.h"
#include "SFEnemyAIController.generated.h"
class UAIPerceptionComponent;
class UBlackboardComponent;
UCLASS()
class SHADOWFRONT_API ASFEnemyAIController : public AAIController
{
	GENERATED_BODY()
public:
	ASFEnemyAIController();
protected:
	virtual void BeginPlay() override;
	virtual void OnPossess(APawn* InPawn) override;
private:
	UPROPERTY(VisibleAnywhere) TObjectPtr<UAIPerceptionComponent> PerceptionComp;
	void OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus);
};
