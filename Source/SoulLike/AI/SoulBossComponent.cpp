#include "AI/SoulBossComponent.h"

#include "AI/SoulEnemy.h"
#include "Animation/AnimMontage.h"
#include "Components/PrimitiveComponent.h"
#include "Components/SoulStatsComponent.h"
#include "Core/SoulStatics.h"
#include "Engine/World.h"
#include "Player/SoulPlayerCharacter.h"
#include "TimerManager.h"
#include "UI/SoulWidgets.h"

USoulBossComponent::USoulBossComponent()
{
	bWantsInitializeComponent = true;
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
}

void USoulBossComponent::InitializeComponent()
{
	Super::InitializeComponent();

	Boss = Cast<ASoulEnemy>(GetOwner());
	if (!Boss)
	{
		return;
	}

	TraceStart = SoulStatics::FindComponent<USceneComponent>(*Boss, TEXT("Boss Start Sword Trace Pos"));
	TraceEnd = SoulStatics::FindComponent<USceneComponent>(*Boss, TEXT("Boss End Sword Trace Pos"));
	if (UPrimitiveComponent* Trigger = SoulStatics::FindComponent<UPrimitiveComponent>(*Boss, TEXT("TriggerArea")))
	{
		Trigger->OnComponentBeginOverlap.AddUniqueDynamic(this, &ThisClass::HandleTriggerOverlap);
	}
}

void USoulBossComponent::BeginPlay()
{
	Super::BeginPlay();
	UpdateTracePositions();
	SetComponentTickEnabled(bTracePositionsFollowBoss);
}

void USoulBossComponent::TickComponent(const float DeltaTime, const ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	UpdateTracePositions();
}

void USoulBossComponent::UpdateTracePositions() const
{
	if (Boss && TraceStart && TraceEnd)
	{
		Boss->SetBossTracePositions(TraceStart->GetComponentLocation(), TraceEnd->GetComponentLocation());
	}
}

void USoulBossComponent::HandleTriggerOverlap(UPrimitiveComponent*, AActor* OtherActor, UPrimitiveComponent*, int32, bool, const FHitResult&)
{
	if (!Boss || !Cast<ASoulPlayerCharacter>(OtherActor))
	{
		return;
	}

	if (!HealthWidget && HealthWidgetClass)
	{
		HealthWidget = CreateWidget<USoulHealthWidget>(GetWorld(), HealthWidgetClass);
		HealthWidget->AddToViewport();
	}

	GetWorld()->GetTimerManager().SetTimerForNextTick(this, &ThisClass::ConnectHealthBar);
}

void USoulBossComponent::ConnectHealthBar()
{
	if (HealthWidget && Boss->GetStats())
	{
		Boss->GetStats()->SetHealthProgressBar(HealthWidget->HealthBar);
	}

	if (!bBattleCryPlayed)
	{
		bBattleCryPlayed = true;
		Boss->PlayRootedMontage(BattleCryMontage);
	}
}
