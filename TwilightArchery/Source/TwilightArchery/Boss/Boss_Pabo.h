#pragma once
#include "CoreMinimal.h"
#include "Attack.h"
#include "GameFramework/Character.h"
#include "Boss_Pabo.generated.h"

class UNiagaraSystem;
UCLASS()
class TWILIGHTARCHERY_API ABoss_Pabo : public ACharacter
{
	GENERATED_BODY()


private:
	/*UFUNCTION()
	void Attack();*/
	UFUNCTION()
	void ResetCooldown();
	UFUNCTION()
	void SetUpBossAttacks();
	UFUNCTION()
	void SetUpBossAttack(UAttack* attack, float damage, float cooldown, const FString path);


	UFUNCTION()
	void GettingSaucy();
	UFUNCTION()
	void StopRageModo();
	UFUNCTION()
	void Recovering();
	UFUNCTION()
	void StopRecovering();

	bool cd = false; //Pour debug

	FTimerHandle TimerHandle_DoT;
	FTimerHandle TimerHandle_DoT_Duration;
	float CurrentDoTDamage; //Current total DPS
	int32 CurrentStacks; //Number of stack
	float DoTDuration;

	void ApplyDoTTick();
	void StopDoT();
	void ApplyOrStackDoT(float DamagePerSecond, float Duration);

public:
	// Sets default values for this character's properties
	ABoss_Pabo();

	UFUNCTION()
	void BossAttack(int AttackId);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boss")
	TArray<UAttack*> BossAttacks;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boss")
	AActor* Target;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boss")
	UNiagaraSystem* RocketLaunchVFX;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boss")
	UNiagaraSystem* BeamVFX;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boss")
	UNiagaraSystem* Explosion;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boss")
	UAnimMontage* DeathMont;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Boss")
	UCapsuleComponent* HitBox;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DamageZone")
	TArray<class UDamagableZone*> DamageZones;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Life")
	float MaxLife;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Life")
	float Life;

	int CurrentAttackID = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AttackMultiplier;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float CurrentAttackMultiplier;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AttackSpeedMultiplier;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float CurrentAttackSpeedMultiplier;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bAttackCooldown = false;

	//Rage Gauge
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int CurrentRageGauge;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int MaxRageGauge;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float RageDamageMultiplier;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float RageAttackSpeedMultiplier;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bRageMode = false;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bRecover = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float RageModeDuration;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float RecoverDuration;
	FTimerHandle FuzeTimerHandle;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bIsDead = false;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UDamageType> DamageType;

	class UBehaviorTree* GetBehaviorTree() const;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UMaterialInterface* BaseMat;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UMaterialInterface* RageMat;

	UFUNCTION()
	float MyTakeDamage(float DamageAmount, AController* EventInstigator, AActor* DamageCauser);
	UFUNCTION()
	void SetDamageZone();
	UFUNCTION()
	void OnDamagableZoneBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnSlapBoxBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	void SetSlap();
	void ActivateSlap();
	void DeactivateSlap();

	// Called every frame
	virtual void Tick(float DeltaTime) override;
	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	UBehaviorTree* Tree;
};
