// Fill out your copyright notice in the Description page of Project Settings.


#include "CharacterAnimInstance.h"
#include "MyCharacter.h"

void UCharacterAnimInstance::UpdateAnimationProperties(float dt)
{
	if (MyCharacter == nullptr)
	{
		MyCharacter = Cast<AMyCharacter>(TryGetPawnOwner());
	}

	if (MyCharacter)
	{
		FVector v{ MyCharacter->GetVelocity() };
		v.Z = 0;
		Speed = v.Size();

		FVector v2{ MyCharacter->GetVelocity() };
		SpeedXZ = v2.Size();

		bAiming = MyCharacter->bAiming;
	}
}

void UCharacterAnimInstance::NativeInitializeAnimation()
{
	MyCharacter = Cast<AMyCharacter>(TryGetPawnOwner());
}
