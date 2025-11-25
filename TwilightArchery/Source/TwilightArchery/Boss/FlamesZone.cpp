// Fill out your copyright notice in the Description page of Project Settings.


#include "FlamesZone.h"
#include "Kismet/GameplayStatics.h"
#include "Boss_Pabo.h"
#include <Components/BoxComponent.h>
#include <TwilightArchery/Player/MyCharacter.h>


// Sets default values
AFlamesZone::AFlamesZone()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	HitBox = CreateDefaultSubobject<UBoxComponent>(TEXT("DetectionZone"));
	RootComponent = HitBox;

	DPS = 2.f;
	DamageInterval = 1.f;
	LifeTime = 10.f;
}

// Called when the game starts or when spawned
void AFlamesZone::BeginPlay()
{
	Super::BeginPlay();
	GetWorld()->GetTimerManager().SetTimer(TimerHandle_Damage, this, &AFlamesZone::ApplyDmg, DamageInterval, true);
	GetWorld()->GetTimerManager().SetTimer(TimerHandle_LifeTime, this, &AFlamesZone::Delete, LifeTime, false);

	HitBox->OnComponentBeginOverlap.AddDynamic(this, &AFlamesZone::OnOverlapBegin);
	HitBox->OnComponentEndOverlap.AddDynamic(this, &AFlamesZone::OnOverlapEnd);
}

void AFlamesZone::ApplyDmg()
{
	for (int i = 0; i < PlayersInFlames.Num(); i++)
	{
		UGameplayStatics::ApplyDamage(PlayersInFlames[i], DPS, nullptr, this, DamageType);
	}
}

// Called every frame
void AFlamesZone::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AFlamesZone::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (ACharacter* Player = Cast<ACharacter>(OtherComponent->GetOwner()))
	{
		PlayersInFlames.Add(Player);
	}
}

void AFlamesZone::OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex)
{
	PlayersInFlames.Remove(OtherActor);
}

void AFlamesZone::Delete()
{
	this->Destroy();
}
