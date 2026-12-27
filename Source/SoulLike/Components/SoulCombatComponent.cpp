#include "Components/SoulCombatComponent.h"

#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "Camera/CameraShakeBase.h"
#include "Camera/PlayerCameraManager.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/SoulStatsComponent.h"
#include "Core/SoulStatics.h"
#include "Engine/World.h"
#include "EnhancedInputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "InputAction.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "NiagaraSystem.h"
#include "PlayMontageCallbackProxy.h"
#include "Player/SoulPlayerCharacter.h"
#include "TimerManager.h"

namespace
{
	constexpr float DamageTraceInterval = 0.01f;
	constexpr float HitCooldown = 0.3f;
	constexpr float DodgePlayRate = 0.8f;
	constexpr float ComboEndBlendOut = 0.2f;
	constexpr double LockPitchOffset = -20.0;
}

USoulCombatComponent::USoulCombatComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void USoulCombatComponent::BeginPlay()
{
	Super::BeginPlay();
	Player = Cast<ASoulPlayerCharacter>(GetOwner());
}

void USoulCombatComponent::SetupInput(UEnhancedInputComponent& Input)
{
	Input.BindAction(LockAction, ETriggerEvent::Started, this, &ThisClass::HandleLockInput);
	Input.BindAction(AttackAction, ETriggerEvent::Started, this, &ThisClass::HandleAttackInput);
	Input.BindAction(DodgeAction, ETriggerEvent::Started, this, &ThisClass::HandleDodgeInput);
}

void USoulCombatComponent::TickComponent(const float DeltaTime, const ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!IsValid(TargetLockActor))
	{
		DestroyMarker();
		return;
	}

	if (AController* Controller = Player ? Player->GetController() : nullptr)
	{
		FRotator Rotation = UKismetMathLibrary::FindLookAtRotation(Player->GetActorLocation(), TargetLockActor->GetActorLocation());
		Rotation.Pitch += LockPitchOffset;
		Controller->SetControlRotation(Rotation);
	}
}

// ---------------------------------------------------------------- 타겟 락

void USoulCombatComponent::HandleLockInput()
{
	if (IsValid(TargetLockActor))
	{
		UnlockTarget();
		return;
	}

	const APlayerCameraManager* Camera = UGameplayStatics::GetPlayerCameraManager(this, 0);
	if (!Camera || !Player)
	{
		return;
	}

	const FTransform CameraTransform = Camera->GetActorTransform();
	const FVector Start = CameraTransform.GetLocation() + FVector(0.0, 0.0, 20.0);
	const FVector End = Start + CameraTransform.Rotator().Vector() * TargetLockDistance;

	FHitResult Hit;
	if (SoulStatics::TracePawn(this, Start, End, TargetLockRadius, bDrawDebugTraces, 1.f, Hit) && Hit.GetActor())
	{
		LockTarget(Hit.GetActor());
	}
}

void USoulCombatComponent::LockTarget(AActor* Target)
{
	TargetLockActor = Target;
	SetStrafing(true);

	if (!TargetLockMarkerClass)
	{
		return;
	}

	const FTransform MarkerTransform(Target->GetActorRotation(), Target->GetActorLocation() + FVector(0.0, 0.0, 40.0), FVector(0.5));
	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	TargetLockMarker = GetWorld()->SpawnActor<AActor>(TargetLockMarkerClass, MarkerTransform, Params);
	if (TargetLockMarker)
	{
		TargetLockMarker->AttachToActor(Target, FAttachmentTransformRules(EAttachmentRule::SnapToTarget, true));
	}
}

void USoulCombatComponent::UnlockTarget()
{
	TargetLockActor = nullptr;
	SetStrafing(false);
	DestroyMarker();
}

void USoulCombatComponent::DestroyMarker()
{
	if (IsValid(TargetLockMarker))
	{
		TargetLockMarker->Destroy();
	}
	TargetLockMarker = nullptr;
}

void USoulCombatComponent::SetStrafing(const bool bStrafing) const
{
	if (UCharacterMovementComponent* Movement = Player ? Player->GetCharacterMovement() : nullptr)
	{
		Movement->bOrientRotationToMovement = !bStrafing;
		Movement->bUseControllerDesiredRotation = bStrafing;
	}
}

// ---------------------------------------------------------------- 공격

void USoulCombatComponent::HandleAttackInput()
{
	USoulStatsComponent* Stats = Player ? Player->GetStats() : nullptr;
	if (!Stats)
	{
		return;
	}

	if (bIsAttacking || Stats->Stamina < AttackStaminaCost || !Player->IsWeaponEquipped())
	{
		// 공격 중에 다시 누르면 다음 콤보를 예약한다.
		bComboQueued = true;
		return;
	}

	bIsAttacking = true;
	AttackProxy = SoulStatics::PlayMontage(Player->GetMesh(), AttackMontage);
	AttackProxy->OnNotifyBegin.AddDynamic(this, &ThisClass::HandleAttackNotify);
	AttackProxy->OnCompleted.AddDynamic(this, &ThisClass::HandleAttackFinished);
	AttackProxy->OnInterrupted.AddDynamic(this, &ThisClass::HandleAttackFinished);

	Stats->bRegainStamina = false;
	ConsumeAttackStamina();
}

void USoulCombatComponent::HandleAttackNotify(FName)
{
	if (bIsAttacking && bComboQueued)
	{
		bComboQueued = false;
		ConsumeAttackStamina();
	}
	else if (UAnimInstance* AnimInstance = Player->GetMesh()->GetAnimInstance())
	{
		AnimInstance->Montage_Stop(ComboEndBlendOut, AttackMontage);
	}
}

void USoulCombatComponent::HandleAttackFinished(FName)
{
	bIsAttacking = false;
	bComboQueued = false;
	Player->GetStats()->bRegainStamina = true;
}

void USoulCombatComponent::ConsumeAttackStamina() const
{
	Player->GetStats()->IncreaseValue(ESoulStat::Stamina, -AttackStaminaCost);
}

void USoulCombatComponent::BeginDamageTrace()
{
	GetWorld()->GetTimerManager().SetTimer(DamageTraceTimer, this, &ThisClass::DamageTrace, DamageTraceInterval, true);
}

void USoulCombatComponent::EndDamageTrace()
{
	GetWorld()->GetTimerManager().ClearTimer(DamageTraceTimer);
}

void USoulCombatComponent::DamageTrace()
{
	FTimerManager& Timers = GetWorld()->GetTimerManager();
	FHitResult Hit;
	if (!Player
		|| !SoulStatics::TracePawn(this, Player->GetSwordTraceStart(), Player->GetSwordTraceEnd(), AttackRadius, bDrawDebugTraces, 5.f, Hit)
		|| Timers.IsTimerActive(HitCooldownTimer))
	{
		return;
	}

	Timers.SetTimer(HitCooldownTimer, HitCooldown, false);

	UGameplayStatics::ApplyDamage(Hit.GetActor(), SwordDamage, nullptr, nullptr, nullptr);
	UGameplayStatics::PlaySoundAtLocation(this, HitSound, Hit.Location);
	SoulStatics::SpawnRandomEffect(this, DamageEffects, Hit.Location);

	const APlayerController* PlayerController = Player->GetController<APlayerController>();
	if (PlayerController && PlayerController->PlayerCameraManager && AttackSuccessShake)
	{
		PlayerController->PlayerCameraManager->StartCameraShake(AttackSuccessShake);
	}
}

// ---------------------------------------------------------------- 구르기

void USoulCombatComponent::HandleDodgeInput()
{
	USoulStatsComponent* Stats = Player ? Player->GetStats() : nullptr;
	if (!Stats || bIsDodging || Stats->Stamina < DodgeMinStamina)
	{
		return;
	}

	bIsDodging = true;
	UpdateMovementDirection();

	DodgeProxy = SoulStatics::PlayMontage(Player->GetMesh(), GetDodgeMontage(), DodgePlayRate);
	DodgeProxy->OnCompleted.AddDynamic(this, &ThisClass::HandleDodgeFinished);
	DodgeProxy->OnInterrupted.AddDynamic(this, &ThisClass::HandleDodgeFinished);

	Stats->bRegainStamina = false;
	Stats->IncreaseValue(ESoulStat::Stamina, -DodgeStaminaCost);
}

void USoulCombatComponent::HandleDodgeFinished(FName)
{
	bIsDodging = false;
	Player->GetStats()->bRegainStamina = true;
}

void USoulCombatComponent::UpdateMovementDirection()
{
	// 락온하지 않았으면 캐릭터가 이동 방향을 보고 있으므로 항상 앞으로 구른다.
	if (!Player->GetCharacterMovement()->bUseControllerDesiredRotation)
	{
		MovementDirection = ESoulMovementDirection::Forward;
		return;
	}

	const FKey Key = Player->GetDirectionKey();
	if (Key == EKeys::W) { MovementDirection = ESoulMovementDirection::Forward; }
	else if (Key == EKeys::A) { MovementDirection = ESoulMovementDirection::Left; }
	else if (Key == EKeys::S) { MovementDirection = ESoulMovementDirection::Back; }
	else if (Key == EKeys::D) { MovementDirection = ESoulMovementDirection::Right; }
}

UAnimMontage* USoulCombatComponent::GetDodgeMontage() const
{
	switch (MovementDirection)
	{
	case ESoulMovementDirection::Left: return DodgeLeftMontage;
	case ESoulMovementDirection::Back: return DodgeBackMontage;
	case ESoulMovementDirection::Right: return DodgeRightMontage;
	default: return DodgeForwardMontage;
	}
}
