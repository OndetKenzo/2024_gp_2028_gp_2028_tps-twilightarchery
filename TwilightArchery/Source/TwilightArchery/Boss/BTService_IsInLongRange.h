// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Services/BTService_BlackboardBase.h"
#include "BTService_IsInLongRange.generated.h"

/**
 * 
 */
UCLASS()
class TWILIGHTARCHERY_API UBTService_IsInLongRange : public UBTService_BlackboardBase
{
	GENERATED_BODY()
public:
	UBTService_IsInLongRange();
	void OnBecomeRelevant(UBehaviorTreeComponent& OwnerComponent, uint8* NodeMemory) override;
private:
	float MinRange = 8001.f;
};
