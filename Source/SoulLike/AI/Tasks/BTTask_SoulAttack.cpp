#include "AI/Tasks/BTTask_SoulAttack.h"

#include "AIController.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "Interfaces/SoulEnemyInterface.h"
#include "TimerManager.h"

EBTNodeResult::Type UBTTask_SoulAttack::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	APawn* Pawn = AIOwner ? AIOwner->GetPawn() : nullptr;
	if (!Pawn || !Pawn->Implements<USoulEnemyInterface>())
	{
		return EBTNodeResult::Failed;
	}

	const float Duration = FMath::Max(StartAttack(*Pawn), UE_KINDA_SMALL_NUMBER);
	OwnerComp.GetWorld()->GetTimerManager().SetTimer(AttackTimer, this, &ThisClass::HandleAttackFinished, Duration, false);
	return EBTNodeResult::InProgress;
}

EBTNodeResult::Type UBTTask_SoulAttack::AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	OwnerComp.GetWorld()->GetTimerManager().ClearTimer(AttackTimer);
	return Super::AbortTask(OwnerComp, NodeMemory);
}

void UBTTask_SoulAttack::HandleAttackFinished()
{
	FinishExecute(true);
}

float UBTTask_SoulSwordAttack::StartAttack(APawn& Pawn)
{
	return ISoulEnemyInterface::Execute_SwordAttack(&Pawn);
}

float UBTTask_SoulBigAttack::StartAttack(APawn& Pawn)
{
	return ISoulEnemyInterface::Execute_BigAttack(&Pawn);
}
