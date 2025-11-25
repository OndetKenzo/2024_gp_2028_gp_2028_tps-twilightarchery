// Fill out your copyright notice in the Description page of Project Settings.


#include "ItemSpawner.h"
#include "Item.h"
#include "../Boss/Boss_Pabo.h"
#include "../Player/MyCharacter.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AItemSpawner::AItemSpawner()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	MinSizedPoint = GetActorLocation() + MinPoint;
	MaxSizedPoint = GetActorLocation() + MaxPoint;
}

void AItemSpawner::SpawnItem()
{
	if (!bSpawnCd)
	{
		bSpawnCd = true;

		float RandX = FMath::RandRange(MinSizedPoint.X, MaxSizedPoint.X);
		float RandY = FMath::RandRange(MinSizedPoint.Y, MaxSizedPoint.Y);
		FVector BasePos = FVector(RandX, RandY, GetActorLocation().Z + 2000);
		FVector BasePosEnd = FVector(RandX, RandY, GetActorLocation().Z - 1000);
		FHitResult OutHit;
		DrawDebugLine(GetWorld(), BasePos, BasePosEnd, FColor::Green, false, 25, 0, 5);

		FVector SpawnPoint = FVector(0, 0, 0);

		if (GetWorld()->LineTraceSingleByChannel(OutHit, BasePos, BasePosEnd, ECC_WorldDynamic, CollisionParams))
		{
			SpawnPoint = OutHit.ImpactPoint;
		}

		//FVector(RandX, RandY, 20)
		TSubclassOf<AItem> StaticItem = LoadClass<AItem>(nullptr, TEXT("/Game/PersonalAssets/Blueprint/BP_Item.BP_Item_C"));
		AItem* Item = GetWorld()->SpawnActor<AItem>(StaticItem, SpawnPoint + FVector(0,0,20), FRotator::ZeroRotator);
		if (Item)
		{
			Item->SetType((EItemType)FMath::RandRange(0, static_cast<int32>(EItemType::COUNT) - 1));

			if (bItemDespawn)
				Item->SetDespawn(ItemDespawnTime);
		}
		
		float RandCD = FMath::RandRange(MinCD, MaxCD);
		GetWorld()->GetTimerManager().SetTimer(SpawnCooldown, this, &AItemSpawner::ResetCD, RandCD, false);
	}
}

void AItemSpawner::ResetCD()
{
	bSpawnCd = false;
}

// Called when the game starts or when spawned
void AItemSpawner::BeginPlay()
{
	Super::BeginPlay();

	TArray<AActor*> Boss;
	UGameplayStatics::GetAllActorsOfClass(this, ABoss_Pabo::StaticClass(), Boss);

	TArray<AActor*> Players;
	UGameplayStatics::GetAllActorsOfClass(this, AMyCharacter::StaticClass(), Players);

	CollisionParams.AddIgnoredActors(Boss);
	CollisionParams.AddIgnoredActors(Players);
}



// Called every frame
void AItemSpawner::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	MinSizedPoint = GetActorLocation() + MinPoint;
	MaxSizedPoint = GetActorLocation() + MaxPoint;
	SpawnItem();
}
