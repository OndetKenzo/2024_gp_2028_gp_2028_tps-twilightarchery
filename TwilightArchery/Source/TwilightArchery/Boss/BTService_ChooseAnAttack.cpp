// Fill out your copyright notice in the Description page of Project Settings.


#include "BTService_ChooseAnAttack.h"
#include "BehaviorTree//BlackboardComponent.h"
#include "BossAIController.h"
#include <Kismet/KismetMathLibrary.h>
#include "Boss_Pabo.h"

UBTService_ChooseAnAttack::UBTService_ChooseAnAttack()
{
	bNotifyBecomeRelevant = true;
	NodeName = TEXT("Choose An Attack");
}

void UBTService_ChooseAnAttack::OnBecomeRelevant(UBehaviorTreeComponent& OwnerComponent, uint8* NodeMemory)
{
	ABossAIController* const Controller = Cast<ABossAIController>(OwnerComponent.GetAIOwner());
	ABoss_Pabo* const Boss = Cast<ABoss_Pabo>(Controller->GetPawn());

	int RandomNumber = UKismetMathLibrary::RandomIntegerInRange(0, 9);

	if (AllMontageHasFinished(Boss))
	{
		//write true or false to the blackboard key
		OwnerComponent.GetBlackboardComponent()->SetValueAsInt(GetSelectedBlackboardKey(), RandomNumber);
	}
}

bool UBTService_ChooseAnAttack::AllMontageHasFinished(ABoss_Pabo* const Boss)
{
	if (Boss->GetMesh()->GetAnimInstance()->Montage_GetIsStopped(Boss->BossAttacks[0]->Montage) == true && Boss->GetMesh()->GetAnimInstance()->Montage_GetIsStopped(Boss->BossAttacks[1]->Montage) == true &&
		Boss->GetMesh()->GetAnimInstance()->Montage_GetIsStopped(Boss->BossAttacks[2]->Montage) == true && Boss->GetMesh()->GetAnimInstance()->Montage_GetIsStopped(Boss->BossAttacks[3]->Montage) == true)
	{
		return true;
	}
	;
	return false;
}
