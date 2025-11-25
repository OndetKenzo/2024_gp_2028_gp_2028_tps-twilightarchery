// Fill out your copyright notice in the Description page of Project Settings.


#include "FireBall.h"
#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Boss_Pabo.h"
#include "DamagableZone.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraFunctionLibrary.h"
#include "FlamesZone.h"
#include "TwilightArchery/Player/Arrow.h"
#include "../Field/DestroyableZone.h"

// Sets default values
AFireBall::AFireBall()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	FireBallCollision = CreateDefaultSubobject<USphereComponent>(TEXT("ProjectileCollision"));
	SetRootComponent(FireBallCollision);
	FireBallCollision->SetRelativeRotation(FRotator::ZeroRotator);

	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
	ProjectileMovement->UpdatedComponent = FireBallCollision;
	ProjectileMovement->InitialSpeed = 1500.f;
	ProjectileMovement->MaxSpeed = 1500.f;
	ProjectileMovement->ProjectileGravityScale = 0.0f;

	bIsExploded = false;
}

void AFireBall::OnHit(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!bIsExploded && !Cast<AArrow>(OtherComp->GetOwner()) && !Cast<ABoss_Pabo>(OtherComp->GetOwner()) && !Cast<UDamagableZone>(OtherComp->GetOwner()) && !Cast<AFireBall>(OtherComp->GetOwner()) && !Cast<AFlamesZone>(OtherComp->GetOwner()))
	{
		bIsExploded = true;

		TSubclassOf<AFlamesZone> BPFlamesZone = LoadClass<AFlamesZone>(nullptr, TEXT("/Game/PersonalAssets/Blueprint/BP_FlamesZone.BP_FlamesZone_C"));
		AFlamesZone* FlamesZone = GetWorld()->SpawnActor<AFlamesZone>(BPFlamesZone, GetActorLocation(), GetActorRotation());

		if (bIsRage)
		{
			FlamesZone->SetActorRelativeScale3D(FVector{ FlamesZone->GetActorScale().X * 3, FlamesZone->GetActorScale().Y * 3, FlamesZone->GetActorScale().Z });
		}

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
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), FireSound, GetActorLocation());

		//Hitbox
		TArray<TEnumAsByte<EObjectTypeQuery>> traceObjectTypes;
		traceObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECollisionChannel::ECC_Pawn));

		TArray<AActor*> ignoreActors;
		TArray<AActor*> outActors;
		float radius = 200.0f;
		FVector sphereSpawnLocation = GetActorLocation();
		UKismetSystemLibrary::SphereOverlapActors(GetWorld(), sphereSpawnLocation, radius, traceObjectTypes, nullptr, ignoreActors, outActors);
		this->Destroy();
	}
}

// Called when the game starts or when spawned
void AFireBall::BeginPlay()
{
	Super::BeginPlay();
	FireBallCollision->OnComponentBeginOverlap.AddDynamic(this, &AFireBall::OnHit);
}

// Called every frame
void AFireBall::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

