#include "Player/SoulPlayerCharacter.h"

#include "Components/SkeletalMeshComponent.h"
#include "Components/SoulCombatComponent.h"
#include "Components/SoulStatsComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Core/SoulStatics.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "InputAction.h"
#include "Items/SoulWeaponData.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraSystem.h"
#include "Particles/ParticleSystem.h"
#include "PlayMontageCallbackProxy.h"
#include "UI/SoulWidgets.h"

namespace
{
	constexpr int32 WeaponSlotNumber = 2;
}

void ASoulPlayerCharacter::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	Stats = FindComponentByClass<USoulStatsComponent>();
	Combat = FindComponentByClass<USoulCombatComponent>();
	SwordTraceStart = SoulStatics::FindComponent<USceneComponent>(*this, TEXT("Start Sword Trace Pos"));
	SwordTraceEnd = SoulStatics::FindComponent<USceneComponent>(*this, TEXT("End Sword Trace Pos"));
}

void ASoulPlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	BeginMaxWalkSpeed = GetCharacterMovement()->MaxWalkSpeed;

	if (HUDWidgetClass)
	{
		HUDWidget = CreateWidget<USoulHUDWidget>(GetWorld(), HUDWidgetClass);
		HUDWidget->AddToViewport();
		if (Stats)
		{
			Stats->SetHealthProgressBar(HUDWidget->WBP_MainStats->HealthBar);
			Stats->SetStaminaProgressBar(HUDWidget->WBP_MainStats->StaminaBar);
		}
	}

	// 겉모습 메시(Kwang)에 붙어 있는 기본 무기는 숨긴다.
	if (USkeletalMeshComponent* Body = SoulStatics::FindComponent<USkeletalMeshComponent>(*this, TEXT("Kwang")))
	{
		Body->HideBoneByName(TEXT("weapon_r"), PBO_None);
	}
}

FVector ASoulPlayerCharacter::GetSwordTraceStart() const
{
	return SwordTraceStart ? SwordTraceStart->GetComponentLocation() : GetActorLocation();
}

FVector ASoulPlayerCharacter::GetSwordTraceEnd() const
{
	return SwordTraceEnd ? SwordTraceEnd->GetComponentLocation() : GetActorLocation();
}

// ---------------------------------------------------------------- 입력

void ASoulPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* Input = CastChecked<UEnhancedInputComponent>(PlayerInputComponent);
	Input->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ThisClass::HandleMove);
	Input->BindAction(LookAction, ETriggerEvent::Triggered, this, &ThisClass::HandleLook);
	Input->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &ThisClass::HandleLook);
	Input->BindAction(HealAction, ETriggerEvent::Started, this, &ThisClass::HandleHeal);

	if (Combat)
	{
		Combat->SetupInput(*Input);
	}

#if !UE_BUILD_SHIPPING
	Input->BindDebugKey(EKeys::One, IE_Pressed, this, &ThisClass::DebugDamage);
	Input->BindDebugKey(EKeys::Two, IE_Pressed, this, &ThisClass::DebugRefill);
	Input->BindDebugKey(EKeys::Three, IE_Pressed, this, &ThisClass::DebugMaxDamage);
#endif
}

void ASoulPlayerCharacter::HandleMove(const FInputActionInstance& Instance)
{
	UpdateDirectionKey(Instance.GetSourceAction());

	const FVector2D Axis = Instance.GetValue().Get<FVector2D>();
	const FRotator Yaw(0.0, GetControlRotation().Yaw, 0.0);
	// 롤까지 포함해 오른쪽 벡터를 구한다 (원본 Move 함수와 동일).
	const FRotator YawRoll(0.0, GetControlRotation().Yaw, GetControlRotation().Roll);
	AddMovementInput(FRotationMatrix(YawRoll).GetScaledAxis(EAxis::Y), Axis.X);
	AddMovementInput(Yaw.Vector(), Axis.Y);
}

void ASoulPlayerCharacter::HandleLook(const FInputActionValue& Value)
{
	const FVector2D Axis = Value.Get<FVector2D>();
	AddControllerYawInput(Axis.X);
	AddControllerPitchInput(Axis.Y);
}

void ASoulPlayerCharacter::UpdateDirectionKey(const UInputAction* Action)
{
	const APlayerController* PlayerController = GetController<APlayerController>();
	const UEnhancedInputLocalPlayerSubsystem* Subsystem = PlayerController
		? ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer())
		: nullptr;
	if (!Subsystem)
	{
		return;
	}

	DirectionKey = FKey();
	for (const FKey& Key : Subsystem->QueryKeysMappedToAction(Action))
	{
		if (PlayerController->IsInputKeyDown(Key))
		{
			DirectionKey = Key;
			return;
		}
	}
}

// ---------------------------------------------------------------- 피격 / 사망

float ASoulPlayerCharacter::TakeDamage(const float DamageAmount, const FDamageEvent& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	const float Damage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	if (Damage == 0.f || (Combat && Combat->IsDodging()))
	{
		return Damage;
	}

	if (Stats)
	{
		Stats->IncreaseValue(ESoulStat::Health, -Damage);
	}

	HitReactProxy = PlayRootedMontage(HitReactMontage);
	UGameplayStatics::PlaySoundAtLocation(this, DamageSound, GetActorLocation());
	SoulStatics::SpawnRandomEffect(this, DamageEffects, GetActorLocation());
	return Damage;
}

void ASoulPlayerCharacter::Die_Implementation()
{
	if (bIsDead)
	{
		return;
	}

	bIsDead = true;
	GetCharacterMovement()->DisableMovement();
	GetMesh()->SetSimulatePhysics(true);
}

UPlayMontageCallbackProxy* ASoulPlayerCharacter::PlayRootedMontage(UAnimMontage* Montage)
{
	UPlayMontageCallbackProxy* Proxy = SoulStatics::PlayMontage(GetMesh(), Montage);
	Proxy->OnCompleted.AddDynamic(this, &ThisClass::RestoreWalkSpeed);
	Proxy->OnInterrupted.AddDynamic(this, &ThisClass::RestoreWalkSpeed);
	GetCharacterMovement()->MaxWalkSpeed = 0.f;
	return Proxy;
}

void ASoulPlayerCharacter::RestoreWalkSpeed(FName)
{
	GetCharacterMovement()->MaxWalkSpeed = BeginMaxWalkSpeed;
}

// ---------------------------------------------------------------- 회복

void ASoulPlayerCharacter::HandleHeal()
{
	HealProxy = PlayRootedMontage(HealMontage);
	HealProxy->OnNotifyBegin.AddDynamic(this, &ThisClass::HandleHealNotify);
}

void ASoulPlayerCharacter::HandleHealNotify(FName)
{
	if (Stats)
	{
		Stats->IncreaseValue(ESoulStat::Health, HealAmount);
	}
	if (HealEffect)
	{
		UGameplayStatics::SpawnEmitterAtLocation(GetWorld(), HealEffect, GetActorLocation(), FRotator::ZeroRotator, FVector::OneVector, true, EPSCPoolMethod::AutoRelease);
	}
}

// ---------------------------------------------------------------- 인터페이스

void ASoulPlayerCharacter::BeginSwordTrace_Implementation()
{
	if (Combat)
	{
		Combat->BeginDamageTrace();
	}
}

void ASoulPlayerCharacter::EndSwordTrace_Implementation()
{
	if (Combat)
	{
		Combat->EndDamageTrace();
	}
}

void ASoulPlayerCharacter::PickUpWeapon_Implementation(USoulWeaponData* WeaponData)
{
	bWeaponEquipped = true;
	if (!WeaponData)
	{
		return;
	}

	if (UStaticMeshComponent* Sword = SoulStatics::FindComponent<UStaticMeshComponent>(*this, TEXT("Sword")))
	{
		Sword->SetStaticMesh(WeaponData->StaticMesh);
		Sword->AttachToComponent(GetMesh(), FAttachmentTransformRules(EAttachmentRule::SnapToTarget, true), FName(*WeaponData->Socket));
	}
	if (HUDWidget)
	{
		HUDWidget->WBP_InventorySlots->SetSlotIcon(WeaponSlotNumber, WeaponData->Icon);
	}
}

// ---------------------------------------------------------------- 디버그 키 (1, 2, 3)

void ASoulPlayerCharacter::DebugDamage(FKey, FInputActionValue)
{
	UGameplayStatics::ApplyDamage(this, 10.f, nullptr, nullptr, nullptr);
}

void ASoulPlayerCharacter::DebugRefill(FKey, FInputActionValue)
{
	if (Stats)
	{
		Stats->Health = 100.0;
		Stats->Stamina = 100.0;
	}
}

void ASoulPlayerCharacter::DebugMaxDamage(FKey, FInputActionValue)
{
	if (Combat)
	{
		Combat->SwordDamage = 100.f;
	}
}
