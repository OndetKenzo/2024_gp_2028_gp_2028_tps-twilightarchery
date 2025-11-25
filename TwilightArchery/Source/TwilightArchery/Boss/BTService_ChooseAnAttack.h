// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "Boss_Pabo.h"
#include "CoreMinimal.h"
#include "BehaviorTree/Services/BTService_BlackboardBase.h"
#include "BTService_ChooseAnAttack.generated.h"

/**
 * 
 */
UCLASS()
class TWILIGHTARCHERY_API UBTService_ChooseAnAttack : public UBTService_BlackboardBase
{
	GENERATED_BODY()
public:
	UBTService_ChooseAnAttack();
	void OnBecomeRelevant(UBehaviorTreeComponent& OwnerComponent, uint8* NodeMemory) override;
	bool AllMontageHasFinished(ABoss_Pabo* const Boss);
};
