// Fill out your copyright notice in the Description page of Project Settings.


#include "CustomNotify.h"
#include "Boss_Pabo.h"
#include "../MyGameModeBase.h"
#include "NiagaraFunctionLibrary.h"

void UCustomNotify::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	AActor* Owner = MeshComp->GetOwner();

	if (Owner)
	{
		ABoss_Pabo* BossActor = Cast<ABoss_Pabo>(Owner);

		if(BossActor)
			BossActor->BossAttacks[BossActor->CurrentAttackID]->EndWindup(BossActor);
	}
}

void UCustomNotifySlap::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	AActor* Owner = MeshComp->GetOwner();

	if (Owner)
	{
		ABoss_Pabo* BossActor = Cast<ABoss_Pabo>(Owner);

		if (BossActor)
			BossActor->DeactivateSlap();
	}
}

void UCustomNotifyExplosion::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	AActor* Owner = MeshComp->GetOwner();

	if (Owner)
	{
		ABoss_Pabo* BossActor = Cast<ABoss_Pabo>(Owner);

		if (BossActor)
		{
			UNiagaraFunctionLibrary::SpawnSystemAtLocation(BossActor->_getUObject()/*GetWorld()*/, BossActor->Explosion, BossActor->GetActorLocation(), FRotator::ZeroRotator, BossActor->GetActorRelativeScale3D() /*FVector{1500.f, 1500.f, 1500.f}*/);
		}
	}
}

void UCustomNotifyWin::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	if (MeshComp->GetWorld())
	{
		AMyGameModeBase* GameMode = static_cast<AMyGameModeBase*>(MeshComp->GetWorld()->GetAuthGameMode());

		if (GameMode)
		{
			GameMode->End(true);
		}
	}
}