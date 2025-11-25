// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FlamesZone.generated.h"

UCLASS()
class TWILIGHTARCHERY_API AFlamesZone : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AFlamesZone();

	// Damage per seconde
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Damage")
	float DPS;

	// Time between each damage
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Damage")
	float DamageInterval;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float LifeTime;
	;
	// Timer
	FTimerHandle TimerHandle_Damage;
	FTimerHandle TimerHandle_LifeTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Damage")
	class UBoxComponent* HitBox;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AActor* FireBall;

	TArray<AActor*> PlayersInFlames;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UDamageType> DamageType;

	void ApplyDmg();

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex);
	void Delete();
	// Called every frame
	virtual void Tick(float DeltaTime) override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
};
