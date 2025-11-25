// Fill out your copyright notice in the Description page of Project Settings.


#include "Arrow.h"

#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"

// Sets default values
AArrow::AArrow()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Collider = CreateDefaultSubobject<UBoxComponent>(TEXT("Collider"));
	Collider->SetupAttachment(RootComponent);

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(Collider);

	ProjMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("Projectile movement"));

	ProjMovement->bRotationFollowsVelocity = false;
	ProjMovement->ProjectileGravityScale = 0.f;
	ProjMovement->InitialSpeed = 0.f;

	DefaultSpeed = 2500.f;
	Damage = 5.f;
	Type = 0;
	bBossHasBeenHit = false;
}

// Called when the game starts or when spawned
void AArrow::BeginPlay()
{
	Super::BeginPlay();

	Collider->OnComponentBeginOverlap.AddDynamic(this, &AArrow::OnArrowBeginOverlap);
}

// Called every frame
void AArrow::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
