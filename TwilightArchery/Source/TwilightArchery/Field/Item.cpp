// Fill out your copyright notice in the Description page of Project Settings.


#include "Item.h"
#include "Components/BoxComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"
#include "../Player/MyCharacter.h"

AItem::AItem()
{
	PrimaryActorTick.bCanEverTick = true;

	ItemCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("ItemCollision"));
	SetRootComponent(ItemCollision);

	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	StaticMesh->SetupAttachment(ItemCollision);
	
	VisualEffect = CreateDefaultSubobject<UNiagaraComponent>(TEXT("Emitter"));
	StaticMesh->SetupAttachment(ItemCollision);

	StaticMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	Quantity = 1;
}


// Called when the game starts or when spawned
void AItem::BeginPlay()
{
	Super::BeginPlay();
	ItemCollision->OnComponentBeginOverlap.AddDynamic(this, &AItem::OnHit);

	if (StaticMesh)
	{
		SetMeshWithType();
	}
	

}

void AItem::OnHit(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (AMyCharacter* Player = Cast<AMyCharacter>(OtherComp->GetOwner()))
	{
		Quantity = Player->AddItem(Type, Quantity);

		if (Quantity < 1)
			this->Destroy();
	}
}

void AItem::SetType(EItemType NewType)
{
	Type = NewType;
	SetMeshWithType();
	SetEmitter();
}

void AItem::SetMeshWithType()
{
	switch (Type)
	{
	case EItemType::MEDKIT:
		StaticMesh->SetStaticMesh(LoadObject<UStaticMesh>(NULL, TEXT("/Game/PersonalAssets/Mesh/medkit/MedKit.MedKit")));
		break;

	default:
		StaticMesh->SetStaticMesh(LoadObject<UStaticMesh>(NULL, TEXT("/Game/PersonalAssets/Mesh/arrow/NewOriginArrow.NewOriginArrow")));
	}
}

void AItem::SetDespawn(float t)
{
	GetWorld()->GetTimerManager().SetTimer(DespawnHandle, this, &AItem::Despawn, t, false);
}

void AItem::Despawn()
{
	this->Destroy();
}

// Called every frame
void AItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

