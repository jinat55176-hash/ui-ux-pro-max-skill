#include "SFGameMode.h"
#include "ShadowFront.h"
#include "SFPlayerCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerStart.h"
ASFGameMode::ASFGameMode(){ PrimaryActorTick.bCanEverTick=false; }
void ASFGameMode::BeginPlay(){ Super::BeginPlay(); }
void ASFGameMode::StartMission(const FString& MissionId){ CurrentMissionId=MissionId; CurrentCheckpointId=TEXT(""); bHasCheckpoint=false; UE_LOG(LogShadowFront,Log,TEXT("Mission start: %s"),*MissionId); }
void ASFGameMode::ReachCheckpoint(const FString& CheckpointId){
	CurrentCheckpointId=CheckpointId; bHasCheckpoint=true;
	if(APlayerController* PC=UGameplayStatics::GetPlayerController(this,0)){
		if(APawn* Pawn=PC->GetPawn()){ CheckpointLocation=Pawn->GetActorLocation(); CheckpointRotation=Pawn->GetActorRotation(); }
	}
	UE_LOG(LogShadowFront,Log,TEXT("Checkpoint: %s"),*CheckpointId);
}
void ASFGameMode::RespawnAtCheckpoint(){
	if(!bHasCheckpoint) return;
	if(APlayerController* PC=UGameplayStatics::GetPlayerController(this,0)){
		if(ASFPlayerCharacter* Player=Cast<ASFPlayerCharacter>(PC->GetPawn())){
			Player->SetActorLocation(CheckpointLocation); Player->SetActorRotation(CheckpointRotation); Player->RestoreHealth(10000.f);
		}
	}
}
void ASFGameMode::CompleteMission(){ UE_LOG(LogShadowFront,Log,TEXT("Mission complete: %s"),*CurrentMissionId); /* BP/UI: show debrief + persist via USFSaveGame */ }
