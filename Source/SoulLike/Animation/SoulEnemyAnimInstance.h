#pragma once

#include "Animation/AnimInstance.h"
#include "SoulEnemyAnimInstance.generated.h"

/** ABP_Enemy, ABP_Grux의 부모. AnimGraph의 블렌드 스페이스가 두 값을 읽는다. */
UCLASS()
class SOULLIKE_API USoulEnemyAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

protected:
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;

	UPROPERTY(BlueprintReadOnly, Category = "Soul")
	float Speed = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "Soul")
	float Direction = 0.f;
};
