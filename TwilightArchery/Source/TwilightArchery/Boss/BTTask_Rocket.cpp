// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTask_Rocket.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BossAIController.h"

UBTTask_Rocket::UBTTask_Rocket()
{
	NodeName = TEXT("Rocket Attack");
}

EBTNodeResult::Type UBTTask_Rocket::ExecuteTask(UBehaviorTreeComponent& OwnerComponent, uint8* NodeMemory)
{
	//Do not attack the player if out of range
	bool const OutOfRange = !OwnerComponent.GetBlackboardComponent()->GetValueAsBool(GetSelectedBlackboardKey());
	if (OutOfRange)
	{
		//Finish the task
		FinishLatentTask(OwnerComponent, EBTNodeResult::Failed);
		return EBTNodeResult::Failed;
	}

	AAIController const* const Controller = OwnerComponent.GetAIOwner();
	ABoss_Pabo* const Boss = Cast<ABoss_Pabo>(Controller->GetPawn());

	UAnimMontage* Montage = Boss->BossAttacks[0]->Montage;

	OwnerComponent.GetBlackboardComponent()->SetValueAsFloat("Wait", Montage->GetPlayLength());

	if (MontageHasFinished(Boss))
	{
		Boss->BossAttack(0);;
	}

	//Finish the task
	FinishLatentTask(OwnerComponent, EBTNodeResult::Succeeded);
	return EBTNodeResult::Succeeded;
}

bool UBTTask_Rocket::MontageHasFinished(ABoss_Pabo* const Boss)
{
	return Boss->GetMesh()->GetAnimInstance()->Montage_GetIsStopped(Boss->BossAttacks[0]->Montage);
}
