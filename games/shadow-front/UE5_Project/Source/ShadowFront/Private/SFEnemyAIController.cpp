#include "SFEnemyAIController.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Perception/AISenseConfig_Hearing.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "SFEnemyCharacter.h"
ASFEnemyAIController::ASFEnemyAIController(){
	PerceptionComp=CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("PerceptionComp"));
	auto* Sight=CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));
	Sight->SightRadius=1800.f; Sight->LoseSightRadius=2200.f; Sight->PeripheralVisionAngleDegrees=75.f;
	Sight->DetectionByAffiliation.bDetectEnemies=true; Sight->DetectionByAffiliation.bDetectNeutrals=false;
	Sight->SetMaxAge(5.f);
	auto* Hearing=CreateDefaultSubobject<UAISenseConfig_Hearing>(TEXT("HearingConfig"));
	Hearing->HearingRange=1400.f; Hearing->LoSHearingRange=900.f; Hearing->DetectionByAffiliation.bDetectEnemies=true;
	PerceptionComp->ConfigureSense(*Sight); PerceptionComp->ConfigureSense(*Hearing);
	PerceptionComp->SetDominantSense(Sight->GetSenseImplementation());
	PerceptionComp->OnTargetPerceptionUpdated.AddDynamic(this,&ASFEnemyAIController::OnTargetPerceptionUpdated);
}
void ASFEnemyAIController::BeginPlay(){ Super::BeginPlay(); }
void ASFEnemyAIController::OnPossess(APawn* InPawn){ Super::OnPossess(InPawn); }
void ASFEnemyAIController::OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus){
	if(!Actor||!Stimulus.IsValid()) return;
	if(auto* BB=GetBlackboardComponent()){
		BB->SetValueAsObject(TEXT("TargetActor"), Stimulus.WasSuccessfullySensed()?Actor:nullptr);
		BB->SetValueAsVector(TEXT("LastKnownLocation"), Stimulus.StimulusLocation);
		BB->SetValueAsBool(TEXT("bTargetVisible"), Stimulus.WasSuccessfullySensed());
	}
	if(auto* Enemy=Cast<ASFEnemyCharacter>(GetPawn())){
		Enemy->SetAlertState(Stimulus.WasSuccessfullySensed()?ESFAlertState::Combat:ESFAlertState::Suspicious);
	}
}
