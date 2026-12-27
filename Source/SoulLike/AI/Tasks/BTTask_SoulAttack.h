#pragma once

#include "BehaviorTree/Tasks/BTTask_BlueprintBase.h"
#include "BTTask_SoulAttack.generated.h"

/** 공격을 실행하고 애니메이션 길이만큼 기다리는 태스크의 공통 부분 */
UCLASS(Abstract)
class SOULLIKE_API UBTTask_SoulAttack : public UBTTask_BlueprintBase
{
	GENERATED_BODY()

public:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	virtual EBTNodeResult::Type AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

protected:
	/** 공격을 시작하고 길이(초)를 돌려준다. */
	virtual float StartAttack(APawn& Pawn) { return 0.f; }

private:
	void HandleAttackFinished();

	FTimerHandle AttackTimer;
};

/** Task_SwordAttack의 부모 */
UCLASS(Abstract, Blueprintable)
class SOULLIKE_API UBTTask_SoulSwordAttack : public UBTTask_SoulAttack
{
	GENERATED_BODY()

protected:
	virtual float StartAttack(APawn& Pawn) override;
};

/** Task_BigAttack의 부모 */
UCLASS(Abstract, Blueprintable)
class SOULLIKE_API UBTTask_SoulBigAttack : public UBTTask_SoulAttack
{
	GENERATED_BODY()

protected:
	virtual float StartAttack(APawn& Pawn) override;
};
