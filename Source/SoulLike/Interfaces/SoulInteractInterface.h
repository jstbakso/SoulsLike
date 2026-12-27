#pragma once

#include "UObject/Interface.h"
#include "SoulInteractInterface.generated.h"

class USoulWeaponData;

UINTERFACE(BlueprintType)
class SOULLIKE_API USoulInteractInterface : public UInterface
{
	GENERATED_BODY()
};

/** BPI_Interact 대응 */
class SOULLIKE_API ISoulInteractInterface
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Soul|Interact")
	void PickUpWeapon(USoulWeaponData* WeaponData);
};
