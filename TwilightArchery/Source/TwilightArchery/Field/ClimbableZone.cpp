// Fill out your copyright notice in the Description page of Project Settings.


#include "ClimbableZone.h"
#include "Components/BoxComponent.h"
#include "Kismet/GameplayStatics.h"
#include "../Player/MyCharacter.h"

// Sets default values
AClimbableZone::AClimbableZone()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	WallCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("ProjectileCollision"));
	SetRootComponent(WallCollision);
}

void AClimbableZone::OnHit(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (AMyCharacter* PlayerCast = Cast<AMyCharacter>(OtherActor))
	{
		PlayerCast->bCanClimb = true;
		PlayerCast->ClimbZone = this;
	}
}

void AClimbableZone::OffHit(class UPrimitiveComponent* OverlappedComp, class AActor* OtherActor, class UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (AMyCharacter* PlayerCast = Cast<AMyCharacter>(OtherActor))
	{
		PlayerCast->StopClimb();
		PlayerCast->bCanClimb = false;
		PlayerCast->ClimbZone = nullptr;
		
	}
}

// Called when the game starts or when spawned
void AClimbableZone::BeginPlay()
{
	Super::BeginPlay();
	WallCollision->OnComponentBeginOverlap.AddDynamic(this, &AClimbableZone::OnHit);
	WallCollision->OnComponentEndOverlap.AddDynamic(this, &AClimbableZone::OffHit);
}

// Called every frame
void AClimbableZone::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

