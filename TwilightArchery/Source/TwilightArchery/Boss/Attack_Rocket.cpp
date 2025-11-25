// Fill out your copyright notice in the Description page of Project Settings.


#include "Attack_Rocket.h"
#include "Boss_Pabo.h"
#include "Rocket.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"


void UAttack_Rocket::DoAttack(AActor* Boss)
{
	if (Boss)
	{
		USkeletalMeshComponent* SkeletalMeshComp = Boss->FindComponentByClass<USkeletalMeshComponent>();
		if (SkeletalMeshComp != nullptr && Montage != nullptr && SkeletalMeshComp->GetAnimInstance())
		{
			SkeletalMeshComp->GetAnimInstance()->Montage_Play(Montage);
		}
		else
		{
			if (SkeletalMeshComp == nullptr)
			{
				UE_LOG(LogTemp, Warning, TEXT("No SkeletalMesh!"));
			}
			if (Anim == nullptr)
			{
				UE_LOG(LogTemp, Warning, TEXT("No AnimInstance!"));
			}
		}
	}
}

void UAttack_Rocket::EndWindup(AActor* Boss)
{
	ABoss_Pabo* CastBoss = Cast<ABoss_Pabo>(Boss);

	if (!CastBoss)
		return;

	int Loops = 1;
	if (CastBoss->bRageMode)
	{
		Loops = 5;
	}
	FVector RocketSpawn = FVector(120.f, 0.0f, 0.92f);
	for (int i = 0; i < Loops;i++)
	{
		TSubclassOf<ARocket> RocketBP = LoadClass<ARocket>(nullptr, TEXT("/Game/PersonalAssets/Blueprint/BP_Rocket.BP_Rocket_C"));
		
		ARocket* Rocket = GetWorld()->SpawnActor<ARocket>(RocketBP, CastBoss->GetActorTransform().TransformPosition(RocketSpawn), CastBoss->GetActorRotation());

		Rocket->Damage = Damage;

		if (Rocket)
		{
			FVector InitialDirection = Rocket->GetActorForwardVector();
			FVector DirectionTweak = Rocket->GetActorRightVector();
			float RandFloat = FMath::RandRange(-10000, 10000);
			Rocket->ProjectileMovement->Velocity = (InitialDirection * 10000) + (DirectionTweak * RandFloat);

			float RandSpeed = FMath::RandRange(1500, 4000);
			Rocket->ProjectileMovement->InitialSpeed = RandSpeed;
			Rocket->ProjectileMovement->MaxSpeed = RandSpeed;
			float RandTargetting = FMath::RandRange(10000, 15000);
			Rocket->ProjectileMovement->HomingAccelerationMagnitude = RandTargetting;

			USceneComponent* TargetComponent = CastBoss->Target->GetRootComponent();
			Rocket->ProjectileMovement->HomingTargetComponent = TargetComponent;
		}
	}
	
	//VFX
	if (CastBoss->RocketLaunchVFX)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), CastBoss->RocketLaunchVFX, CastBoss->GetActorTransform().TransformPosition(RocketSpawn), CastBoss->GetActorRotation());
	}
}

