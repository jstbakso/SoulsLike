#include "Player/SoulPlayerController.h"

#include "Blueprint/UserWidget.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "InputMappingContext.h"
#include "Kismet/GameplayStatics.h"

void ASoulPlayerController::BeginPlay()
{
	Super::BeginPlay();

	UEnhancedInputLocalPlayerSubsystem* Input = IsLocalPlayerController()
		? ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer())
		: nullptr;
	if (!Input)
	{
		return;
	}

	Input->AddMappingContext(DefaultMappingContext, 0);

	if (!ShouldUseTouchControls())
	{
		Input->AddMappingContext(MouseLookMappingContext, 0);
	}
	else if (TouchControlsWidgetClass)
	{
		CreateWidget<UUserWidget>(this, TouchControlsWidgetClass)->AddToPlayerScreen();
	}
}

bool ASoulPlayerController::ShouldUseTouchControls() const
{
	const FString Platform = UGameplayStatics::GetPlatformName();
	return Platform == TEXT("iOS") || Platform == TEXT("Android") || bForceTouchControls;
}
