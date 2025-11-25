// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../Field/Item.h"
#include "CoreMinimal.h"
#include "Components/TimelineComponent.h"
#include "GameFramework/Character.h"
#include "MyCharacter.generated.h"

UCLASS()
class TWILIGHTARCHERY_API AMyCharacter : public ACharacter
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	class USpringArmComponent* CameraBoom;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	class UCameraComponent* FollowCamera;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Camera, meta = (AllowPrivateAccess = "true"))
	class UCurveFloat* ChangeCamCurve;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Camera, meta = (AllowPrivateAccess = "true"))
	float DefaultFOV;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Camera, meta = (AllowPrivateAccess = "true"))
	float AimFOV;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Camera, meta = (AllowPrivateAccess = "true"))
	FVector DefaultOffset;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Camera, meta = (AllowPrivateAccess = "true"))
	FVector AimOffset;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputMappingContext* DefaultMappingContext;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputAction* JumpAction;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputAction* MoveAction;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputAction* SprintAction;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputAction* DodgeAction;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputAction* LookAction;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputAction* ClimbAction;
	/*UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputAction* HealAction;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputAction* DropHealAction;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputAction* DropArrowAction;*/
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputAction* AttackAction;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputAction* HealAction;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputAction* UpArrowTypeAction;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputAction* DownArrowTypeAction;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputAction* DropArrowAction;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputAction* DropMedkitAction;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputAction* ReviveAction;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputAction* PauseAction;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UDamageType> DamageType;

	/*UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Montage", meta = (AllowPrivateAccess = "true"))
	UAnimMontage* HurtMontage;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Montage", meta = (AllowPrivateAccess = "true"))
	UAnimMontage* AttackMontages;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound", meta = (AllowPrivateAccess = "true"))
	class USoundCue* AttackSounds;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Test", meta = (AllowPrivateAccess = "true"))
	class UParticleSystem* HitVFX;*/


protected:
	
	enum class State : int
	{
		IDLE,
		WALK,
		SPRINT,
		DODGE,
		ATTK_CHARGE,
		ATTK_FIRE,
		CLIMBING
	};

	State PlayerState;

	FTimeline ChangeCamTimeline;
	UFUNCTION()
	void ChangeCamUpdate(float Alpha);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Life", meta = (AllowPrivateAccess = "true"))
	float MaxLife;
	UPROPERTY(BlueprintReadWrite, Category = "Life", meta = (AllowPrivateAccess = "true"))
	float Life;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina", meta = (AllowPrivateAccess = "true"))
	float MaxStamina;
	UPROPERTY(BlueprintReadWrite, Category = "Stamina", meta = (AllowPrivateAccess = "true"))
	float Stamina;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina", meta = (AllowPrivateAccess = "true"))
	float DelayBeforeRefill;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina", meta = (AllowPrivateAccess = "true"))
	float RefilledStamina;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina", meta = (AllowPrivateAccess = "true"))
	float RefilledStaminaMultiplicator;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina", meta = (AllowPrivateAccess = "true"))
	float StaminaSprintDrain;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina", meta = (AllowPrivateAccess = "true"))
	float StaminaChargeDrain;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina", meta = (AllowPrivateAccess = "true"))
	float StaminaAttackDrain;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina", meta = (AllowPrivateAccess = "true"))
	float StaminaDodgeDrain;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina", meta = (AllowPrivateAccess = "true"))
	float StaminaClimbDrain;
	UPROPERTY(BlueprintReadOnly, Category = "Stamina", meta = (AllowPrivateAccess = "true"))
	bool bStaminaIsEmpty;
	UPROPERTY(BlueprintReadOnly, Category = "Stamina", meta = (AllowPrivateAccess = "true"))
	bool bRefillingStamina;
	UPROPERTY(BlueprintReadOnly, Category = "Stamina", meta = (AllowPrivateAccess = "true"))
	bool bCanRefillStamina;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement", meta = (AllowPrivateAccess = "true"))
	float DefaultZRotationRate;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement", meta = (AllowPrivateAccess = "true"))
	float AimZRotationRate;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement", meta = (AllowPrivateAccess = "true"))
	float WalkSpeed;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement", meta = (AllowPrivateAccess = "true"))
	float SprintSpeed;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement", meta = (AllowPrivateAccess = "true"))
	float DodgeSpeed;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement", meta = (AllowPrivateAccess = "true"))
	float DodgeTime;
	UPROPERTY(BlueprintReadOnly, Category = "Movement", meta = (AllowPrivateAccess = "true"))
	bool bIsDodging;
	UPROPERTY(BlueprintReadOnly, Category = "Movement", meta = (AllowPrivateAccess = "true"))
	bool bIsRunning;

	FTimerHandle DelayRefillStaminaTimer;

	//Climbing shi
	UPROPERTY(BlueprintReadOnly, Category = "Movement", meta = (AllowPrivateAccess = "true"))
	bool bIsClimbing;


	void ZWalk(float val);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat", meta = (AllowPrivateAccess = "true"))
	int HitToBoss;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat", meta = (AllowPrivateAccess = "true"))
	int ArrowPoolSize;
	UPROPERTY(BlueprintReadOnly, Category = "Combat", meta = (AllowPrivateAccess = "true"))
	int ArrowIndex;
	UPROPERTY(BlueprintReadOnly, Category = "Combat", meta = (AllowPrivateAccess = "true"))
	float ChargingTime;
	UPROPERTY(BlueprintReadOnly, Category = "Combat", meta = (AllowPrivateAccess = "true"))
	float MaxChargingTime;
	UPROPERTY(BlueprintReadOnly, Category = "Combat", meta = (AllowPrivateAccess = "true"))
	int CurrentArrowType;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat", meta = (AllowPrivateAccess = "true"))
	float MedkitEffect;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat", meta = (AllowPrivateAccess = "true"))
	float InvulnerabilityTime;
	UPROPERTY(BlueprintReadOnly, Category = "Combat", meta = (AllowPrivateAccess = "true"))
	bool bIsInvulnerable;
	/*UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat", meta = (AllowPrivateAccess = "true"))
	bool bCanAttack;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat", meta = (AllowPrivateAccess = "true"))
	float Damage;*/

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Revive", meta = (AllowPrivateAccess = "true"))
	float LifeAfterRevive;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Revive", meta = (AllowPrivateAccess = "true"))
	float TimeBeforeRevive;
	UPROPERTY(BlueprintReadOnly, Category = "Revive", meta = (AllowPrivateAccess = "true"))
	float CurrentTimeBeforeRevive;
	UPROPERTY(BlueprintReadOnly, Category = "Revive", meta = (AllowPrivateAccess = "true"))
	bool bCanRevive;
	UPROPERTY(BlueprintReadOnly, Category = "Revive", meta = (AllowPrivateAccess = "true"))
	bool bIsReviving;
	UPROPERTY(BlueprintReadOnly, Category = "Revive", meta = (AllowPrivateAccess = "true"))
	bool bRevivedPlayer;

	UPROPERTY(BlueprintReadOnly, Category = "Inventory", meta = (AllowPrivateAccess = "true"))
	TMap<EItemType, int> Inventory;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory", meta = (AllowPrivateAccess = "true"))
	TArray<int> MaxQuantity;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory", meta = (AllowPrivateAccess = "true"))
	int ArrowMaxQuantity;

	FCollisionQueryParams CollisionParams;

	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	void EnableMoveState(const struct FInputActionValue& Value);
	void DisableMoveState(const struct FInputActionValue& Value);

	void Move(const struct FInputActionValue& Value);
	void Sprint(const struct FInputActionValue& Value);
	void StopSprint(const struct FInputActionValue& Value);
	void Dodge(const struct FInputActionValue& Value);
	void Look(const struct FInputActionValue& Value);
	void StartAttack(const struct FInputActionValue& Value);
	void Fire(const struct FInputActionValue& Value);
	void Heal(const struct FInputActionValue& Value);
	void UpArrowType(const struct FInputActionValue& Value);
	void DownArrowType(const struct FInputActionValue& Value);
	void DropArrow(const struct FInputActionValue& Value);
	void DropMedkit(const struct FInputActionValue& Value);
	void BeginRevive(const struct FInputActionValue& Value);
	void EndRevive(const struct FInputActionValue& Value);
	UFUNCTION(BlueprintImplementableEvent)
	void Pause(const struct FInputActionValue& Value);

	UFUNCTION(BlueprintImplementableEvent)
	void SpawningArrow(int _ArrowIndex, int _ArrowType);
	UFUNCTION(BlueprintImplementableEvent)
	void ChargingArrow();
	UFUNCTION(BlueprintImplementableEvent)
	void FireArrow(float _ChargingTime);
	UFUNCTION(BlueprintImplementableEvent)
	void CancelArrow();

	void UpdateStamina(float DeltaTime);
	void ActivateStaminaRefill();

	void StartClimb(const FInputActionValue& Value);

	UFUNCTION(BlueprintImplementableEvent)
	void Death();
	UFUNCTION(BlueprintImplementableEvent)
	void Revive();
	

public:
	// Sets default values for this character's properties
	AMyCharacter();

	State GetPlayerState() { return PlayerState; }
	bool bAiming = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attack")
	UAnimMontage* FireArrowMontage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	UAnimMontage* RollMontage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	UAnimMontage* DeathMontage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	UAnimMontage* HurtMontage;

	void StopClimb();

	UPROPERTY(BlueprintReadOnly, Category = "Movement", meta = (AllowPrivateAccess = "true"))
	bool bCanClimb = false;

	UPROPERTY(BlueprintReadOnly, Category = "Movement", meta = (AllowPrivateAccess = "true"))
	AActor* ClimbZone = nullptr;

	// Called every frame
	virtual void Tick(float DeltaTime) override;

	//UFUNCTION(BlueprintImplementableEvent)
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex);

	void DesactivateDodgeMovement();

	FORCEINLINE class USpringArmComponent* GetCameraBoom() const { return CameraBoom; }
	FORCEINLINE class UCameraComponent* GetFollowCamera() const { return FollowCamera; }

	FORCEINLINE float GetLife() const { return Life; }
	FORCEINLINE float GetMaxLife() const { return MaxLife; }
	FORCEINLINE float GetStamina() const { return Stamina; }
	FORCEINLINE float GetMaxStamina() const { return MaxStamina; }
	FORCEINLINE float GetNbItem(EItemType type) const { return Inventory[type]; }
	FORCEINLINE void SetInvulnerability(bool Val) { bIsInvulnerable = Val; }
	FORCEINLINE void EnableDodge() { bIsDodging = true; }
	int AddItem(EItemType type, int val);
	FORCEINLINE int GetHit() const { return HitToBoss; }
	//FORCEINLINE void SetCanAttack(bool _bCanAttack) { bCanAttack = _bCanAttack; }
};
