#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "AI/SoulAIController.h"
#include "AI/SoulBossComponent.h"
#include "AI/SoulEnemy.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Components/ProgressBar.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/SoulCombatComponent.h"
#include "Components/SoulStatsComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Engine.h"
#include "Engine/LocalPlayer.h"
#include "EngineUtils.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "InputAction.h"
#include "Items/SoulWeaponPickup.h"
#include "Kismet/GameplayStatics.h"
#include "Player/SoulPlayerCharacter.h"
#include "Tests/AutomationCommon.h"
#include "UI/SoulWidgets.h"
#include "UObject/UObjectIterator.h"

/**
 * 실제 레벨(Lvl_ThirdPerson)에서 전투 흐름을 확인한다.
 * 실행: UnrealEditor-Cmd SoulLike.uproject -game -nullrhi -ExecCmds="Automation RunTests SoulLike; Quit"
 */
namespace SoulTest
{
	constexpr EAutomationTestFlags Flags = EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter;

	UWorld* GetWorld()
	{
		for (const FWorldContext& Context : GEngine->GetWorldContexts())
		{
			if (Context.World() && Context.World()->IsGameWorld())
			{
				return Context.World();
			}
		}
		return nullptr;
	}

	ASoulPlayerCharacter* GetPlayer()
	{
		return Cast<ASoulPlayerCharacter>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));
	}

	ASoulEnemy* FindEnemy(const bool bBoss)
	{
		for (ASoulEnemy* Enemy : TActorRange<ASoulEnemy>(GetWorld()))
		{
			if ((Enemy->FindComponentByClass<USoulBossComponent>() != nullptr) == bBoss)
			{
				return Enemy;
			}
		}
		return nullptr;
	}

	void DestroyEnemies()
	{
		for (ASoulEnemy* Enemy : TActorRange<ASoulEnemy>(GetWorld()))
		{
			Enemy->Destroy();
		}
	}

	void Press(const TCHAR* ActionName, const FInputActionValue& Value = FInputActionValue(true))
	{
		const FString Path = FString::Printf(TEXT("/Game/Input/Actions/%s.%s"), ActionName, ActionName);
		const APlayerController* Controller = UGameplayStatics::GetPlayerController(GetWorld(), 0);
		ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(Controller->GetLocalPlayer())
			->InjectInputForAction(LoadObject<UInputAction>(nullptr, *Path), Value, {}, {});
	}

	void EquipWeapon()
	{
		for (ASoulWeaponPickup* Pickup : TActorRange<ASoulWeaponPickup>(GetWorld()))
		{
			GetPlayer()->TeleportTo(Pickup->GetActorLocation(), FRotator::ZeroRotator, false, true);
			return;
		}
	}

	float GetSpeedLimit(const ACharacter* Character) { return Character->GetCharacterMovement()->MaxWalkSpeed; }
}

/** 단계를 순서대로 실행하고, 조건이 제한 시간 안에 만족되는지 검사하는 테스트 */
class FSoulScenario : public FAutomationTestBase
{
public:
	using FAutomationTestBase::FAutomationTestBase;

protected:
	void OpenLevel()
	{
		AutomationOpenMap(TEXT("/Game/ThirdPerson/Lvl_ThirdPerson"), true);
		WaitFor(TEXT("플레이어 스폰"), [] { return SoulTest::GetWorld() && SoulTest::GetPlayer() && SoulTest::GetPlayer()->HasActorBegunPlay(); });
	}

	void Do(TFunction<void()> Action)
	{
		ADD_LATENT_AUTOMATION_COMMAND(FFunctionLatentCommand([this, Action]
		{
			if (!HasAnyErrors()) { Action(); }
			return true;
		}));
	}

	void WaitFor(const FString& What, TFunction<bool()> Condition, const double Timeout = 10.0)
	{
		TSharedRef<double> Deadline = MakeShared<double>(-1.0);
		ADD_LATENT_AUTOMATION_COMMAND(FFunctionLatentCommand([this, What, Condition, Timeout, Deadline]
		{
			if (HasAnyErrors()) { return true; }
			const double Now = FApp::GetCurrentTime();
			if (*Deadline < 0.0) { *Deadline = Now + Timeout; }
			if (Condition())
			{
				AddInfo(FString::Printf(TEXT("OK: %s"), *What));
				return true;
			}
			if (Now > *Deadline)
			{
				AddError(FString::Printf(TEXT("시간 초과: %s"), *What));
				return true;
			}
			return false;
		}));
	}
};

IMPLEMENT_CUSTOM_SIMPLE_AUTOMATION_TEST(FSoulPlayerCombatTest, FSoulScenario, "SoulLike.PlayerCombat", SoulTest::Flags)
bool FSoulPlayerCombatTest::RunTest(const FString&)
{
	using namespace SoulTest;
	OpenLevel();
	Do([this]
	{
		DestroyEnemies();
		TestFalse(TEXT("처음에는 무기가 없다"), GetPlayer()->IsWeaponEquipped());
		TestEqual(TEXT("BP_ThirdPersonCharacter의 검 대미지"), GetPlayer()->GetCombat()->SwordDamage, 20.f);
		Press(TEXT("IA_Attack"));
	});
	WaitFor(TEXT("입력 처리"), [] { static int32 Frames = 0; return ++Frames % 10 == 0; });
	Do([this]
	{
		TestFalse(TEXT("무기 없이는 공격하지 않는다"), GetPlayer()->GetCombat()->IsAttacking());
		EquipWeapon();
	});
	WaitFor(TEXT("무기 획득"), [] { return GetPlayer()->IsWeaponEquipped() && !TActorIterator<ASoulWeaponPickup>(GetWorld()); });
	Do([] { Press(TEXT("IA_Attack")); });
	WaitFor(TEXT("공격 시작, 스태미나 소모와 회복 정지"), []
	{
		const USoulStatsComponent* Stats = GetPlayer()->GetStats();
		return GetPlayer()->GetCombat()->IsAttacking() && Stats->Stamina <= 90.0 && !Stats->bRegainStamina;
	});
	Do([] { Press(TEXT("IA_Attack")); });
	WaitFor(TEXT("콤보 두 번째 타격의 스태미나 소모"), [] { return GetPlayer()->GetStats()->Stamina <= 80.0; });
	WaitFor(TEXT("공격 종료"), [] { return !GetPlayer()->GetCombat()->IsAttacking() && GetPlayer()->GetStats()->bRegainStamina; });
	WaitFor(TEXT("스태미나 회복"), [] { return GetPlayer()->GetStats()->Stamina >= 100.0; });

	Do([] { Press(TEXT("IA_Dodge")); });
	WaitFor(TEXT("구르기 시작"), [] { return GetPlayer()->GetCombat()->IsDodging(); });
	Do([this]
	{
		UGameplayStatics::ApplyDamage(GetPlayer(), 10.f, nullptr, nullptr, nullptr);
		TestEqual(TEXT("구르는 동안 무적"), GetPlayer()->GetStats()->Health, 100.0);
		TestEqual(TEXT("구르기 스태미나"), GetPlayer()->GetStats()->Stamina, 75.0);
	});
	WaitFor(TEXT("구르기 종료"), [] { return !GetPlayer()->GetCombat()->IsDodging(); });

	Do([this]
	{
		UGameplayStatics::ApplyDamage(GetPlayer(), 40.f, nullptr, nullptr, nullptr);
		TestEqual(TEXT("피격 후 체력"), GetPlayer()->GetStats()->Health, 60.0);
		TestEqual(TEXT("경직 중 이동 속도"), GetSpeedLimit(GetPlayer()), 0.f);
		bool bFoundBar = false;
		for (const USoulMainStatsWidget* Widget : TObjectRange<USoulMainStatsWidget>())
		{
			bFoundBar |= Widget->HealthBar && FMath::IsNearlyEqual(Widget->HealthBar->GetPercent(), 0.6f, 0.001f);
		}
		TestTrue(TEXT("HUD 체력바 60%"), bFoundBar);
	});
	WaitFor(TEXT("이동 속도 복구"), [] { return GetSpeedLimit(GetPlayer()) == 450.f; });
	Do([] { Press(TEXT("IA_Heal")); });
	WaitFor(TEXT("체력 30 회복"), [] { return GetPlayer()->GetStats()->Health == 90.0; });
	WaitFor(TEXT("회복 동작 종료"), [] { return GetSpeedLimit(GetPlayer()) == 450.f; });
	Do([this]
	{
		UGameplayStatics::ApplyDamage(GetPlayer(), 500.f, nullptr, nullptr, nullptr);
		TestEqual(TEXT("사망 시 이동 불가"), GetPlayer()->GetCharacterMovement()->MovementMode.GetValue(), MOVE_None);
		TestTrue(TEXT("사망 시 래그돌"), GetPlayer()->GetMesh()->IsSimulatingPhysics());
	});
	return true;
}

IMPLEMENT_CUSTOM_SIMPLE_AUTOMATION_TEST(FSoulEnemyTest, FSoulScenario, "SoulLike.Enemy", SoulTest::Flags)
bool FSoulEnemyTest::RunTest(const FString&)
{
	using namespace SoulTest;
	OpenLevel();
	WaitFor(TEXT("일반 적 로드"), [] { return FindEnemy(false) && FindEnemy(false)->GetController(); });
	Do([this]
	{
		if (ASoulEnemy* Boss = FindEnemy(true)) { Boss->Destroy(); }
		ASoulEnemy* Enemy = FindEnemy(false);
		TestEqual(TEXT("일반 적 체력"), Enemy->GetStats()->Health, 50.0);
		Enemy->GetMesh()->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;
		GetPlayer()->GetMesh()->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;
		GetPlayer()->TeleportTo(Enemy->GetActorLocation() + Enemy->GetActorForwardVector() * 500.0, FRotator::ZeroRotator, false, true);
	});
	WaitFor(TEXT("적이 플레이어를 발견"), []
	{
		const UBlackboardComponent* Blackboard = FindEnemy(false)->GetController<AAIController>()->GetBlackboardComponent();
		return Blackboard && Blackboard->GetValueAsBool(TEXT("SeeingTarget?")) && Blackboard->GetValueAsObject(TEXT("TargetActor")) == GetPlayer();
	});
	WaitFor(TEXT("적이 추격"), [] { return FindEnemy(false)->GetDistanceTo(GetPlayer()) < 250.f; }, 15.0);
	WaitFor(TEXT("적의 검에 맞아 체력 감소"), [] { return GetPlayer()->GetStats()->Health < 100.0; }, 20.0);

	Do([]
	{
		ASoulEnemy* Enemy = FindEnemy(false);
		Enemy->GetController()->Destroy();
		ISoulInteractInterface::Execute_PickUpWeapon(GetPlayer(), nullptr);
		const FVector Forward = Enemy->GetActorForwardVector();
		GetPlayer()->GetStats()->MaxHealth = 10000.0;
		GetPlayer()->GetStats()->Health = 10000.0;
		GetPlayer()->TeleportTo(Enemy->GetActorLocation() + Forward * 90.0, (-Forward).Rotation(), false, true);
	});
	WaitFor(TEXT("경직 해제"), [] { return GetSpeedLimit(GetPlayer()) > 0.f; });
	Do([] { Press(TEXT("IA_Attack")); });
	WaitFor(TEXT("플레이어의 검에 맞아 적 체력 20 감소"), [] { return FindEnemy(false)->GetStats()->Health == 30.0; });
	Do([] { UGameplayStatics::ApplyDamage(FindEnemy(false), 100.f, nullptr, nullptr, nullptr); });
	WaitFor(TEXT("죽은 적이 2.5초 뒤 사라짐"), [] { return FindEnemy(false) == nullptr; }, 4.0);
	return true;
}

IMPLEMENT_CUSTOM_SIMPLE_AUTOMATION_TEST(FSoulBossTest, FSoulScenario, "SoulLike.Boss", SoulTest::Flags)
bool FSoulBossTest::RunTest(const FString&)
{
	using namespace SoulTest;
	OpenLevel();
	WaitFor(TEXT("보스 로드"), [] { return FindEnemy(true) && FindEnemy(true)->GetController(); });
	Do([this]
	{
		if (ASoulEnemy* Enemy = FindEnemy(false)) { Enemy->Destroy(); }
		ASoulEnemy* Boss = FindEnemy(true);
		TestEqual(TEXT("보스 체력"), Boss->GetStats()->Health, 300.0);
		GetPlayer()->GetStats()->MaxHealth = 10000.0;
		GetPlayer()->GetStats()->Health = 10000.0;
		GetPlayer()->TeleportTo(Boss->GetActorLocation() + Boss->GetActorForwardVector() * 700.0, (-Boss->GetActorForwardVector()).Rotation(), false, true);
	});
	WaitFor(TEXT("보스 포효 중 이동 정지"), [] { return GetSpeedLimit(FindEnemy(true)) == 0.f; }, 15.0);
	WaitFor(TEXT("포효 후 이동 복구"), [] { return GetSpeedLimit(FindEnemy(true)) > 0.f; }, 15.0);
	Do([this]
	{
		UGameplayStatics::ApplyDamage(FindEnemy(true), 150.f, nullptr, nullptr, nullptr);
		int32 BossBars = 0;
		for (const USoulHealthWidget* Widget : TObjectRange<USoulHealthWidget>())
		{
			BossBars += Widget->IsInViewport() && Widget->HealthBar && FMath::IsNearlyEqual(Widget->HealthBar->GetPercent(), 0.5f, 0.001f);
		}
		TestEqual(TEXT("화면의 보스 체력바 50%"), BossBars, 1);
	});
	WaitFor(TEXT("보스 공격으로 체력 감소"), [] { return GetPlayer()->GetStats()->Health < 10000.0; }, 25.0);
	return true;
}

IMPLEMENT_CUSTOM_SIMPLE_AUTOMATION_TEST(FSoulTargetLockTest, FSoulScenario, "SoulLike.TargetLock", SoulTest::Flags)
bool FSoulTargetLockTest::RunTest(const FString&)
{
	using namespace SoulTest;
	OpenLevel();
	WaitFor(TEXT("적 로드"), [] { return FindEnemy(false) && FindEnemy(false)->GetController(); });
	Do([]
	{
		if (ASoulEnemy* Boss = FindEnemy(true)) { Boss->Destroy(); }
		ASoulEnemy* Enemy = FindEnemy(false);
		Enemy->GetController()->Destroy();
		const FRotator Facing = (-Enemy->GetActorForwardVector()).Rotation();
		GetPlayer()->TeleportTo(Enemy->GetActorLocation() + Enemy->GetActorForwardVector() * 400.0, Facing, false, true);
		GetPlayer()->GetController()->SetControlRotation(Facing);
	});
	WaitFor(TEXT("카메라 이동"), [] { static int32 Frames = 0; return ++Frames % 30 == 0; });
	Do([] { Press(TEXT("IA_Lock")); });
	WaitFor(TEXT("락온하면 타겟을 보고 이동"), [] { return GetPlayer()->GetCharacterMovement()->bUseControllerDesiredRotation && !GetPlayer()->GetCharacterMovement()->bOrientRotationToMovement; });
	Do([this]
	{
		TArray<AActor*> Attached;
		FindEnemy(false)->GetAttachedActors(Attached);
		TestEqual(TEXT("타겟 마커 부착"), Attached.Num(), 1);
		Press(TEXT("IA_Move"), FInputActionValue(FVector2D(1.0, 0.0)));
	});
	WaitFor(TEXT("입력 간격"), [] { static int32 Frames = 0; return ++Frames % 10 == 0; });
	Do([] { Press(TEXT("IA_Lock")); });
	WaitFor(TEXT("락온 해제"), [] { return !GetPlayer()->GetCharacterMovement()->bUseControllerDesiredRotation; });
	return true;
}

#endif
