// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Item.generated.h"

UENUM(BlueprintType)
enum class EItemType : uint8
{
	MEDKIT,
	ARROW,
	FIRE_ARROW,
	ELECTRIC_ARROW,
	SLEEP_ARROW,
	SPECIAL_ARROW,
	COUNT
};

class UBoxComponent;
class UNiagaraComponent;

UCLASS()
class TWILIGHTARCHERY_API AItem : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	
	AItem();

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Components")
	UBoxComponent* ItemCollision;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* StaticMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UNiagaraComponent* VisualEffect;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ItemType")
	EItemType Type = EItemType::MEDKIT;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Quantity")
	int Quantity;

	UFUNCTION()
	void OnHit(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void SetType(EItemType NewType);

	UFUNCTION()
	void SetMeshWithType();

	UFUNCTION()
	void SetDespawn(float t);

	UFUNCTION()
	void Despawn();

	FTimerHandle DespawnHandle;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintImplementableEvent)
	void SetEmitter();

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
