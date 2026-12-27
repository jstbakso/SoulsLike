#pragma once

#include "Engine/DataAsset.h"
#include "SoulWeaponData.generated.h"

class UStaticMesh;
class UTexture2D;

/** BP_DA_Weapon의 부모 */
UCLASS(BlueprintType, Blueprintable)
class SOULLIKE_API USoulWeaponData : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon")
	FString WeaponName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon")
	double Damage = 0.0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon")
	TObjectPtr<UTexture2D> Icon;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon")
	TObjectPtr<UStaticMesh> StaticMesh;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon")
	FString Socket;
};
