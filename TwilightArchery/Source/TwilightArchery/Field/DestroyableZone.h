// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DestroyableZone.generated.h"


class UBoxComponent;
class UNiagaraSystem;

UCLASS()
class TWILIGHTARCHERY_API ADestroyableZone : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ADestroyableZone();

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Components")
	UBoxComponent* ZoneCollision;

	bool bExploded = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats", meta = (AllowPrivateAccess = "true"))
	int Health;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boss")
	UNiagaraSystem* SmokeVFX;

	UFUNCTION()
	void TakeDmg(int DamageDealt, FVector pos);

	UFUNCTION()
	void BuildingBreakSFX(FVector Pos);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundBase* BuildingBreak;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
