#pragma once

#include "UObject/Interface.h"
#include "SoulEnemyInterface.generated.h"

UINTERFACE(BlueprintType)
class SOULLIKE_API USoulEnemyInterface : public UInterface
{
	GENERATED_BODY()
};

/** BPI_Enemy 대응. 반환값은 공격 애니메이션 길이(초). */
class SOULLIKE_API ISoulEnemyInterface
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Soul|Enemy")
	float SwordAttack();

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Soul|Enemy")
	float BigAttack();
};
