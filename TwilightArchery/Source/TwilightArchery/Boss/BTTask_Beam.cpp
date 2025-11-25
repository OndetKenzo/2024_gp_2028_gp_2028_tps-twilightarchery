// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTask_Beam.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BossAIController.h"

UBTTask_Beam::UBTTask_Beam()
{
	NodeName = TEXT("Beam Attack");
}

EBTNodeResult::Type UBTTask_Beam::ExecuteTask(UBehaviorTreeComponent& OwnerComponent, uint8* NodeMemory)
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
	UAnimMontage* Montage = Boss->BossAttacks[1]->Montage;

	OwnerComponent.GetBlackboardComponent()->SetValueAsFloat("Wait", Montage->GetPlayLength());

	if (MontageHasFinished(Boss))
	{
		Boss->BossAttack(1);
	}

	//Finish the task
	FinishLatentTask(OwnerComponent, EBTNodeResult::Succeeded);
	return EBTNodeResult::Succeeded;
}

bool UBTTask_Beam::MontageHasFinished(ABoss_Pabo* const Boss)
{
	return Boss->GetMesh()->GetAnimInstance()->Montage_GetIsStopped(Boss->BossAttacks[1]->Montage);
}
