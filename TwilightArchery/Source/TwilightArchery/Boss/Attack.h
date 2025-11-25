// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "Attack.generated.h"

/**
 * 
 */
UCLASS()
class TWILIGHTARCHERY_API UAttack : public UObject
{
	GENERATED_BODY()

public:

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attack")
    float Damage;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attack")
    float Cooldown;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attack")
    UAnimSequence* Anim;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attack")
    UAnimMontage* Montage;

    UFUNCTION(BlueprintCallable, Category = "Attack")
    virtual void DoAttack(AActor* Boss);

    UFUNCTION(BlueprintCallable, Category = "Attack")
    virtual void EndWindup(AActor* Boss);
	
};
