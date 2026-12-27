#pragma once

#include "GameFramework/Character.h"
#include "InputCoreTypes.h"
#include "Interfaces/SoulDamageInterface.h"
#include "Interfaces/SoulInteractInterface.h"
#include "SoulPlayerCharacter.generated.h"

class UInputAction;
class UNiagaraSystem;
class UParticleSystem;
class UPlayMontageCallbackProxy;
class USceneComponent;
class USoulCombatComponent;
class USoulHUDWidget;
class USoulStatsComponent;
class USoundBase;
struct FInputActionInstance;
struct FInputActionValue;

/**
 * BP_ThirdPersonCharacter의 부모.
 * 컴포넌트 배치(카메라, 검, BPC_Stats, BPC_Combat)와 에셋 지정은 블루프린트가 맡는다.
 */
UCLASS(Abstract)
class SOULLIKE_API ASoulPlayerCharacter : public ACharacter, public ISoulDamageInterface, public ISoulInteractInterface
{
	GENERATED_BODY()

public:
	virtual void PostInitializeComponents() override;
	virtual float TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;

	USoulStatsComponent* GetStats() const { return Stats; }
	USoulCombatComponent* GetCombat() const { return Combat; }
	bool IsWeaponEquipped() const { return bWeaponEquipped; }
	FKey GetDirectionKey() const { return DirectionKey; }
	FVector GetSwordTraceStart() const;
	FVector GetSwordTraceEnd() const;

	//~ ISoulDamageInterface
	virtual void BeginSwordTrace_Implementation() override;
	virtual void EndSwordTrace_Implementation() override;
	virtual void PointDamageTrace_Implementation() override {}
	virtual void Die_Implementation() override;

	//~ ISoulInteractInterface
	virtual void PickUpWeapon_Implementation(USoulWeaponData* WeaponData) override;

protected:
	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	UPROPERTY(EditDefaultsOnly, Category = "Soul|Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, Category = "Soul|Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditDefaultsOnly, Category = "Soul|Input")
	TObjectPtr<UInputAction> MouseLookAction;

	UPROPERTY(EditDefaultsOnly, Category = "Soul|Input")
	TObjectPtr<UInputAction> HealAction;

	UPROPERTY(EditDefaultsOnly, Category = "Soul|UI")
	TSubclassOf<USoulHUDWidget> HUDWidgetClass;

	UPROPERTY(EditDefaultsOnly, Category = "Soul|Damage")
	TObjectPtr<UAnimMontage> HitReactMontage;

	UPROPERTY(EditDefaultsOnly, Category = "Soul|Damage")
	TObjectPtr<USoundBase> DamageSound;

	UPROPERTY(EditDefaultsOnly, Category = "Soul|Damage")
	TArray<TObjectPtr<UNiagaraSystem>> DamageEffects;

	UPROPERTY(EditDefaultsOnly, Category = "Soul|Heal")
	TObjectPtr<UAnimMontage> HealMontage;

	UPROPERTY(EditDefaultsOnly, Category = "Soul|Heal")
	TObjectPtr<UParticleSystem> HealEffect;

	UPROPERTY(EditDefaultsOnly, Category = "Soul|Heal")
	double HealAmount = 30.0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Soul|Weapon")
	bool bWeaponEquipped = false;

private:
	void HandleMove(const FInputActionInstance& Instance);
	void HandleLook(const FInputActionValue& Value);
	void HandleHeal();
	void UpdateDirectionKey(const UInputAction* Action);

	/** 이동을 멈췄다가 몽타주가 끝나면 RestoreWalkSpeed로 되돌린다. */
	UPlayMontageCallbackProxy* PlayRootedMontage(UAnimMontage* Montage);

	UFUNCTION()
	void RestoreWalkSpeed(FName NotifyName);

	UFUNCTION()
	void HandleHealNotify(FName NotifyName);

	void DebugDamage(FKey Key, FInputActionValue Value);
	void DebugRefill(FKey Key, FInputActionValue Value);
	void DebugMaxDamage(FKey Key, FInputActionValue Value);

	UPROPERTY(Transient)
	TObjectPtr<USoulStatsComponent> Stats;

	UPROPERTY(Transient)
	TObjectPtr<USoulCombatComponent> Combat;

	UPROPERTY(Transient)
	TObjectPtr<USceneComponent> SwordTraceStart;

	UPROPERTY(Transient)
	TObjectPtr<USceneComponent> SwordTraceEnd;

	UPROPERTY(Transient)
	TObjectPtr<USoulHUDWidget> HUDWidget;

	UPROPERTY(Transient)
	TObjectPtr<UPlayMontageCallbackProxy> HitReactProxy;

	UPROPERTY(Transient)
	TObjectPtr<UPlayMontageCallbackProxy> HealProxy;

	FKey DirectionKey;
	float BeginMaxWalkSpeed = 0.f;
	bool bIsDead = false;
};
