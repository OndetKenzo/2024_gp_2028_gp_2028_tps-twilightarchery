// Fill out your copyright notice in the Description page of Project Settings.


#include "Attack_FireBall.h"
#include "Boss_Pabo.h"
#include "FireBall.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"

void UAttack_FireBall::DoAttack(AActor* Boss)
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

void UAttack_FireBall::EndWindup(AActor* Boss)
{
	ABoss_Pabo* CastBoss = Cast<ABoss_Pabo>(Boss);

	if (!CastBoss)
		return;

	TSubclassOf<AFireBall> BPFireBall = LoadClass<AFireBall>(nullptr, TEXT("/Game/PersonalAssets/Blueprint/BP_FireBall.BP_FireBall_C"));
	FVector FireBallSpawn = FVector(120.0f, 15.f, -16.f);
	AFireBall* FireBall = GetWorld()->SpawnActor<AFireBall>(BPFireBall, CastBoss->GetActorTransform().TransformPosition(FireBallSpawn), CastBoss->GetActorRotation());

	FireBall->bIsRage = CastBoss->bRageMode;
	FireBall->Damage = Damage;

	if (FireBall)
	{
		FVector InitialDirection = CastBoss->Target->GetActorLocation() - FireBall->GetActorLocation();
		InitialDirection.Normalize();

		FireBall->ProjectileMovement->Velocity = (InitialDirection * 1000);
	}
}