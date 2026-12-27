#pragma once

#include "GameFramework/Character.h"
#include "Interfaces/SoulDamageInterface.h"
#include "Interfaces/SoulEnemyInterface.h"
#include "SoulEnemy.generated.h"

class UPlayMontageCallbackProxy;
class USceneComponent;
class USoulStatsComponent;
class USoundBase;

/** BP_Enemy의 부모. BP_Enemy_Boss는 BP_Enemy를 상속하고 USoulBossComponent를 추가로 갖는다. */
UCLASS(Abstract)
class SOULLIKE_API ASoulEnemy : public ACharacter, public ISoulDamageInterface, public ISoulEnemyInterface
{
	GENERATED_BODY()

public:
	virtual void PostInitializeComponents() override;
	virtual float TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;

	USoulStatsComponent* GetStats() const { return Stats; }

	/** 이동을 멈췄다가 몽타주가 끝나면 원래 속도로 되돌린다. */
	void PlayRootedMontage(UAnimMontage* Montage);

	/** 보스는 검 컴포넌트 대신 여기서 지정한 위치로 판정한다. */
	void SetBossTracePositions(const FVector& Start, const FVector& End);

	//~ ISoulDamageInterface
	virtual void BeginSwordTrace_Implementation() override;
	virtual void EndSwordTrace_Implementation() override;
	virtual void PointDamageTrace_Implementation() override;
	virtual void Die_Implementation() override;

	//~ ISoulEnemyInterface
	virtual float SwordAttack_Implementation() override;
	virtual float BigAttack_Implementation() override;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Soul|Stats")
	double MaxHealth = 50.0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Soul|Stats")
	bool bIsBoss = false;

	UPROPERTY(EditAnywhere, Category = "Soul|Sword Attack")
	TObjectPtr<UAnimMontage> SwordAttackAnim;

	UPROPERTY(EditAnywhere, Category = "Soul|Sword Attack")
	float SwordDamage = 10.f;

	UPROPERTY(EditAnywhere, Category = "Soul|Sword Attack")
	float TraceRadius = 5.f;

	UPROPERTY(EditAnywhere, Category = "Soul|Big Attack")
	TObjectPtr<UAnimMontage> BigAttackAnim;

	UPROPERTY(EditAnywhere, Category = "Soul|Big Attack")
	float PointAttackDamage = 30.f;

	UPROPERTY(EditAnywhere, Category = "Soul|Big Attack")
	float PointAttackRadius = 200.f;

	UPROPERTY(EditDefaultsOnly, Category = "Soul|Big Attack")
	TObjectPtr<USoundBase> PointAttackSound;

	UPROPERTY(EditAnywhere, Category = "Soul|Damage")
	TObjectPtr<USoundBase> AttackVoice;

	UPROPERTY(EditAnywhere, Category = "Soul|Damage")
	TArray<TObjectPtr<UAnimMontage>> DamagedAnims;

	/** 지정만 되어 있고 재생하지 않는다 (사망은 래그돌로 처리). */
	UPROPERTY(EditAnywhere, Category = "Soul|Damage")
	TObjectPtr<UAnimMontage> DeathAnim;

	UPROPERTY(EditAnywhere, Category = "Soul|Debug")
	bool bDrawDebugTraces = true;

private:
	void SwordTrace();
	void HandleDeathDelayFinished();
	float PlayAttack(UAnimMontage* Montage);

	UFUNCTION()
	void RestoreWalkSpeed(FName NotifyName);

	UPROPERTY(Transient)
	TObjectPtr<USoulStatsComponent> Stats;

	UPROPERTY(Transient)
	TObjectPtr<USceneComponent> SwordTraceStart;

	UPROPERTY(Transient)
	TObjectPtr<USceneComponent> SwordTraceEnd;

	UPROPERTY(Transient)
	TObjectPtr<USceneComponent> PointTracePos;

	UPROPERTY(Transient)
	TObjectPtr<UPlayMontageCallbackProxy> MontageProxy;

	FVector BossStartTracePos = FVector::ZeroVector;
	FVector BossEndTracePos = FVector::ZeroVector;
	float BeginMaxWalkSpeed = 0.f;
	bool bIsDead = false;

	FTimerHandle SwordTraceTimer;
	/** 한 번 맞힌 뒤 다시 맞힐 수 있을 때까지의 대기 */
	FTimerHandle HitCooldownTimer;
	FTimerHandle DeathTimer;
};
