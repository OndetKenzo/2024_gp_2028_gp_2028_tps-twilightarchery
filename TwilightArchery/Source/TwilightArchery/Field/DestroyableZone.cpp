// Fill out your copyright notice in the Description page of Project Settings.


#include "DestroyableZone.h"
#include "Components/BoxComponent.h"
#include "../Boss/Rocket.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
ADestroyableZone::ADestroyableZone()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	ZoneCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("ZoneCollision"));
	SetRootComponent(ZoneCollision);

}

void ADestroyableZone::BuildingBreakSFX(FVector Pos)
{
	UGameplayStatics::PlaySoundAtLocation(GetWorld(), BuildingBreak, Pos);
}


void ADestroyableZone::TakeDmg(int DamageDealt,FVector pos)
{
	Health -= DamageDealt;
	if (SmokeVFX)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), SmokeVFX, pos);
	}
	if (Health <= 0)
	{
		this->Destroy();
		
	}
}

// Called when the game starts or when spawned
void ADestroyableZone::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ADestroyableZone::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

