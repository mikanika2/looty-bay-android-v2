#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "LootyHUDWidget.generated.h"

class UButton;
class UCheckBox;
class UOverlay;
class USlider;
class UTextBlock;
class UBorder;
class ULootySettingsSave;

UCLASS()
class LOOTYBAY_API ULootyHUDWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    void SetWeaponStatus(const FText& Status);

protected:
    virtual void NativeConstruct() override;

private:
    UPROPERTY()
    TObjectPtr<ULootySettingsSave> Settings;

    UPROPERTY()
    TObjectPtr<UOverlay> RootOverlay;

    UPROPERTY()
    TObjectPtr<UBorder> SettingsPanel;

    UPROPERTY()
    TObjectPtr<UTextBlock> StatusText;

    UPROPERTY()
    TObjectPtr<UTextBlock> WeaponStatusText;

    UPROPERTY()
    TObjectPtr<USlider> SensitivitySlider;

    UPROPERTY()
    TObjectPtr<UCheckBox> InvertLookCheck;

    UPROPERTY()
    TObjectPtr<UCheckBox> DamageNumbersCheck;

    UFUNCTION()
    void ToggleSettings();

    UFUNCTION()
    void OnSensitivityChanged(float Value);

    UFUNCTION()
    void OnInvertLookChanged(bool bChecked);

    UFUNCTION()
    void OnDamageNumbersChanged(bool bChecked);

    UFUNCTION()
    void SetLowQuality();

    UFUNCTION()
    void SetMediumQuality();

    UFUNCTION()
    void SetHighQuality();

    UFUNCTION()
    void JumpPressed();

    UFUNCTION()
    void JumpReleased();

    UFUNCTION()
    void SprintPressed();

    UFUNCTION()
    void SprintReleased();

    UFUNCTION()
    void CrouchPressed();

    UFUNCTION()
    void CrouchReleased();

    UFUNCTION() void FirePressed();
    UFUNCTION() void FireReleased();
    UFUNCTION() void AimPressed();
    UFUNCTION() void AimReleased();
    UFUNCTION() void ReloadPressed();
    UFUNCTION() void SwitchWeaponPressed();

    void BuildInterface();
    void SaveAndApply();
};