#include "SFCheckpointActor.h"
#include "Components/BoxComponent.h"
#include "SFPlayerCharacter.h"
ASFCheckpointActor::ASFCheckpointActor(){
	TriggerBox=CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
	RootComponent=TriggerBox; TriggerBox->SetBoxExtent(FVector(200.f,200.f,150.f));
	TriggerBox->OnComponentBeginOverlap.AddDynamic(this,&ASFCheckpointActor::OnOverlap);
}
void ASFCheckpointActor::OnOverlap(UPrimitiveComponent* OC,AActor* Other,UPrimitiveComponent* OtherComp,int32 Idx,bool bSweep,const FHitResult& Hit){
	if(bTriggered) return;
	if(Cast<ASFPlayerCharacter>(Other)){ bTriggered=true; OnCheckpointReached.Broadcast(CheckpointId); }
}
