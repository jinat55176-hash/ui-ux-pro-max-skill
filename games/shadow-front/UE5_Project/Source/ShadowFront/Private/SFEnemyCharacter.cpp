#include "SFEnemyCharacter.h"
#include "ShadowFront.h"
ASFEnemyCharacter::ASFEnemyCharacter(){ PrimaryActorTick.bCanEverTick=false; Health=MaxHealth; }
void ASFEnemyCharacter::SetAlertState(ESFAlertState NewState){ AlertState=NewState; UE_LOG(LogShadowFront,Verbose,TEXT("Enemy %s -> %d"),*GetName(),(int32)NewState); }
float ASFEnemyCharacter::ApplyEnemyDamage(float DamageAmount){ Health=FMath::Clamp(Health-DamageAmount,0.f,MaxHealth); if(Health<=0.f){ UE_LOG(LogShadowFront,Log,TEXT("Enemy %s eliminated"),*GetName()); } return Health; }
float ASFEnemyCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser){ const float Applied=Super::TakeDamage(DamageAmount,DamageEvent,EventInstigator,DamageCauser); SetAlertState(ESFAlertState::Combat); return ApplyEnemyDamage(Applied); }
