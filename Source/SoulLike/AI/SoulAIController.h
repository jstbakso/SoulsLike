#pragma once

#include "AIController.h"
#include "SoulAIController.generated.h"

class UBehaviorTree;

/** BP_AI_Enemy, BP_AI_Enemy_Boss의 부모 */
UCLASS(Abstract)
class SOULLIKE_API ASoulAIController : public AAIController
{
	GENERATED_BODY()

public:
	virtual void PostInitializeComponents() override;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, Category = "Soul|AI")
	TObjectPtr<UBehaviorTree> BehaviorTree;

private:
	UFUNCTION()
	void HandleSeePawn(APawn* SeenPawn);
};
