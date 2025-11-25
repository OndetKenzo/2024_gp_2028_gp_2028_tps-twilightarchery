// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTask_ChooseNextTarget.h"
#include "Boss_Pabo.h"
#include "BossAIController.h"
#include "../Player/MyCharacter.h"
#include <Kismet/GameplayStatics.h>

UBTTask_ChooseNextTarget::UBTTask_ChooseNextTarget()
{
	NodeName = TEXT("Choose Next Target");
}

EBTNodeResult::Type UBTTask_ChooseNextTarget::ExecuteTask(UBehaviorTreeComponent& OwnerComponent, uint8* NodeMemory)
{
	AAIController const* const Controller = OwnerComponent.GetAIOwner();
	ABoss_Pabo* const Boss = Cast<ABoss_Pabo>(Controller->GetPawn());

	TArray<AActor*> Players;
	UGameplayStatics::GetAllActorsOfClass(this, AMyCharacter::StaticClass(), Players);

	AMyCharacter* Target = static_cast<AMyCharacter*>(Players[0]);


	for (int i = 1; i < Players.Num(); ++i)
	{
		if (Target->GetHit() < static_cast<AMyCharacter*>(Players[i])->GetHit())
		{
			Target = static_cast<AMyCharacter*>(Players[i]);
		}
		else if (Target->GetHit() == static_cast<AMyCharacter*>(Players[i])->GetHit())
		{
			int RandPlayer = FMath::RandRange(0, 1);
			Target = static_cast<AMyCharacter*>(Players[RandPlayer]);
		}
	}

	Boss->Target = Target;

	return EBTNodeResult::Succeeded;
}
