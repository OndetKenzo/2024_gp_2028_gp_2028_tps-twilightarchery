// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "Boss_Pabo.h"
#include "CoreMinimal.h"
#include "BehaviorTree/Tasks/BTTask_BlackboardBase.h"
#include "BTTask_Slap.generated.h"

/**
 * 
 */
UCLASS()
class TWILIGHTARCHERY_API UBTTask_Slap : public UBTTask_BlackboardBase
{
	GENERATED_BODY()
public:
	UBTTask_Slap();
	EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComponent, uint8* NodeMemory) override;
	bool MontageHasFinished(ABoss_Pabo* const Boss);
};
