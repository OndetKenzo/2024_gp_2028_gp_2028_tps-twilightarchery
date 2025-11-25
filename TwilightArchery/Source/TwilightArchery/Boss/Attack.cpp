// Fill out your copyright notice in the Description page of Project Settings.


#include "Attack.h"
#include "Animation/AnimSequence.h"
#include "Components/SkeletalMeshComponent.h"

void UAttack::DoAttack(AActor* Boss)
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

void UAttack::EndWindup(AActor* Boss)
{

}
