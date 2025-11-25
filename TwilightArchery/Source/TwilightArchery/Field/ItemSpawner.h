// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ItemSpawner.generated.h"

UCLASS()
class TWILIGHTARCHERY_API AItemSpawner : public AActor
{
	GENERATED_BODY()

private:

	FVector MinSizedPoint;

	FVector MaxSizedPoint;
	
public:	
	// Sets default values for this actor's properties
	AItemSpawner();


	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SpawnParams", meta = (AllowPrivateAccess = "true"))
	FVector MinPoint;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SpawnParams", meta = (AllowPrivateAccess = "true"))
	FVector MaxPoint;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SpawnParams", meta = (AllowPrivateAccess = "true"))
	float MinCD;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SpawnParams", meta = (AllowPrivateAccess = "true"))
	float MaxCD;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SpawnParams", meta = (AllowPrivateAccess = "true"))
	bool bItemDespawn = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SpawnParams", meta = (AllowPrivateAccess = "true"))
	float ItemDespawnTime;

	FTimerHandle SpawnCooldown;

	bool bSpawnCd = false;

	UFUNCTION()
	void SpawnItem();

	UFUNCTION()
	void ResetCD();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	FCollisionQueryParams CollisionParams;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
