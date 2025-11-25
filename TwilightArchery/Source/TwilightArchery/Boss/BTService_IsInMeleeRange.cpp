// Fill out your copyright notice in the Description page of Project Settings.


#include "BTService_IsInMeleeRange.h"
#include "BossAIController.h"
#include "Boss_Pabo.h"
#include "GameFramework/Character.h"
#include "Runtime/Engine/Classes/Kismet/GameplayStatics.h"
#include "Runtime/Engine/Classes/Engine//World.h"
#include "BehaviorTree//BlackboardComponent.h"

UBTService_IsInMeleeRange::UBTService_IsInMeleeRange()
{
	bNotifyBecomeRelevant = true;
	NodeName = TEXT("Is Player In Melee Range");
}

void UBTService_IsInMeleeRange::OnBecomeRelevant(UBehaviorTreeComponent& OwnerComponent, uint8* NodeMemory)
{
	ABossAIController* const Controller = Cast<ABossAIController>(OwnerComponent.GetAIOwner());
	ABoss_Pabo* const Boss = Cast<ABoss_Pabo>(Controller->GetPawn());

	ACharacter* const Player = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);

	//write true or false to the blackboard key
	OwnerComponent.GetBlackboardComponent()->SetValueAsBool(GetSelectedBlackboardKey(), Boss->GetDistanceTo(Player) <= MaxRange);
}
