// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Rocket.generated.h"

class UProjectileMovementComponent;
class UBoxComponent;
class UNiagaraSystem;

UCLASS()
class TWILIGHTARCHERY_API ARocket : public AActor
{

	GENERATED_BODY()
	

private:

	bool bExploded = false;

public:	
	// Sets default values for this actor's properties
	ARocket();

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Components")
	UBoxComponent* ProjectileCollision;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Components")
	class USphereComponent* ExplosionCollision;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Components")
	class USkeletalMeshComponent* SKMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Components")
	UProjectileMovementComponent* ProjectileMovement;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boss")
	UNiagaraSystem* RocketAOEVFX;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundBase* ExplosionSound;
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UDamageType> DamageType;

	float Damage;

	FTimerHandle TimerHandle_LifeTime;
	float LifeTime;

	UFUNCTION()
	void OnHit(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	void Delete();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
