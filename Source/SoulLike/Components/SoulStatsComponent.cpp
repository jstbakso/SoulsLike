#include "Components/SoulStatsComponent.h"

#include "Components/ProgressBar.h"
#include "Engine/World.h"
#include "Interfaces/SoulDamageInterface.h"
#include "TimerManager.h"

namespace
{
	constexpr float RegainInterval = 0.01f;
	constexpr float RegainStartDelay = 0.5f;
	constexpr double RegainRate = 0.006;

	void UpdateBar(UProgressBar* Bar, const double Value, const double MaxValue)
	{
		if (Bar)
		{
			Bar->SetPercent(MaxValue > 0.0 ? static_cast<float>(Value / MaxValue) : 0.f);
		}
	}
}

void USoulStatsComponent::BeginPlay()
{
	Super::BeginPlay();

	GetWorld()->GetTimerManager().SetTimer(RegainTimer, this, &ThisClass::RegainStamina, RegainInterval, true, RegainInterval + RegainStartDelay);
}

void USoulStatsComponent::RegainStamina()
{
	if (bRegainStamina)
	{
		// 남은 양에 비례해 회복하고, 거의 바닥이면 1씩 회복한다.
		IncreaseValue(ESoulStat::Stamina, Stamina > 1.0 ? Stamina * RegainRate : 1.0);
	}
}

void USoulStatsComponent::IncreaseValue(const ESoulStat Stat, const double Amount)
{
	switch (Stat)
	{
	case ESoulStat::Health:
		Health = FMath::Clamp(Health + Amount, 0.0, MaxHealth);
		if (Health <= 0.0 && GetOwner() && GetOwner()->Implements<USoulDamageInterface>())
		{
			ISoulDamageInterface::Execute_Die(GetOwner());
		}
		UpdateBar(HealthProgressBar, Health, MaxHealth);
		break;

	case ESoulStat::Stamina:
		Stamina = FMath::Clamp(Stamina + Amount, 0.0, MaxStamina);
		UpdateBar(StaminaProgressBar, Stamina, MaxStamina);
		break;
	}
}
