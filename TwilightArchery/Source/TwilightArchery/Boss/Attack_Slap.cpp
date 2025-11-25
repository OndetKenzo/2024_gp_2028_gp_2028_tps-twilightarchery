// Fill out your copyright notice in the Description page of Project Settings.

#include "Attack_Slap.h"
#include "Boss_Pabo.h"

void UAttack_Slap::DoAttack(AActor* Boss)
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

void UAttack_Slap::EndWindup(AActor* Boss)
{
	ABoss_Pabo* CastBoss = Cast<ABoss_Pabo>(Boss);

	if (!CastBoss)
		return;
	
	CastBoss->ActivateSlap();
}
