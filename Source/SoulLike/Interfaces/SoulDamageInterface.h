#pragma once

#include "UObject/Interface.h"
#include "SoulDamageInterface.generated.h"

UINTERFACE(BlueprintType)
class SOULLIKE_API USoulDamageInterface : public UInterface
{
	GENERATED_BODY()
};

/** BPI_Damage 대응 */
class SOULLIKE_API ISoulDamageInterface
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Soul|Damage")
	void BeginSwordTrace();

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Soul|Damage")
	void EndSwordTrace();

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Soul|Damage")
	void PointDamageTrace();

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Soul|Damage")
	void Die();
};
