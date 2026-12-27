#pragma once

#include "GameFramework/PlayerController.h"
#include "SoulPlayerController.generated.h"

class UInputMappingContext;
class UUserWidget;

/** BP_ThirdPersonPlayerController의 부모 */
UCLASS(Abstract)
class SOULLIKE_API ASoulPlayerController : public APlayerController
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, Category = "Soul|Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	/** 터치 조작을 쓰지 않을 때만 추가한다. */
	UPROPERTY(EditDefaultsOnly, Category = "Soul|Input")
	TObjectPtr<UInputMappingContext> MouseLookMappingContext;

	UPROPERTY(EditAnywhere, Category = "Soul|Touch")
	TSubclassOf<UUserWidget> TouchControlsWidgetClass;

	UPROPERTY(EditAnywhere, Category = "Soul|Touch")
	bool bForceTouchControls = false;

private:
	bool ShouldUseTouchControls() const;
};
