// Fill out your copyright notice in the Description page of Project Settings.


#include "Attack_InstantBeam.h"
#include "DrawDebugHelpers.h"
#include "Boss_Pabo.h"
#include "InstantBeam.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"


void UAttack_InstantBeam::DoAttack(AActor* Boss)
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

void UAttack_InstantBeam::EndWindup(AActor* Boss)
{
	ABoss_Pabo* CastBoss = Cast<ABoss_Pabo>(Boss);

	if (CastBoss)
	{
		FHitResult OutHit;
		FVector Offset = FVector(0, 380.0f, -70.0f);
		FVector Start = Boss->GetActorLocation() + Offset;

		FVector ForwardVector = Boss->GetActorForwardVector();
		FVector End = CastBoss->Target->GetActorLocation();
		FCollisionQueryParams CollisionParams;

		CollisionParams.AddIgnoredActor(CastBoss);

		FVector BeamDirection = (End - Start);
		BeamDirection.Normalize();
		TSubclassOf<AInstantBeam> BeamBP = LoadClass<AInstantBeam>(nullptr, TEXT("/Game/PersonalAssets/Blueprint/BP_InstantBeam.BP_InstantBeam_C"));
		AInstantBeam* Beam = GetWorld()->SpawnActor<AInstantBeam>(BeamBP, Start, CastBoss->GetActorRotation());

		Beam->Damage = Damage;

		if (CastBoss->bRageMode)
		{
			Beam->ProjectileMovement->Velocity = BeamDirection * 100000;
			CastBoss->BeamVFX = LoadObject<UNiagaraSystem>(nullptr, TEXT("/Game/PersonalAssets/VFX/InstantBeamRage"));
		}
		else
		{
			Beam->ProjectileMovement->Velocity = BeamDirection * 15000;
			CastBoss->BeamVFX = LoadObject<UNiagaraSystem>(nullptr, TEXT("/Game/PersonalAssets/VFX/InstantBeam"));
		}
		

		if (Boss->ActorLineTraceSingle(OutHit, Start, End, ECC_WorldStatic, CollisionParams))
		{
			if (CastBoss->BeamVFX)
			{
				UNiagaraComponent* beam = UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), CastBoss->BeamVFX, Start);
				beam->SetNiagaraVariableVec3(FString("Beam End"), Beam->GetActorLocation());
				Beam->beam = beam;
			}
		}
	}

	

}

