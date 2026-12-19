#include "SFCompanionCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "NavigationSystem.h"
#include "SFPlayerCharacter.h"
ASFCompanionCharacter::ASFCompanionCharacter(){ PrimaryActorTick.bCanEverTick=true; GetCharacterMovement()->MaxWalkSpeed=380.f; }
void ASFCompanionCharacter::SetFollowTarget(AActor* NewTarget){ FollowTarget=NewTarget; }
void ASFCompanionCharacter::Tick(float DeltaSeconds){
	Super::Tick(DeltaSeconds);
	AActor* Target=FollowTarget.Get(); if(!Target) return;
	const float Dist=FVector::Dist(GetActorLocation(),Target->GetActorLocation());
	// Stuck recovery: if barely moved while far from target for >1.5s, teleport near target (nav-safe fallback, BP should prefer NavMesh projection first).
	if(Dist>FollowDistanceCm && FVector::Dist(GetActorLocation(),LastLocation)<5.f){ StuckTimer+=DeltaSeconds; if(StuckTimer>1.5f){ UE_LOG(LogTemp,Warning,TEXT("Companion stuck - recovering near target")); SetActorLocation(Target->GetActorLocation()+FVector(120.f,0.f,0.f)); StuckTimer=0.f; } } else { StuckTimer=0.f; }
	LastLocation=GetActorLocation();
	// Movement itself is driven by BehaviorTree Follow task in BP; this tick only handles recovery + distances sanity.
	(void)Dist;
}
