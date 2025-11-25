// Fill out your copyright notice in the Description page of Project Settings.

#include "Boss_Pabo.h"
#include "Components/CapsuleComponent.h"
#include "DamagableZone.h"
#include "TwilightArchery/Player/Arrow.h"
#include "Kismet/GameplayStatics.h"
#include "Attack.h"
#include "Attack_Rocket.h"
#include "Attack_Slap.h"
#include "Attack_FireBall.h"
#include "Kismet/KismetMathLibrary.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Attack_InstantBeam.h"
#include "../Field/Item.h"
#include "BossAIController.h"
#include "../Field/DestroyableZone.h"
#include <TwilightArchery/Player/MyCharacter.h>

void ABoss_Pabo::BossAttack(int AttackId)
{
	if (!bIsDead && !bRecover && !bAttackCooldown && !BossAttacks.IsEmpty())
	{
		bAttackCooldown = true;
		FTimerHandle FuzeTimerHandleAttacks;
		CurrentAttackID = AttackId;
		BossAttacks[AttackId]->DoAttack(this);
		GetWorld()->GetTimerManager().SetTimer(FuzeTimerHandleAttacks, this, &ABoss_Pabo::ResetCooldown, BossAttacks[AttackId]->Cooldown * CurrentAttackSpeedMultiplier, false);
	}
}

void ABoss_Pabo::ResetCooldown()
{
	bAttackCooldown = false;
}

//Il faut setup les attaques ici
void ABoss_Pabo::SetUpBossAttacks()
{
	UAttack* Rocket = NewObject<UAttack_Rocket>(this, UAttack_Rocket::StaticClass(), TEXT("NewBossAttack"));
	if (!Rocket)
	{ 
		return;
	} 
	else
	{ 
		SetUpBossAttack(Rocket, 5.0, 2.0, FString(TEXT("/Game/Boss_Pabo/Animation/Montages/Attack_Rocket_Montage.Attack_Rocket_Montage")));
	}

	UAttack* Beam = NewObject<UAttack_InstantBeam>(this, UAttack_InstantBeam::StaticClass(), TEXT("NewBossAttack2"));
	if(!Beam)
	{ 
		return; 
	}
	else
	{
		SetUpBossAttack(Beam, 15.0, 1, FString(TEXT("/Game/Boss_Pabo/Animation/Montages/Attack_InstantBeam_Montage.Attack_InstantBeam_Montage")));
	}

	UAttack* Slap = NewObject<UAttack_Slap>(this, UAttack_Slap::StaticClass(), TEXT("SlapAttack"));
	if (!Slap)
	{
		return;
	}
	else
	{
		SetUpBossAttack(Slap, 10.0, 0.2, FString(TEXT("/Game/Boss_Pabo/Animation/Montages/Attack_Slap_Montage.Attack_Slap_Montage")));
	}

	UAttack* FireBall = NewObject<UAttack_FireBall>(this, UAttack_FireBall::StaticClass(), TEXT("FireBall_Attack"));
	if (!FireBall)
	{
		return;
	}
	else
	{
		SetUpBossAttack(FireBall, 10.0, 1.0, FString(TEXT("/Game/Boss_Pabo/Animation/Montages/Attack_FireBall_Montage.Attack_FireBall_Montage")));
	}
}

void ABoss_Pabo::SetUpBossAttack(UAttack* attack,float damage,float cooldown,const FString path)
{
	attack->Damage = damage;
	attack->Cooldown = cooldown;
	const TCHAR* Text = path.GetCharArray().GetData();
	UAnimMontage* Mont = LoadObject<UAnimMontage>(NULL, Text);
	if (Mont == nullptr)
	{
		return;
	}
	attack->Montage = Mont;
	BossAttacks.Add(attack);
}

void ABoss_Pabo::GettingSaucy()
{
	if (!bRageMode)
	{
		bRageMode = true;
		CurrentAttackMultiplier = RageDamageMultiplier;
		CurrentAttackSpeedMultiplier = RageAttackSpeedMultiplier;

		GetMesh()->SetMaterial(0, RageMat);

		GetWorld()->GetTimerManager().SetTimer(FuzeTimerHandle, this, &ABoss_Pabo::StopRageModo, RageModeDuration, false);
	}
}

void ABoss_Pabo::StopRageModo()
{
	if (bRageMode)
	{
		GetMesh()->SetMaterial(0, BaseMat);
		bRageMode = false;
		CurrentRageGauge = 0;
		CurrentAttackMultiplier = AttackMultiplier;
		CurrentAttackSpeedMultiplier = AttackSpeedMultiplier;
		Recovering();
	}
}

void ABoss_Pabo::Recovering()
{
	if (!bRecover)
	{
		bRecover = true;

		GetWorld()->GetTimerManager().SetTimer(FuzeTimerHandle, this, &ABoss_Pabo::StopRecovering, RecoverDuration, false);
	}
}

void ABoss_Pabo::StopRecovering()
{
	if (bRecover)
	{
		bRecover = false;
	}
}

void ABoss_Pabo::ApplyDoTTick()
{
	if (CurrentDoTDamage > 0)
	{
		MyTakeDamage(CurrentDoTDamage, nullptr, nullptr);
	}
}

void ABoss_Pabo::StopDoT()
{
	//Renitialize variables
	CurrentStacks = 0;
	CurrentDoTDamage = 0.0f;
	DoTDuration = 0.f;

	GetWorld()->GetTimerManager().ClearTimer(TimerHandle_DoT);
	GetWorld()->GetTimerManager().ClearTimer(TimerHandle_DoT_Duration);
}

void ABoss_Pabo::ApplyOrStackDoT(float DamagePerSecond, float Duration)
{
	//Stacks Damage
	CurrentStacks += 1;
	CurrentDoTDamage += DamagePerSecond;
	DoTDuration = Duration;

	//If no timer, begin DoT
	if (!GetWorld()->GetTimerManager().IsTimerActive(TimerHandle_DoT))
	{
		GetWorld()->GetTimerManager().SetTimer(TimerHandle_DoT, this, &ABoss_Pabo::ApplyDoTTick, 2.0f, true);
	}

	// Refresh DoT duration
	GetWorld()->GetTimerManager().SetTimer(TimerHandle_DoT_Duration, this, &ABoss_Pabo::StopDoT, DoTDuration, false);
}

ABoss_Pabo::ABoss_Pabo()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	SetDamageZone();
	SetSlap();
	MaxLife = 1000.f;
	Life = MaxLife;
	AttackMultiplier = 1.0;
	CurrentAttackMultiplier = AttackMultiplier;
	AttackSpeedMultiplier = 1.0;
	CurrentAttackSpeedMultiplier = AttackSpeedMultiplier;
}

// Called when the game starts or when spawned
void ABoss_Pabo::BeginPlay()
{
	Super::BeginPlay();
	for (int i = 0; i < 12; ++i)
	{
		DamageZones[i]->OnComponentBeginOverlap.AddDynamic(this, &ABoss_Pabo::OnDamagableZoneBeginOverlap);
	}
	SetUpBossAttacks();
	HitBox->OnComponentBeginOverlap.AddDynamic(this, &ABoss_Pabo::OnSlapBoxBeginOverlap);
	HitBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}	

// Called every frame
void ABoss_Pabo::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (GetMesh()->GetAnimInstance()->Montage_GetIsStopped(DeathMont) && bIsDead)
	{
		Destroy();
	}
}

// Called to bind functionality to input
void ABoss_Pabo::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

void ABoss_Pabo::SetDamageZone()
{
	TArray<TArray<int>> NearZoneIndices = { {1, 10, 11}, {0, 2, 3, 6, 7}, {1, 4}, {1, 5}, {2}, {3}, {1, 8}, {1, 9}, {6}, {7}, {0}, {0} };

	TArray<FName> NameArray = { FName("Head"), FName("Spine"),
		FName("RightArm"), FName("LeftArm"),
		FName("RightForeArm"), FName("LeftForeArm"),
		FName("RightUpLeg"), FName("LeftUpLeg"),
		FName("RightLeg"), FName("LeftLeg"),
		FName("RightAntena"), FName("LeftAntena") };

	for (int i = 0; i < NameArray.Num(); ++i)
	{
		DamageZones.Add(CreateDefaultSubobject<UDamagableZone>(NameArray[i]));

		if (DamageZones[i])
		{
			if (GetMesh())
				DamageZones[i]->SetupAttachment(GetMesh(), NameArray[i]);
		}
	}

	for (int i = 0; i < NameArray.Num(); ++i)
	{
		for (int boxIndex : NearZoneIndices[i])
			DamageZones[i]->NearZoneList.Add(boxIndex);
	}
}

void ABoss_Pabo::OnDamagableZoneBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!bIsDead)
	{
		AArrow* Arrow = Cast<AArrow>(OtherActor);
		UDamagableZone* DamagableZone = Cast<UDamagableZone>(OverlappedComponent);
		if (Arrow != nullptr)
		{	
			MyTakeDamage(Arrow->GetDamage() * DamagableZone->DamageMultiplicator, nullptr, OtherActor);
			if (Arrow->Type == 1)//Fire
			{
				ApplyOrStackDoT(0.1, 10.f);
			}
			if (Arrow->Type == 2)//Elec
			{
				for (int i : DamagableZone->NearZoneList)
				{
					MyTakeDamage(Arrow->GetDamage() * DamageZones[i]->DamageMultiplicator / 2.f, nullptr, OtherActor);
				}
			}
			if (Arrow->Type == 3)//Sleep
			{
				if (!bRageMode)
				{
					CurrentRageGauge -= 6;
					if (CurrentRageGauge <= 0)
					{
						CurrentRageGauge = 0;
					}
				}
			}
		}
	}
}

void ABoss_Pabo::OnSlapBoxBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	UCapsuleComponent* Slap = Cast<UCapsuleComponent>(OverlappedComponent);
	if (ACharacter * Player = Cast<ACharacter>(OtherComp->GetOwner()))
	{
		UGameplayStatics::ApplyDamage(Player, BossAttacks[2]->Damage, nullptr, this, DamageType);
	}
	if (ADestroyableZone* DZone = Cast<ADestroyableZone>(OtherComp->GetOwner()))
	{
		DZone->BuildingBreakSFX(GetActorLocation());
		DZone->TakeDmg(1, HitBox->GetComponentLocation());
	}
}

void ABoss_Pabo::SetSlap()
{
	HitBox = CreateDefaultSubobject<UCapsuleComponent>(TEXT("HitBox"));
	HitBox->SetupAttachment(GetMesh(), "RightForeArm");
}

void ABoss_Pabo::ActivateSlap()
{
	HitBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
}

void ABoss_Pabo::DeactivateSlap()
{
	HitBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}


UBehaviorTree* ABoss_Pabo::GetBehaviorTree() const
{
	return Tree;
}

float ABoss_Pabo::MyTakeDamage(float DamageAmount, AController* EventInstigator, AActor* DamageCauser)
{
	Life -= DamageAmount;


	if (!bRageMode && !bRecover)
	{
		CurrentRageGauge++;
		if (CurrentRageGauge == MaxRageGauge)
		{
			GettingSaucy();
		}
	}
	if (Life <= 0.f)
	{
		bIsDead = true;
		ABossAIController* BossController = Cast<ABossAIController>(GetController());
		BossController->UnPossess();
		GetCharacterMovement()->DisableMovement();
		UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
		AnimInstance->Montage_Play(DeathMont);
	}
	return DamageAmount;
}
