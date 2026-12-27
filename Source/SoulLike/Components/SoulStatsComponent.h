#pragma once

#include "Components/ActorComponent.h"
#include "Core/SoulTypes.h"
#include "SoulStatsComponent.generated.h"

class UProgressBar;

/** BPC_Stats의 부모. 체력/스태미나와 연결된 게이지를 관리한다. */
UCLASS(Blueprintable, ClassGroup = (Soul), meta = (BlueprintSpawnableComponent))
class SOULLIKE_API USoulStatsComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	/** 스탯에 Amount를 더한다 (음수면 감소). 체력이 0이 되면 소유자의 Die를 호출한다. */
	UFUNCTION(BlueprintCallable, Category = "Soul|Stats")
	void IncreaseValue(ESoulStat Stat, double Amount);

	void SetHealthProgressBar(UProgressBar* InProgressBar) { HealthProgressBar = InProgressBar; }
	void SetStaminaProgressBar(UProgressBar* InProgressBar) { StaminaProgressBar = InProgressBar; }

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Soul|Stats")
	double Health = 100.0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Soul|Stats")
	double MaxHealth = 100.0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Soul|Stats")
	double Stamina = 100.0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Soul|Stats")
	double MaxStamina = 100.0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Soul|Stats")
	bool bRegainStamina = true;

protected:
	virtual void BeginPlay() override;

private:
	void RegainStamina();

	UPROPERTY(Transient)
	TObjectPtr<UProgressBar> HealthProgressBar;

	UPROPERTY(Transient)
	TObjectPtr<UProgressBar> StaminaProgressBar;

	FTimerHandle RegainTimer;
};
