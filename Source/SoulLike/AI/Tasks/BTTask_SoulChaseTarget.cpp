#include "AI/Tasks/BTTask_SoulChaseTarget.h"

#include "AIController.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Blueprint/AIAsyncTaskBlueprintProxy.h"
#include "Blueprint/AIBlueprintHelperLibrary.h"
#include "GameFramework/Pawn.h"

void UBTTask_SoulChaseTarget::InitializeFromAsset(UBehaviorTree& Asset)
{
	Super::InitializeFromAsset(Asset);
	if (Asset.BlackboardAsset)
	{
		TargetActor.ResolveSelectedKey(*Asset.BlackboardAsset);
	}
}

EBTNodeResult::Type UBTTask_SoulChaseTarget::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	APawn* Pawn = AIOwner ? AIOwner->GetPawn() : nullptr;
	const UBlackboardComponent* Blackboard = OwnerComp.GetBlackboardComponent();
	AActor* Target = Blackboard ? Cast<AActor>(Blackboard->GetValueAsObject(TargetActor.SelectedKeyName)) : nullptr;
	if (!Pawn || !Target)
	{
		return EBTNodeResult::Failed;
	}

	MoveProxy = UAIBlueprintHelperLibrary::CreateMoveToProxyObject(this, Pawn, FVector::ZeroVector, Target, AcceptanceRadius, false);
	if (!MoveProxy)
	{
		return EBTNodeResult::Failed;
	}

	MoveProxy->OnSuccess.AddDynamic(this, &ThisClass::HandleMoveSucceeded);
	MoveProxy->OnFail.AddDynamic(this, &ThisClass::HandleMoveFailed);
	return EBTNodeResult::InProgress;
}

EBTNodeResult::Type UBTTask_SoulChaseTarget::AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	ReleaseProxy();
	if (AIOwner)
	{
		AIOwner->StopMovement();
	}
	return Super::AbortTask(OwnerComp, NodeMemory);
}

void UBTTask_SoulChaseTarget::HandleMoveSucceeded(EPathFollowingResult::Type)
{
	ReleaseProxy();
	FinishExecute(true);
}

void UBTTask_SoulChaseTarget::HandleMoveFailed(EPathFollowingResult::Type)
{
	ReleaseProxy();
	FinishExecute(false);
}

void UBTTask_SoulChaseTarget::ReleaseProxy()
{
	if (MoveProxy)
	{
		MoveProxy->OnSuccess.RemoveAll(this);
		MoveProxy->OnFail.RemoveAll(this);
		MoveProxy = nullptr;
	}
}
