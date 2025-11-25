// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Services/BTService_BlackboardBase.h"
#include "BTService_IsInMidRange.generated.h"

/**
 * 
 */
UCLASS()
class TWILIGHTARCHERY_API UBTService_IsInMidRange : public UBTService_BlackboardBase
{
	GENERATED_BODY()
public:
	UBTService_IsInMidRange();
	void OnBecomeRelevant(UBehaviorTreeComponent& OwnerComponent, uint8* NodeMemory) override;
private:
	float MinMidRange = 2000.f;
	float MaxMidRange = 8000.f;
};
