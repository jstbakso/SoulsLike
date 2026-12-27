#pragma once

#include "Components/ActorComponent.h"
#include "Core/SoulTypes.h"
#include "SoulCombatComponent.generated.h"

class ASoulPlayerCharacter;
class UAnimMontage;
class UCameraShakeBase;
class UEnhancedInputComponent;
class UInputAction;
class UNiagaraSystem;
class UPlayMontageCallbackProxy;
class USoundBase;

/** BPC_Combat의 부모. 플레이어의 타겟 락, 콤보 공격, 검 판정, 구르기를 담당한다. */
UCLASS(Blueprintable, ClassGroup = (Soul), meta = (BlueprintSpawnableComponent))
class SOULLIKE_API USoulCombatComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	USoulCombatComponent();

	void SetupInput(UEnhancedInputComponent& Input);

	void BeginDamageTrace();
	void EndDamageTrace();

	UFUNCTION(BlueprintPure, Category = "Soul|Combat")
	bool IsDodging() const { return bIsDodging; }

	UFUNCTION(BlueprintPure, Category = "Soul|Combat")
	bool IsAttacking() const { return bIsAttacking; }

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Soul|Attack")
	float SwordDamage = 10.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Soul|Attack")
	float AttackRadius = 30.f;

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UPROPERTY(EditDefaultsOnly, Category = "Soul|Input")
	TObjectPtr<UInputAction> AttackAction;

	UPROPERTY(EditDefaultsOnly, Category = "Soul|Input")
	TObjectPtr<UInputAction> DodgeAction;

	UPROPERTY(EditDefaultsOnly, Category = "Soul|Input")
	TObjectPtr<UInputAction> LockAction;

	UPROPERTY(EditDefaultsOnly, Category = "Soul|Attack")
	TObjectPtr<UAnimMontage> AttackMontage;

	UPROPERTY(EditDefaultsOnly, Category = "Soul|Attack")
	TObjectPtr<USoundBase> HitSound;

	UPROPERTY(EditDefaultsOnly, Category = "Soul|Attack")
	TArray<TObjectPtr<UNiagaraSystem>> DamageEffects;

	UPROPERTY(EditDefaultsOnly, Category = "Soul|Attack")
	TSubclassOf<UCameraShakeBase> AttackSuccessShake;

	/** 공격을 시작하는 데 필요한 최소 스태미나이자 한 타마다 드는 비용 */
	UPROPERTY(EditDefaultsOnly, Category = "Soul|Attack")
	double AttackStaminaCost = 10.0;

	UPROPERTY(EditDefaultsOnly, Category = "Soul|Dodge")
	TObjectPtr<UAnimMontage> DodgeForwardMontage;

	UPROPERTY(EditDefaultsOnly, Category = "Soul|Dodge")
	TObjectPtr<UAnimMontage> DodgeLeftMontage;

	UPROPERTY(EditDefaultsOnly, Category = "Soul|Dodge")
	TObjectPtr<UAnimMontage> DodgeBackMontage;

	UPROPERTY(EditDefaultsOnly, Category = "Soul|Dodge")
	TObjectPtr<UAnimMontage> DodgeRightMontage;

	/** 구르기를 시작하는 데 필요한 최소 스태미나 (실제 소모량과 다르다) */
	UPROPERTY(EditDefaultsOnly, Category = "Soul|Dodge")
	double DodgeMinStamina = 10.0;

	UPROPERTY(EditDefaultsOnly, Category = "Soul|Dodge")
	double DodgeStaminaCost = 25.0;

	/** 타겟 위에 띄우는 마커 (BP_TargetLockWidget) */
	UPROPERTY(EditDefaultsOnly, Category = "Soul|Target Lock")
	TSubclassOf<AActor> TargetLockMarkerClass;

	UPROPERTY(EditDefaultsOnly, Category = "Soul|Target Lock")
	float TargetLockDistance = 1000.f;

	UPROPERTY(EditDefaultsOnly, Category = "Soul|Target Lock")
	float TargetLockRadius = 150.f;

	UPROPERTY(EditAnywhere, Category = "Soul|Debug")
	bool bDrawDebugTraces = true;

private:
	void HandleLockInput();
	void HandleAttackInput();
	void HandleDodgeInput();

	void LockTarget(AActor* Target);
	void UnlockTarget();
	void DestroyMarker();
	void SetStrafing(bool bStrafing) const;

	void DamageTrace();
	void ConsumeAttackStamina() const;
	void UpdateMovementDirection();
	UAnimMontage* GetDodgeMontage() const;

	UFUNCTION()
	void HandleAttackNotify(FName NotifyName);

	UFUNCTION()
	void HandleAttackFinished(FName NotifyName);

	UFUNCTION()
	void HandleDodgeFinished(FName NotifyName);

	UPROPERTY(Transient)
	TObjectPtr<ASoulPlayerCharacter> Player;

	UPROPERTY(Transient)
	TObjectPtr<AActor> TargetLockActor;

	UPROPERTY(Transient)
	TObjectPtr<AActor> TargetLockMarker;

	UPROPERTY(Transient)
	TObjectPtr<UPlayMontageCallbackProxy> AttackProxy;

	UPROPERTY(Transient)
	TObjectPtr<UPlayMontageCallbackProxy> DodgeProxy;

	ESoulMovementDirection MovementDirection = ESoulMovementDirection::Forward;
	bool bIsAttacking = false;
	bool bComboQueued = false;
	bool bIsDodging = false;

	FTimerHandle DamageTraceTimer;
	/** 한 번 맞힌 뒤 다시 맞힐 수 있을 때까지의 대기 */
	FTimerHandle HitCooldownTimer;
};
