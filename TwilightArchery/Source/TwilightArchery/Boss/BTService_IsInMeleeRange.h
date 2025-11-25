// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Services/BTService_BlackboardBase.h"
#include "BTService_IsInMeleeRange.generated.h"

/**
 * 
 */
UCLASS()
class TWILIGHTARCHERY_API UBTService_IsInMeleeRange : public UBTService_BlackboardBase
{
	GENERATED_BODY()
public:
	UBTService_IsInMeleeRange();
	void OnBecomeRelevant(UBehaviorTreeComponent& OwnerComponent, uint8* NodeMemory) override;
private:
	float MaxRange = 1999.f;
};
