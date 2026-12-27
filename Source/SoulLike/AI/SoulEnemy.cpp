#include "AI/SoulEnemy.h"

#include "Animation/AnimMontage.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/SoulStatsComponent.h"
#include "Components/WidgetComponent.h"
#include "Core/SoulStatics.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "PlayMontageCallbackProxy.h"
#include "Sound/SoundBase.h"
#include "TimerManager.h"
#include "UI/SoulWidgets.h"

namespace
{
	constexpr float SwordTraceInterval = 0.01f;
	constexpr float HitCooldown = 0.3f;
	constexpr float DestroyDelay = 2.5f;
}

void ASoulEnemy::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	Stats = FindComponentByClass<USoulStatsComponent>();
	SwordTraceStart = SoulStatics::FindComponent<USceneComponent>(*this, TEXT("Start Sword Trace Pos"));
	SwordTraceEnd = SoulStatics::FindComponent<USceneComponent>(*this, TEXT("End Sword Trace Pos"));
	PointTracePos = SoulStatics::FindComponent<USceneComponent>(*this, TEXT("Point Trace Pos"));
}

void ASoulEnemy::BeginPlay()
{
	Super::BeginPlay();

	BeginMaxWalkSpeed = GetCharacterMovement()->MaxWalkSpeed;

	if (Stats)
	{
		const UWidgetComponent* WidgetComponent = SoulStatics::FindComponent<UWidgetComponent>(*this, TEXT("Widget"));
		if (const USoulHealthWidget* HealthWidget = WidgetComponent ? Cast<USoulHealthWidget>(WidgetComponent->GetWidget()) : nullptr)
		{
			Stats->SetHealthProgressBar(HealthWidget->HealthBar);
		}
		Stats->MaxHealth = MaxHealth;
		Stats->Health = MaxHealth;
	}

	// 겉모습 메시(Enemy)에 붙어 있는 기본 무기는 숨긴다.
	if (USkeletalMeshComponent* Body = SoulStatics::FindComponent<USkeletalMeshComponent>(*this, TEXT("Enemy")))
	{
		Body->HideBoneByName(TEXT("weapon_r"), PBO_None);
	}
}

// ---------------------------------------------------------------- 공격

float ASoulEnemy::PlayAttack(UAnimMontage* Montage)
{
	const float Duration = PlayAnimMontage(Montage);
	UGameplayStatics::PlaySoundAtLocation(this, AttackVoice, GetActorLocation());
	return Duration;
}

float ASoulEnemy::SwordAttack_Implementation()
{
	return PlayAttack(SwordAttackAnim);
}

float ASoulEnemy::BigAttack_Implementation()
{
	return PlayAttack(BigAttackAnim);
}

void ASoulEnemy::SetBossTracePositions(const FVector& Start, const FVector& End)
{
	BossStartTracePos = Start;
	BossEndTracePos = End;
}

void ASoulEnemy::BeginSwordTrace_Implementation()
{
	GetWorldTimerManager().SetTimer(SwordTraceTimer, this, &ThisClass::SwordTrace, SwordTraceInterval, true);
}

void ASoulEnemy::EndSwordTrace_Implementation()
{
	GetWorldTimerManager().ClearTimer(SwordTraceTimer);
}

void ASoulEnemy::SwordTrace()
{
	if (bIsDead || !SwordTraceStart || !SwordTraceEnd)
	{
		return;
	}

	const FVector Start = bIsBoss ? BossStartTracePos : SwordTraceStart->GetComponentLocation();
	const FVector End = bIsBoss ? BossEndTracePos : SwordTraceEnd->GetComponentLocation();

	FHitResult Hit;
	if (SoulStatics::TracePawn(this, Start, End, TraceRadius, bDrawDebugTraces, 1.f, Hit)
		&& !GetWorldTimerManager().IsTimerActive(HitCooldownTimer))
	{
		GetWorldTimerManager().SetTimer(HitCooldownTimer, HitCooldown, false);
		UGameplayStatics::ApplyDamage(Hit.GetActor(), SwordDamage, nullptr, nullptr, nullptr);
	}
}

void ASoulEnemy::PointDamageTrace_Implementation()
{
	if (bIsDead || !PointTracePos)
	{
		return;
	}

	const FVector Location = PointTracePos->GetComponentLocation();
	FHitResult Hit;
	SoulStatics::TracePawn(this, Location, Location, PointAttackRadius, bDrawDebugTraces, 0.f, Hit);

	// 원본과 같이 빗나가도 소리는 재생한다 (이때 Hit.Location은 원점이다).
	UGameplayStatics::ApplyDamage(Hit.GetActor(), PointAttackDamage, nullptr, nullptr, nullptr);
	UGameplayStatics::PlaySoundAtLocation(this, PointAttackSound, Hit.Location);
}

// ---------------------------------------------------------------- 피격 / 사망

float ASoulEnemy::TakeDamage(const float DamageAmount, const FDamageEvent& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	const float Damage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	if (Damage == 0.f)
	{
		return Damage;
	}

	if (Stats)
	{
		Stats->IncreaseValue(ESoulStat::Health, -Damage);
	}
	PlayRootedMontage(DamagedAnims.IsEmpty() ? nullptr : DamagedAnims[FMath::RandHelper(DamagedAnims.Num())].Get());
	return Damage;
}

void ASoulEnemy::PlayRootedMontage(UAnimMontage* Montage)
{
	MontageProxy = SoulStatics::PlayMontage(GetMesh(), Montage);
	MontageProxy->OnCompleted.AddDynamic(this, &ThisClass::RestoreWalkSpeed);
	MontageProxy->OnInterrupted.AddDynamic(this, &ThisClass::RestoreWalkSpeed);
	GetCharacterMovement()->MaxWalkSpeed = 0.f;
}

void ASoulEnemy::RestoreWalkSpeed(FName)
{
	GetCharacterMovement()->MaxWalkSpeed = BeginMaxWalkSpeed;
}

void ASoulEnemy::Die_Implementation()
{
	bIsDead = true;
	GetCharacterMovement()->DisableMovement();
	GetMesh()->SetSimulatePhysics(true);

	if (!GetWorldTimerManager().IsTimerActive(DeathTimer))
	{
		GetWorldTimerManager().SetTimer(DeathTimer, this, &ThisClass::HandleDeathDelayFinished, DestroyDelay, false);
	}
}

void ASoulEnemy::HandleDeathDelayFinished()
{
	Destroy();
}
