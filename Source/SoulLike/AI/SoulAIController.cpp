#include "AI/SoulAIController.h"

#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Perception/PawnSensingComponent.h"

namespace
{
	// BD_AI 블랙보드의 키 이름
	const FName SeeingTargetKey(TEXT("SeeingTarget?"));
	const FName TargetActorKey(TEXT("TargetActor"));
}

void ASoulAIController::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	// PawnSensing은 5.5부터 지원 중단(deprecated) 상태다. 다음 엔진 버전으로 올리기 전에 AIPerception으로 바꿔야 한다.
	PRAGMA_DISABLE_DEPRECATION_WARNINGS
	if (UPawnSensingComponent* PawnSensing = FindComponentByClass<UPawnSensingComponent>())
	{
		PawnSensing->OnSeePawn.AddUniqueDynamic(this, &ThisClass::HandleSeePawn);
	}
	PRAGMA_ENABLE_DEPRECATION_WARNINGS
}

void ASoulAIController::BeginPlay()
{
	Super::BeginPlay();

	if (BehaviorTree)
	{
		RunBehaviorTree(BehaviorTree);
	}
}

void ASoulAIController::HandleSeePawn(APawn* SeenPawn)
{
	if (UBlackboardComponent* BlackboardComponent = GetBlackboardComponent())
	{
		BlackboardComponent->SetValueAsBool(SeeingTargetKey, true);
		BlackboardComponent->SetValueAsObject(TargetActorKey, SeenPawn);
	}
}
