#pragma once

#include "BehaviorTree/BehaviorTreeTypes.h"
#include "BehaviorTree/Tasks/BTTask_BlueprintBase.h"
#include "Navigation/PathFollowingComponent.h"
#include "BTTask_SoulChaseTarget.generated.h"

class UAIAsyncTaskBlueprintProxy;

/** Task_ChaseTarget의 부모 */
UCLASS(Abstract, Blueprintable)
class SOULLIKE_API UBTTask_SoulChaseTarget : public UBTTask_BlueprintBase
{
	GENERATED_BODY()

public:
	virtual void InitializeFromAsset(UBehaviorTree& Asset) override;
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	virtual EBTNodeResult::Type AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

protected:
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector TargetActor;

	UPROPERTY(EditAnywhere, Category = "Node")
	float AcceptanceRadius = 120.f;

private:
	UFUNCTION()
	void HandleMoveSucceeded(EPathFollowingResult::Type MovementResult);

	UFUNCTION()
	void HandleMoveFailed(EPathFollowingResult::Type MovementResult);

	void ReleaseProxy();

	UPROPERTY(Transient)
	TObjectPtr<UAIAsyncTaskBlueprintProxy> MoveProxy;
};
