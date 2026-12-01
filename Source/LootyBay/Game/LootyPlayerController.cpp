#include "LootyPlayerController.h"
#include "Blueprint/UserWidget.h"
#include "GameFramework/Character.h"
#include "Characters/LootyPlayerCharacter.h"
#include "UI/LootyHUDWidget.h"

ALootyPlayerController::ALootyPlayerController() { bShowMouseCursor = false; }

void ALootyPlayerController::BeginPlay()
{
    Super::BeginPlay();
    if (IsLocalController())
    {
        HUDWidget = CreateWidget<ULootyHUDWidget>(this, ULootyHUDWidget::StaticClass());
        if (HUDWidget) HUDWidget->AddToViewport(10);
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
        FInputModeUIOnly Mode;
        Mode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
        SetInputMode(Mode);
    }
    else SetInputMode(FInputModeGameOnly());
}
void ALootyPlayerController::MobileJumpPressed() { if (ACharacter* C = Cast<ACharacter>(GetPawn())) C->Jump(); }
void ALootyPlayerController::MobileJumpReleased() { if (ACharacter* C = Cast<ACharacter>(GetPawn())) C->StopJumping(); }
void ALootyPlayerController::MobileSprintPressed() { if (ALootyPlayerCharacter* C = Cast<ALootyPlayerCharacter>(GetPawn())) C->StartSprint(); }
void ALootyPlayerController::MobileSprintReleased() { if (ALootyPlayerCharacter* C = Cast<ALootyPlayerCharacter>(GetPawn())) C->StopSprint(); }
void ALootyPlayerController::MobileCrouchPressed() { if (ACharacter* C = Cast<ACharacter>(GetPawn())) C->Crouch(); }
void ALootyPlayerController::MobileCrouchReleased() { if (ACharacter* C = Cast<ACharacter>(GetPawn())) C->UnCrouch(); }
void ALootyPlayerController::MobileFirePressed() { if (ALootyPlayerCharacter* C = Cast<ALootyPlayerCharacter>(GetPawn())) C->StartFire(); }
void ALootyPlayerController::MobileFireReleased() { if (ALootyPlayerCharacter* C = Cast<ALootyPlayerCharacter>(GetPawn())) C->StopFire(); }
void ALootyPlayerController::MobileReload() { if (ALootyPlayerCharacter* C = Cast<ALootyPlayerCharacter>(GetPawn())) C->ReloadWeapon(); }
void ALootyPlayerController::MobileSwitchWeapon() { if (ALootyPlayerCharacter* C = Cast<ALootyPlayerCharacter>(GetPawn())) C->SwitchWeapon(); }
void ALootyPlayerController::MobileAimPressed() { if (ALootyPlayerCharacter* C = Cast<ALootyPlayerCharacter>(GetPawn())) C->SetAiming(true); }
void ALootyPlayerController::MobileAimReleased() { if (ALootyPlayerCharacter* C = Cast<ALootyPlayerCharacter>(GetPawn())) C->SetAiming(false); }
void ALootyPlayerController::RefreshPlayerSettings()
{
    if (ALootyPlayerCharacter* C = Cast<ALootyPlayerCharacter>(GetPawn())) C->ReloadSettings();
}
void ALootyPlayerController::UpdateWeaponStatus(const FText& Status)
{
    if (ULootyHUDWidget* HUD = Cast<ULootyHUDWidget>(HUDWidget)) HUD->SetWeaponStatus(Status);
}