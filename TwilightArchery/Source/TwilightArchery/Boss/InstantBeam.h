// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InstantBeam.generated.h"

class UProjectileMovementComponent;
class UBoxComponent;
class UNiagaraSystem;
class UNiagaraComponent;

UCLASS()
class TWILIGHTARCHERY_API AInstantBeam : public AActor
{
	GENERATED_BODY()

	bool bExploded = false;
	
public:	
	// Sets default values for this actor's properties
	AInstantBeam();

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Components")
	UBoxComponent* ProjectileCollision;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Components")
	UProjectileMovementComponent* ProjectileMovement;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boss")
	UNiagaraSystem* BeamAOEVFX;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boss")
	UNiagaraComponent* beam;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UDamageType> DamageType;

	float Damage;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundBase* ExplosionSound;

	UFUNCTION()
	void OnHit(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
