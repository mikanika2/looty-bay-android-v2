#include "LootyPlayerController.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "UI/LootyHUDWidget.h"

ALootyPlayerController::ALootyPlayerController()
{
    bShowMouseCursor = false;
}

void ALootyPlayerController::BeginPlay()
{
    Super::BeginPlay();
    if (IsLocalController())
    {
        HUDWidget = CreateWidget<ULootyHUDWidget>(this, ULootyHUDWidget::StaticClass());
        if (HUDWidget)
        {
            HUDWidget->AddToViewport(10);
        }

        bEnableTouchEvents = true;
        bEnableTouchOverEvents = true;
        SetInputMode(FInputModeGameOnly());
    }
}

void ALootyPlayerController::SetMenuOpen(bool bOpen)
{
    if (!IsLocalController()) return;

    SetPause(bOpen);
    bShowMouseCursor = bOpen;

    if (bOpen)
    {
        FInputModeUIOnly InputMode;
        InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
        SetInputMode(InputMode);
    }
    else
    {
        SetInputMode(FInputModeGameOnly());
    }
}