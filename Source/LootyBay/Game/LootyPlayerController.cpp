#include "LootyPlayerController.h"
#include "Blueprint/UserWidget.h"
#include "GameFramework/Character.h"
#include "Characters/LootyPlayerCharacter.h"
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

void ALootyPlayerController::MobileJumpPressed()
{
    if (ACharacter* Character = Cast<ACharacter>(GetPawn())) Character->Jump();
}

void ALootyPlayerController::MobileJumpReleased()
{
    if (ACharacter* Character = Cast<ACharacter>(GetPawn())) Character->StopJumping();
}

void ALootyPlayerController::MobileSprintPressed()
{
    if (ALootyPlayerCharacter* Character = Cast<ALootyPlayerCharacter>(GetPawn())) Character->StartSprint();
}

void ALootyPlayerController::MobileSprintReleased()
{
    if (ALootyPlayerCharacter* Character = Cast<ALootyPlayerCharacter>(GetPawn())) Character->StopSprint();
}

void ALootyPlayerController::MobileCrouchPressed()
{
    if (ACharacter* Character = Cast<ACharacter>(GetPawn())) Character->Crouch();
}

void ALootyPlayerController::MobileCrouchReleased()
{
    if (ACharacter* Character = Cast<ACharacter>(GetPawn())) Character->UnCrouch();
}

void ALootyPlayerController::RefreshPlayerSettings()
{
    if (ALootyPlayerCharacter* Character = Cast<ALootyPlayerCharacter>(GetPawn()))
    {
        Character->ReloadSettings();
    }
}
