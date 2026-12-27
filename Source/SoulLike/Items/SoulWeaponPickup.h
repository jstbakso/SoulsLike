#pragma once

#include "GameFramework/Actor.h"
#include "SoulWeaponPickup.generated.h"

class UPrimitiveComponent;
class USoulWeaponData;
class USoundBase;

/** BP_WeaponPickable의 부모 */
UCLASS(Abstract)
class SOULLIKE_API ASoulWeaponPickup : public AActor
{
	GENERATED_BODY()

public:
	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void PostInitializeComponents() override;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon")
	TObjectPtr<USoulWeaponData> WeaponData;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	TObjectPtr<USoundBase> EquipSound;

private:
	UFUNCTION()
	void HandleTriggerOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};
