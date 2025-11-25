// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "Boss_Pabo.h"
#include "CoreMinimal.h"
#include "BehaviorTree/Tasks/BTTask_BlackboardBase.h"
#include "BTTask_MoveToPlayer.generated.h"

/**
 * 
 */
UCLASS()
class TWILIGHTARCHERY_API UBTTask_MoveToPlayer : public UBTTask_BlackboardBase
{
	GENERATED_BODY()
public:
	UBTTask_MoveToPlayer();
	EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComponent, uint8* NodeMemory) override;
private:
	bool bSearchRandomNear = false;

	float SearchRadius = 1000.f;
};
