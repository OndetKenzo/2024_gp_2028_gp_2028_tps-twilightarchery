// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/BoxComponent.h"
#include "DamagableZone.generated.h"

/**
 * 
 */
UCLASS()
class TWILIGHTARCHERY_API UDamagableZone : public UBoxComponent
{
	GENERATED_BODY()
public:


	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Damage")
	float DamageMultiplicator;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Damage")
	TArray<int> NearZoneList;
};
