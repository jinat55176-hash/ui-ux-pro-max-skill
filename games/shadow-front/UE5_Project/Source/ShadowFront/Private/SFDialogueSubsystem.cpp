#include "SFDialogueSubsystem.h"
void USFDialogueSubsystem::ShowLine(const FString& Speaker,const FString& LineText){ OnLine.Broadcast(Speaker,LineText); }
void USFDialogueSubsystem::PlayQueue(const TArray<FString>& Lines){ Queue=Lines; }
