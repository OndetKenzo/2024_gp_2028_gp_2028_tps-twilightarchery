// Fill out your copyright notice in the Description page of Project Settings.


#include "BossAIController.h"
#include "Boss_Pabo.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BehaviorTree.h"

ABossAIController::ABossAIController(FObjectInitializer const& ObjectInitializer)
{

}

void ABossAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	if (ABoss_Pabo* const Boss = Cast<ABoss_Pabo>(InPawn))
	{
		if (UBehaviorTree* const Tree = Boss->GetBehaviorTree())
		{
			UBlackboardComponent* BoardComponent;
			UseBlackboard(Tree->BlackboardAsset, BoardComponent);
			Blackboard = BoardComponent;
			RunBehaviorTree(Tree);
		}
	}
}
