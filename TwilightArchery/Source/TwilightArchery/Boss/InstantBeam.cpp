// Fill out your copyright notice in the Description page of Project Settings.


#include "InstantBeam.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Components/BoxComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Boss_Pabo.h"
#include "DamagableZone.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"
#include "../Field/DestroyableZone.h"
#include "FlamesZone.h"

// Sets default values
AInstantBeam::AInstantBeam()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	ProjectileCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("ProjectileCollision"));
	SetRootComponent(ProjectileCollision);
	ProjectileCollision->SetRelativeRotation(FRotator::ZeroRotator);

	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
	ProjectileMovement->UpdatedComponent = ProjectileCollision;
}

void AInstantBeam::OnHit(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!bExploded && !Cast<ABoss_Pabo>(OtherComp->GetOwner()) && !Cast<UDamagableZone>(OtherComp->GetOwner()) && !Cast<AInstantBeam>(OtherComp->GetOwner()) && !Cast<AFlamesZone>(OtherComp->GetOwner()))
	{
		bExploded = true;

		if (ADestroyableZone* DZone = Cast<ADestroyableZone>(OtherComp->GetOwner()))
		{
			DZone->BuildingBreakSFX(GetActorLocation());
			DZone->TakeDmg(1, GetActorLocation());
		}

		if (ACharacter* Player = Cast<ACharacter>(OtherComp->GetOwner()))
		{
			UGameplayStatics::ApplyDamage(Player, Damage, nullptr, this, DamageType);
		}
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), ExplosionSound, GetActorLocation());

		//Hitbox
		TArray<TEnumAsByte<EObjectTypeQuery>> traceObjectTypes;
		traceObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECollisionChannel::ECC_Pawn));

		TArray<AActor*> ignoreActors;
		TArray<AActor*> outActors;

		float radius = 250.0f;
		FVector sphereSpawnLocation = GetActorLocation();
		UKismetSystemLibrary::SphereOverlapActors(GetWorld(), sphereSpawnLocation, radius, traceObjectTypes, nullptr, ignoreActors, outActors);

		if (BeamAOEVFX)
		{
			UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), BeamAOEVFX, sphereSpawnLocation);
		}
		this->Destroy();
	}
}

// Called when the game starts or when spawned
void AInstantBeam::BeginPlay()
{
	Super::BeginPlay();
	ProjectileCollision->OnComponentBeginOverlap.AddDynamic(this, &AInstantBeam::OnHit);
}

// Called every frame
void AInstantBeam::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (beam)
	{
		beam->SetNiagaraVariableVec3(FString("Beam End"), GetActorLocation());
	}
}

