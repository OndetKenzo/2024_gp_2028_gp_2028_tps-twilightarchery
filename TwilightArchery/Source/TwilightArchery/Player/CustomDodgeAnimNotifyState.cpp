// Fill out your copyright notice in the Description page of Project Settings.


#include "CustomDodgeAnimNotifyState.h"

void UCustomDodgeAnimNotifyState::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	AMyCharacter* Player = static_cast<AMyCharacter*>(MeshComp->GetOwner());

	if (Player)
		Player->EnableDodge();
}

void UCustomDodgeAnimNotifyState::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	AMyCharacter* Player = static_cast<AMyCharacter*>(MeshComp->GetOwner());

	if (Player)
		Player->DesactivateDodgeMovement();
}