#include "LootyPlayerController.h"
#include "Blueprint/UserWidget.h"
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
    }
}