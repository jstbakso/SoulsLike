#pragma once

#include "Blueprint/UserWidget.h"
#include "SoulWidgets.generated.h"

class UImage;
class UProgressBar;
class UTexture2D;

/** WBP_EnemyHealth, WBP_Boss_EnemyHealth의 부모 */
UCLASS(Abstract)
class SOULLIKE_API USoulHealthWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly, Category = "Soul", meta = (BindWidget))
	TObjectPtr<UProgressBar> HealthBar;
};

/** WBP_MainStats의 부모 */
UCLASS(Abstract)
class SOULLIKE_API USoulMainStatsWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly, Category = "Soul", meta = (BindWidget))
	TObjectPtr<UProgressBar> HealthBar;

	UPROPERTY(BlueprintReadOnly, Category = "Soul", meta = (BindWidget))
	TObjectPtr<UProgressBar> StaminaBar;
};

/** WBP_InventorySlots의 부모 */
UCLASS(Abstract)
class SOULLIKE_API USoulInventorySlotsWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/** SlotNumber는 1부터 시작한다. */
	UFUNCTION(BlueprintCallable, Category = "Soul")
	void SetSlotIcon(int32 SlotNumber, UTexture2D* Texture);

protected:
	UPROPERTY(BlueprintReadOnly, Category = "Soul", meta = (BindWidget))
	TObjectPtr<UImage> Icon1;

	UPROPERTY(BlueprintReadOnly, Category = "Soul", meta = (BindWidget))
	TObjectPtr<UImage> Icon2;

	UPROPERTY(BlueprintReadOnly, Category = "Soul", meta = (BindWidget))
	TObjectPtr<UImage> Icon3;

	UPROPERTY(BlueprintReadOnly, Category = "Soul", meta = (BindWidget))
	TObjectPtr<UImage> Icon4;
};

/** WBP_HUD의 부모 */
UCLASS(Abstract)
class SOULLIKE_API USoulHUDWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly, Category = "Soul", meta = (BindWidget))
	TObjectPtr<USoulMainStatsWidget> WBP_MainStats;

	UPROPERTY(BlueprintReadOnly, Category = "Soul", meta = (BindWidget))
	TObjectPtr<USoulInventorySlotsWidget> WBP_InventorySlots;
};
