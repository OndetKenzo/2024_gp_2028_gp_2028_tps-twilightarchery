// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "Boss_Pabo.h"
#include "CoreMinimal.h"
#include "BehaviorTree/Tasks/BTTask_BlackboardBase.h"
#include "BTTask_Beam.generated.h"

/**
 * 
 */
UCLASS()
class TWILIGHTARCHERY_API UBTTask_Beam : public UBTTask_BlackboardBase
{
	GENERATED_BODY()
	UBTTask_Beam();
	EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComponent, uint8* NodeMemory) override;
	bool MontageHasFinished(ABoss_Pabo* const Boss);
};
