// Fill out your copyright notice in the Description page of Project Settings.


#include "MyCharacter.h"
#include "../Boss/Boss_Pabo.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AMyCharacter::AMyCharacter()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.f);

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 500.f, 0.f);

	GetCharacterMovement()->JumpZVelocity = 500.f;
	GetCharacterMovement()->AirControl = 0.35f;

	DefaultFOV = 90.f;
	AimFOV = 60.f;
	DefaultOffset = FVector::Zero();
	AimOffset = FVector(100.f, 75.f, 45.f);

	PlayerState = State::IDLE;

	// Movement parameter
	DefaultZRotationRate = 500.f;
	AimZRotationRate = 1500.f;
	WalkSpeed = 800.f;
	SprintSpeed = 1600.f;
	DodgeSpeed = 2000.f;
	DodgeTime = 1.f;
	bIsDodging = false;
	bIsRunning = false;

	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.f;

	// Life parameter
	MaxLife = 100.f;
	Life = MaxLife;

	// Stamina parameter
	MaxStamina = 100.f;
	Stamina = MaxStamina;
	DelayBeforeRefill = 1.5f;
	RefilledStamina = 5.f;
	RefilledStaminaMultiplicator = 3.f;
	StaminaSprintDrain = 3.f;
	StaminaChargeDrain = 2.f;
	StaminaAttackDrain = 5.f;
	StaminaDodgeDrain = 10.f;
	bStaminaIsEmpty = false;
	bRefillingStamina = false;
	bCanRefillStamina = false;

	// Combat parameter
	HitToBoss = 0;
	ArrowPoolSize = 10;
	ArrowIndex = 0;
	ChargingTime = 0.f;
	MaxChargingTime = 2.f;
	CurrentArrowType = 0;
	MedkitEffect = 30.f;
	InvulnerabilityTime = 3.f;
	bIsInvulnerable = false;
	//bCanAttack = true;
	//Damage = 50;

	// Revive parameter
	LifeAfterRevive = 10.f;
	TimeBeforeRevive = 3.f;
	CurrentTimeBeforeRevive = 0.f;
	bCanRevive = false;
	bIsReviving = false;
	bRevivedPlayer = false;

	// Inventory parameter
	for (uint8 i = 0U; i < static_cast<uint8>(EItemType::COUNT); ++i)
	{
		Inventory.Add(static_cast<EItemType>(i), 0);

		if (i < static_cast<uint8>(EItemType::ARROW))
			MaxQuantity.Add(0);
	}

	ArrowMaxQuantity = 100;
	Inventory[EItemType::ARROW] = 10;
	Inventory[EItemType::FIRE_ARROW] = 10;
	Inventory[EItemType::ELECTRIC_ARROW] = 10;
	Inventory[EItemType::SLEEP_ARROW] = 10;
	Inventory[EItemType::SPECIAL_ARROW] = 10;

	MaxQuantity[static_cast<uint8>(EItemType::MEDKIT)] = 3;
	Inventory[EItemType::MEDKIT] = 1;

	// Other
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.f;
	CameraBoom->bUsePawnControlRotation = true;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	GetCapsuleComponent()->OnComponentBeginOverlap.AddDynamic(this, &AMyCharacter::OnOverlapBegin);
	GetCapsuleComponent()->OnComponentEndOverlap.AddDynamic(this, &AMyCharacter::OnOverlapEnd);
}



void AMyCharacter::BeginPlay()
{
	Super::BeginPlay();

	FOnTimelineFloat ProgressUpdate;
	ProgressUpdate.BindUFunction(this, FName("ChangeCamUpdate"));

	ChangeCamTimeline.AddInterpFloat(ChangeCamCurve, ProgressUpdate);

	TArray<AActor*> Boss;
	UGameplayStatics::GetAllActorsOfClass(this, ABoss_Pabo::StaticClass(), Boss);

	TArray<AActor*> Players;
	UGameplayStatics::GetAllActorsOfClass(this, AMyCharacter::StaticClass(), Players);

	CollisionParams.AddIgnoredActors(Boss);
	CollisionParams.AddIgnoredActors(Players);
}

void AMyCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	ChangeCamTimeline.TickTimeline(DeltaTime);
	UpdateStamina(DeltaTime);

	if (bIsDodging)
	{
		FVector DodgeDirection = GetVelocity();
		DodgeDirection.Z = 0.f;

		if (DodgeDirection.Length() < 0.1f)
			DodgeDirection = GetActorForwardVector();
		
		AddMovementInput(DodgeDirection, 1.f);
	}

	if (bIsClimbing)
	{
		FRotator a = FRotator(GetActorRotation().Pitch, -ClimbZone->GetActorRotation().Yaw, GetActorRotation().Roll);
		FQuat QuatRotation = FQuat(a);
		SetActorRotation(QuatRotation);
	}


	if (PlayerState == State::ATTK_CHARGE)
	{
		bAiming = true;
	}
	else { bAiming = false; }
	
	if (bIsReviving)
	{
		CurrentTimeBeforeRevive += DeltaTime;

		if (CurrentTimeBeforeRevive > TimeBeforeRevive)
			bRevivedPlayer = true;
	}
}

void AMyCharacter::ChangeCamUpdate(float Alpha)
{
	float NewFOV = FMath::Lerp(DefaultFOV, AimFOV, Alpha);
	FVector NewOffset = FMath::Lerp(DefaultOffset, AimOffset, Alpha);

	GetFollowCamera()->SetFieldOfView(NewFOV);
	GetCameraBoom()->SocketOffset = NewOffset;
}

float AMyCharacter::TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	if (!bIsInvulnerable && Life > 0.f)
	{
		Life -= DamageAmount;

		if (!(Life > 0.f))
		{
			if (PlayerState == State::ATTK_CHARGE)
			{
				CancelArrow();
				ChangeCamTimeline.Reverse();
			}

			GetCharacterMovement()->SetActive(false);
			GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
			Death();
		}else
		{
			if (HurtMontage)
			{
				GetMesh()->GetAnimInstance()->Montage_Play(HurtMontage);
			}
		}
	}

	return DamageAmount;
}

void AMyCharacter::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (Cast<AMyCharacter>(OtherActor))
	{
		if (OtherActor != this && Cast<AMyCharacter>(OtherActor)->GetLife() <= 0.f)
			bCanRevive = true;

		if (bRevivedPlayer)
		{
			bRevivedPlayer = false;
			CurrentTimeBeforeRevive = 0.f;
			Cast<AMyCharacter>(OtherActor)->Revive();
		}
	}
}

void AMyCharacter::OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex)
{
	if (OtherActor != this && Cast<AMyCharacter>(OtherActor))
	{
		bCanRevive = false;
		bIsReviving = false;
		CurrentTimeBeforeRevive = 0.f;
	}
}

// Called to bind functionality to input
void AMyCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
	}

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Started, this, &AMyCharacter::EnableMoveState);
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AMyCharacter::Move);
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Completed, this, &AMyCharacter::DisableMoveState);

		EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Started, this, &AMyCharacter::Sprint);
		EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Completed, this, &AMyCharacter::StopSprint);

		EnhancedInputComponent->BindAction(DodgeAction, ETriggerEvent::Started, this, &AMyCharacter::Dodge);

		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AMyCharacter::Look);

		EnhancedInputComponent->BindAction(ClimbAction, ETriggerEvent::Started, this, &AMyCharacter::StartClimb);
		
		EnhancedInputComponent->BindAction(AttackAction, ETriggerEvent::Started, this, &AMyCharacter::StartAttack);
		EnhancedInputComponent->BindAction(AttackAction, ETriggerEvent::Completed, this, &AMyCharacter::Fire);

		EnhancedInputComponent->BindAction(HealAction, ETriggerEvent::Started, this, &AMyCharacter::Heal);

		EnhancedInputComponent->BindAction(UpArrowTypeAction, ETriggerEvent::Started, this, &AMyCharacter::UpArrowType);
		EnhancedInputComponent->BindAction(DownArrowTypeAction, ETriggerEvent::Started, this, &AMyCharacter::DownArrowType);

		EnhancedInputComponent->BindAction(DropArrowAction, ETriggerEvent::Started, this, &AMyCharacter::DropArrow);
		EnhancedInputComponent->BindAction(DropMedkitAction, ETriggerEvent::Started, this, &AMyCharacter::DropMedkit);

		EnhancedInputComponent->BindAction(ReviveAction, ETriggerEvent::Started, this, &AMyCharacter::BeginRevive);
		EnhancedInputComponent->BindAction(ReviveAction, ETriggerEvent::Completed, this, &AMyCharacter::EndRevive);
		
		EnhancedInputComponent->BindAction(PauseAction, ETriggerEvent::Started, this, &AMyCharacter::Pause);
	}

	else
		UE_LOG(LogTemp, Error, TEXT("Enhanced Input component not found."));
}

void AMyCharacter::EnableMoveState(const struct FInputActionValue& Value)
{
	if (PlayerState != State::ATTK_CHARGE && PlayerState != State::CLIMBING)
	{
		if (bIsRunning)
		{
			PlayerState = State::SPRINT;
			GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
		}

		else
			PlayerState = State::WALK;
	}
}

void AMyCharacter::DisableMoveState(const struct FInputActionValue& Value)
{
	if (PlayerState == State::WALK || PlayerState == State::SPRINT)
		PlayerState = State::IDLE;
}

void AMyCharacter::Move(const FInputActionValue& Value)
{
	FVector2D MovementVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

		FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
		if (bIsClimbing)
		{
			RightDirection = GetActorRightVector();
			ForwardDirection = GetActorUpVector();
		}
		

		if (!bIsDodging)
		{
			if (bIsClimbing)
			{
				AddMovementInput(ForwardDirection, MovementVector.Y);
				ZWalk(MovementVector.Y);
			}else
			{
				AddMovementInput(ForwardDirection, MovementVector.Y);
			}
			
			AddMovementInput(RightDirection, MovementVector.X);
		}
	}
}


void AMyCharacter::ZWalk(float val)
{
	if (val < 0)
	{
		FHitResult OutHit;
		FCollisionQueryParams CollisionParameters;
		FVector End = GetActorLocation() - FVector(0, 0, 100);
		DrawDebugLine(GetWorld(), GetActorLocation(), End, FColor::Magenta, false, 25, 0, 5);
		TArray<AActor*> Players;
		UGameplayStatics::GetAllActorsOfClass(this, AMyCharacter::StaticClass(), Players);
		CollisionParameters.AddIgnoredActors(Players);

		if (GetWorld()->LineTraceSingleByChannel(OutHit, GetActorLocation(), End, ECC_WorldDynamic, CollisionParameters))
			StopClimb();
	}
}

void AMyCharacter::Sprint(const FInputActionValue& Value)
{
	if (!bStaminaIsEmpty && PlayerState != State::CLIMBING && !bIsDodging)
	{
		bIsRunning = true;

		if (!bIsDodging && PlayerState == State::WALK)
		{
			PlayerState = State::SPRINT;

			if (GetCharacterMovement()->IsActive())
				GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
		}
	}
}

void AMyCharacter::StopSprint(const FInputActionValue& Value)
{
	if (bIsRunning)
	{
		bIsRunning = false;

		if (PlayerState != State::ATTK_CHARGE)
		{
			if (PlayerState == State::SPRINT)
				PlayerState = State::WALK;

			else
				PlayerState = State::IDLE;


			if (GetCharacterMovement()->IsActive() && !bIsDodging)
				GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
		}
	}
}

void AMyCharacter::Dodge(const FInputActionValue& Value)
{
	if (PlayerState == State::ATTK_CHARGE)
	{
		CancelArrow();
		ChangeCamTimeline.Reverse();
	}

	if (!bStaminaIsEmpty && !bIsDodging && PlayerState != State::CLIMBING)
	{

		if (RollMontage)
		{
			GetMesh()->GetAnimInstance()->Montage_Play(RollMontage);
		}

		ChargingTime = 0.f;
		PlayerState = State::DODGE;

		if (GetCharacterMovement()->IsActive())
			GetCharacterMovement()->MaxWalkSpeed = DodgeSpeed;
	}
}

void AMyCharacter::Look(const FInputActionValue& Value)
{
	if (GetCharacterMovement()->IsActive())
	{
		FVector2D LookAxisVector = Value.Get<FVector2D>();

		if (Controller)
		{
			AddControllerYawInput(LookAxisVector.X);
			AddControllerPitchInput(-LookAxisVector.Y);
		}
	}
}

void AMyCharacter::StartClimb(const FInputActionValue& Value)
{
	if (PlayerState == State::CLIMBING)
	{
		StopClimb();
	}
	else
	{

		if (bCanClimb && ClimbZone && (PlayerState == State::IDLE || PlayerState == State::WALK || PlayerState == State::SPRINT ))
		{
			bIsRunning = false;
			bIsClimbing = true;
			PlayerState = State::CLIMBING;
			FRotator a = FRotator(GetActorRotation().Pitch, -ClimbZone->GetActorRotation().Yaw, GetActorRotation().Roll);
			FQuat QuatRotation = FQuat(a);
			SetActorRotation(QuatRotation);
			GetCharacterMovement()->GravityScale = 0.0f;
			GetCapsuleComponent()->SetEnableGravity(false);
			GetCharacterMovement()->Velocity = FVector(0, 0, 0);
			GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_Flying);

		}
	}
}

void AMyCharacter::StopClimb()
{
	if (PlayerState == State::CLIMBING)
	{
		if (GetCharacterMovement()->Velocity.Size() > 0)
		{
			PlayerState = State::WALK;
		}else
		{
			PlayerState = State::IDLE;
		}
		bIsClimbing = false;
		GetCharacterMovement()->GravityScale = 1.0f;
		GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_Walking);
		GetCapsuleComponent()->SetEnableGravity(true);
	}
	
}

void AMyCharacter::StartAttack(const FInputActionValue& Value)
{
	if (!bStaminaIsEmpty && Inventory[static_cast<EItemType>(static_cast<uint8>(EItemType::ARROW) + static_cast<uint8>(CurrentArrowType))] > 0)
	{
		if (PlayerState == State::SPRINT)
		{
			PlayerState = State::IDLE;

			if (GetCharacterMovement()->IsActive())
				GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
		}

		if (!bIsDodging && (PlayerState == State::IDLE || PlayerState == State::WALK) && GetCharacterMovement()->IsActive()/* && bCanAttack*/)
		{
			//UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();

			if (true/*AnimInstance && AttackMontage && AttackSound */)
			{
				PlayerState = State::ATTK_CHARGE;
				GetCharacterMovement()->RotationRate.Roll = AimZRotationRate;
				GetCharacterMovement()->bOrientRotationToMovement = false;
				GetCharacterMovement()->bUseControllerDesiredRotation = true;
				ChangeCamTimeline.Play();

				SpawningArrow(ArrowIndex, CurrentArrowType);
				ArrowIndex = (++ArrowIndex) % ArrowPoolSize;
				//AnimInstance->Montage_Play(AttackMontage);
				//UGameplayStatics::PlaySoundAtLocation(this, AttackSound, this->GetActorLocation());
				//bCanAttack = false;
			}
		}
	}
}

void AMyCharacter::Fire(const FInputActionValue& Value)
{
	if (PlayerState == State::ATTK_CHARGE && GetCharacterMovement()->IsActive()/* && bCanAttack*/)
	{
		//UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();

		if (true/*AnimInstance && AttackMontage && AttackSound */)
		{
			PlayerState = State::ATTK_FIRE;
			GetCharacterMovement()->RotationRate.Roll = DefaultZRotationRate;
			GetCharacterMovement()->bOrientRotationToMovement = true;
			GetCharacterMovement()->bUseControllerDesiredRotation = false;
			ChangeCamTimeline.Reverse();

			if (FireArrowMontage)
			{
				GetMesh()->GetAnimInstance()->Montage_Play(FireArrowMontage);
			}
			
			if (ChargingTime > MaxChargingTime)
			{
				ChargingTime = MaxChargingTime;
			}

			FireArrow(ChargingTime);
			--Inventory[static_cast<EItemType>(static_cast<uint8>(EItemType::ARROW) + static_cast<uint8>(CurrentArrowType))];
			ChargingTime = 0.f;
			//AnimInstance->Montage_Play(AttackMontage);
			//UGameplayStatics::PlaySoundAtLocation(this, AttackSound, this->GetActorLocation());
			//bCanAttack = false;
		}

		if (bIsRunning)
		{
			PlayerState = State::SPRINT;
			GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
		}
	}
}

void AMyCharacter::Heal(const FInputActionValue& Value)
{
	if (GetCharacterMovement()->IsActive() && Inventory[EItemType::MEDKIT] > 0 && Life < MaxLife)
	{
		Life += MedkitEffect;

		if (Life > MaxLife)
			Life = MaxLife;

		--Inventory[EItemType::MEDKIT];
	}
}

void AMyCharacter::UpArrowType(const FInputActionValue& Value)
{
	--CurrentArrowType;

	if (CurrentArrowType < 0)
		CurrentArrowType = static_cast<int>(static_cast<uint8>(EItemType::COUNT) - static_cast<uint8>(EItemType::ARROW)) - 1;
}

void AMyCharacter::DownArrowType(const FInputActionValue& Value)
{
	++CurrentArrowType;

	CurrentArrowType %= 5;
}

void AMyCharacter::DropArrow(const FInputActionValue& Value)
{
	if (Inventory[static_cast<EItemType>(static_cast<uint8>(EItemType::ARROW) + static_cast<uint8>(CurrentArrowType))] > 0)
	{
		FVector dir = GetActorForwardVector();
		FVector pos = GetActorLocation();
		FVector BasePos = FVector(pos.X + dir.X * 100, pos.Y + dir.Y * 500, GetActorLocation().Z + 2000);
		FVector BasePosEnd = FVector(pos.X + dir.X * 100, pos.Y + dir.Y * 500, GetActorLocation().Z - 1000);
		FHitResult OutHit;
		DrawDebugLine(GetWorld(), BasePos, BasePosEnd, FColor::Green, false, 25, 0, 5);

		FVector SpawnPoint = FVector(0, 0, 0);

		if (GetWorld()->LineTraceSingleByChannel(OutHit, BasePos, BasePosEnd, ECC_WorldDynamic, CollisionParams))
			SpawnPoint = OutHit.ImpactPoint;

		TSubclassOf<AItem> StaticItem = LoadClass<AItem>(nullptr, TEXT("/Game/PersonalAssets/Blueprint/BP_Item.BP_Item_C"));
		AItem* Item = GetWorld()->SpawnActor<AItem>(StaticItem, SpawnPoint + FVector(0, 0, 20), FRotator::ZeroRotator);
		if (Item)
		{

			Item->SetType(static_cast<EItemType>(static_cast<uint8>(EItemType::ARROW) + static_cast<uint8>(CurrentArrowType)));
			--Inventory[static_cast<EItemType>(static_cast<uint8>(EItemType::ARROW) + static_cast<uint8>(CurrentArrowType))];
		}
	}
}

void AMyCharacter::DropMedkit(const FInputActionValue& Value)
{
	if (Inventory[EItemType::MEDKIT] > 0)
	{
		FVector dir = GetActorForwardVector();
		FVector pos = GetActorLocation();
		FVector BasePos = FVector(pos.X + dir.X * 100, pos.Y + dir.Y * 500, GetActorLocation().Z + 2000);
		FVector BasePosEnd = FVector(pos.X + dir.X * 100, pos.Y + dir.Y * 500, GetActorLocation().Z - 1000);
		FHitResult OutHit;
		DrawDebugLine(GetWorld(), BasePos, BasePosEnd, FColor::Green, false, 25, 0, 5);

		FVector SpawnPoint = FVector(0, 0, 0);

		if (GetWorld()->LineTraceSingleByChannel(OutHit, BasePos, BasePosEnd, ECC_WorldDynamic, CollisionParams))
			SpawnPoint = OutHit.ImpactPoint;

		TSubclassOf<AItem> StaticItem = LoadClass<AItem>(nullptr, TEXT("/Game/PersonalAssets/Blueprint/BP_Item.BP_Item_C"));
		AItem* Item = GetWorld()->SpawnActor<AItem>(StaticItem, SpawnPoint + FVector(0, 0, 20), FRotator::ZeroRotator);
		if (Item)
		{
			Item->SetType(EItemType::MEDKIT);
			--Inventory[EItemType::MEDKIT];
		}
	}
}

void AMyCharacter::BeginRevive(const FInputActionValue& Value)
{
	if (bCanRevive)
		bIsReviving = true;
}

void AMyCharacter::EndRevive(const FInputActionValue& Value)
{
	CurrentTimeBeforeRevive = 0.f;
	bIsReviving = false;
}

void AMyCharacter::UpdateStamina(float DeltaTime)
{
	switch (PlayerState)
	{
	case State::IDLE:
		if (bRefillingStamina)
		{
			Stamina += RefilledStamina * RefilledStaminaMultiplicator * DeltaTime;

			if (Stamina > MaxStamina)
			{
				Stamina = MaxStamina;
				bRefillingStamina = false;
			}
		}

		else if (!bCanRefillStamina)
		{
			bCanRefillStamina = true;
			GetWorld()->GetTimerManager().SetTimer(DelayRefillStaminaTimer, this, &AMyCharacter::ActivateStaminaRefill, DelayBeforeRefill, false);
		}

		break;

	case State::WALK:
		if (bRefillingStamina)
		{
			Stamina += RefilledStamina * DeltaTime;

			if (Stamina > MaxStamina)
			{
				Stamina = MaxStamina;
				bRefillingStamina = false;
			}
		}

		else if (!bCanRefillStamina)
		{
			bCanRefillStamina = true;
			GetWorld()->GetTimerManager().SetTimer(DelayRefillStaminaTimer, this, &AMyCharacter::ActivateStaminaRefill, DelayBeforeRefill, false);
		}

		break;

	case State::SPRINT:
		bCanRefillStamina = false;
		bRefillingStamina = false;
		Stamina -= StaminaSprintDrain * DeltaTime;
		break;
	case State::CLIMBING:
		bCanRefillStamina = false;
		bRefillingStamina = false;
		Stamina -= StaminaClimbDrain * DeltaTime;
		break;

	case State::DODGE:
		bCanRefillStamina = false;
		bRefillingStamina = false;
		Stamina -= StaminaDodgeDrain;
		PlayerState = State::WALK;
		break;

	case State::ATTK_CHARGE:
		bCanRefillStamina = false;
		bRefillingStamina = false;
		Stamina -= StaminaChargeDrain * DeltaTime;
		ChargingTime += DeltaTime;
		ChargingArrow();
		break;

	case State::ATTK_FIRE:
		bCanRefillStamina = false;
		bRefillingStamina = false;
		Stamina -= StaminaAttackDrain;
		PlayerState = State::WALK;
		break;

	default:
		break;
	}

	if (Stamina < 0.f)
	{
		bStaminaIsEmpty = true;
		
		if (PlayerState == State::CLIMBING)
		{
			StopClimb();
		}

		if (PlayerState == State::SPRINT)
		{
			PlayerState = State::WALK;
			GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
		}

		else if (PlayerState == State::ATTK_CHARGE)
			Fire(true);
	}

	if (bStaminaIsEmpty && Stamina == MaxStamina)
		bStaminaIsEmpty = false;
}

void AMyCharacter::DesactivateDodgeMovement()
{
	bIsDodging = false;

	if (GetCharacterMovement())
	{
		GetCharacterMovement()->RotationRate.Roll = DefaultZRotationRate;
		GetCharacterMovement()->bOrientRotationToMovement = true;
		GetCharacterMovement()->bUseControllerDesiredRotation = false;

		if (bIsRunning)
		{
			PlayerState = State::SPRINT;
			GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
		}

		else
		{
			PlayerState = State::WALK;
			GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
		}
	}
}

void AMyCharacter::ActivateStaminaRefill()
{
	if (bCanRefillStamina)
		bRefillingStamina = true;
}

int AMyCharacter::AddItem(EItemType type, int val)
{
	Inventory[type] += val;
	int surplus;

	if (static_cast<uint8>(type) >= static_cast<uint8>(EItemType::ARROW))
	{
		int NbArrow = 0;

		for (uint8 i = static_cast<uint8>(EItemType::ARROW); i < static_cast<uint8>(EItemType::COUNT); ++i)
			NbArrow += Inventory[static_cast<EItemType>(i)];

		surplus = NbArrow - ArrowMaxQuantity;
	}

	else
		surplus = Inventory[type] - MaxQuantity[static_cast<uint8>(type)];

	if (surplus > 0)
	{
		Inventory[type] -= surplus;
		return surplus;
	}

	return 0;
}
