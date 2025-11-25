// Fill out your copyright notice in the Description page of Project Settings.


#include "Rocket.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Components/BoxComponent.h"
#include "Components/SphereComponent.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"
#include "Boss_Pabo.h"
#include "DamagableZone.h"
#include "../Field/DestroyableZone.h"
#include "FlamesZone.h"

// Sets default values
ARocket::ARocket()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	ProjectileCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("ProjectileCollision"));
	SetRootComponent(ProjectileCollision);
	ProjectileCollision->SetRelativeRotation(FRotator::ZeroRotator);

	ExplosionCollision = CreateDefaultSubobject<USphereComponent>(TEXT("ExplosionCollision"));
	ExplosionCollision->SetupAttachment(ProjectileCollision);

	SKMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Mesh"));
	SKMesh->SetupAttachment(ProjectileCollision);

	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
	ProjectileMovement->UpdatedComponent = ProjectileCollision;
	ProjectileMovement->bIsHomingProjectile = true;
	ProjectileMovement->HomingAccelerationMagnitude = 3000;
	ProjectileMovement->InitialSpeed = 1500.f;
	ProjectileMovement->MaxSpeed = 1500.f;
	ProjectileMovement->bRotationFollowsVelocity = true;
	ProjectileMovement->ProjectileGravityScale = 0.0f;

	ExplosionCollision->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);

	bExploded = false;
	LifeTime = 0.5f;
}

void ARocket::OnHit(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& Hit)
{
	if (!bExploded && !Cast<ABoss_Pabo>(OtherComp->GetOwner()) && !Cast<UDamagableZone>(OtherComp->GetOwner()) && !Cast<ARocket>(OtherComp->GetOwner()) && !Cast<AFlamesZone>(OtherComp->GetOwner()))
	{
		bExploded = true;

		//Hitbox
		TArray<TEnumAsByte<EObjectTypeQuery>> traceObjectTypes;
		traceObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECollisionChannel::ECC_Pawn));

		TArray<AActor*> ignoreActors;
		TArray<AActor*> outActors;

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

		float radius = 250.0f;
		FVector sphereSpawnLocation = GetActorLocation();
		UKismetSystemLibrary::SphereOverlapActors(GetWorld(), sphereSpawnLocation, radius, traceObjectTypes, nullptr, ignoreActors, outActors);

		ExplosionCollision->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

		ProjectileMovement->SetActive(false);
		SKMesh->SetVisibility(false);

		if (RocketAOEVFX)
		{
			UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), RocketAOEVFX, sphereSpawnLocation);
		}

		GetWorld()->GetTimerManager().SetTimer(TimerHandle_LifeTime, this, &ARocket::Delete, LifeTime, false);
	}
}

void ARocket::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	ExplosionCollision = Cast<USphereComponent>(OverlappedComponent);
	if (ACharacter* Player = Cast<ACharacter>(OtherComponent->GetOwner()))
	{
		UGameplayStatics::ApplyDamage(Player, Damage, nullptr, this, DamageType);
	}
}

void ARocket::Delete()
{
	this->Destroy();
}

// Called when the game starts or when spawned
void ARocket::BeginPlay()
{
	Super::BeginPlay();
	ProjectileCollision->OnComponentBeginOverlap.AddDynamic(this, &ARocket::OnHit);
	ExplosionCollision->OnComponentBeginOverlap.AddDynamic(this, &ARocket::OnOverlapBegin);
}

// Called every frame
void ARocket::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

