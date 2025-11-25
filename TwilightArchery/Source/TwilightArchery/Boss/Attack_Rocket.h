// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Attack.h"
#include "Attack_Rocket.generated.h"

/**
 * 
 */
UCLASS()
class TWILIGHTARCHERY_API UAttack_Rocket : public UAttack
{
	GENERATED_BODY()
	
public:

	virtual void DoAttack(AActor* Boss) override;
	virtual void EndWindup(AActor* Boss) override;

};
