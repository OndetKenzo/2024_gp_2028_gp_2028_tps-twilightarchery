// Fill out your copyright notice in the Description page of Project Settings.


#include "CustomInvulAnimNotifyState.h"

void UCustomInvulAnimNotifyState::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	AMyCharacter* Player = static_cast<AMyCharacter*>(MeshComp->GetOwner());

	if (Player)
	{
		Player->SetInvulnerability(true);
	}
}

void UCustomInvulAnimNotifyState::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	AMyCharacter* Player = static_cast<AMyCharacter*>(MeshComp->GetOwner());

	if (Player)
		Player->SetInvulnerability(false);
}