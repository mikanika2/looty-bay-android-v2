#include "LootyHUDWidget.h"
#include "LootySettingsSave.h"
#include "Game/LootyPlayerController.h"
#include "Components/Overlay.h"
#include "Components/OverlaySlot.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Components/Button.h"
#include "Components/CheckBox.h"
#include "Components/Slider.h"
#include "Components/TextBlock.h"
#include "Components/Border.h"
#include "Blueprint/WidgetTree.h"
#include "Fonts/SlateFontInfo.h"

namespace
{
    UTextBlock* MakeLabel(UWidgetTree* Tree, const FString& Text, int32 Size = 18)
    {
        UTextBlock* Label = Tree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
        Label->SetText(FText::FromString(Text));
        Label->SetFont(FSlateFontInfo(FName("Roboto"), Size));
        Label->SetColorAndOpacity(FSlateColor(FLinearColor(0.92f, 0.94f, 0.98f, 1.0f)));
        return Label;
    }

    UButton* MakeButton(UWidgetTree* Tree, UVerticalBox* Parent, const FString& Text)
    {
        UButton* Button = Tree->ConstructWidget<UButton>(UButton::StaticClass());
        UTextBlock* Label = MakeLabel(Tree, Text, 17);
        Button->AddChild(Label);
        if (UVerticalBoxSlot* Slot = Cast<UVerticalBoxSlot>(Parent->AddChild(Button)))
        {
            Slot->SetPadding(FMargin(0.0f, 5.0f));
        }
        return Button;
    }
}

void ULootyHUDWidget::NativeConstruct()
{
    Super::NativeConstruct();
    Settings = ULootySettingsSave::LoadOrCreate();
    if (Settings)
    {
        Settings->Apply();
    }
    BuildInterface();
}

void ULootyHUDWidget::BuildInterface()
{
    if (!WidgetTree) return;

    RootOverlay = WidgetTree->ConstructWidget<UOverlay>(UOverlay::StaticClass());
    WidgetTree->RootWidget = RootOverlay;

    // Compact status panel in the top-left corner.
    UBorder* TopPanel = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass());
    TopPanel->SetPadding(FMargin(16.0f, 10.0f));
    TopPanel->SetBrushColor(FLinearColor(0.025f, 0.035f, 0.05f, 0.88f));
    UVerticalBox* TopContent = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());
    TopPanel->SetContent(TopContent);
    TopContent->AddChild(MakeLabel(WidgetTree, TEXT("LOOTY BAY  |  STREET OPERATIONS"), 20));
    StatusText = MakeLabel(WidgetTree, TEXT("ЗДОРОВЬЕ  100     БРОНЯ  0     РОЗЫСК  ☆☆☆☆☆"), 15);
    TopContent->AddChild(StatusText);
    WeaponStatusText = MakeLabel(WidgetTree, TEXT("ПИСТОЛЕТ   12 / 60"), 16);
    TopContent->AddChild(WeaponStatusText);
    UButton* SettingsButton = MakeButton(WidgetTree, TopContent, TEXT("НАСТРОЙКИ"));
    SettingsButton->OnClicked.AddDynamic(this, &ULootyHUDWidget::ToggleSettings);

    if (UOverlaySlot* TopSlot = Cast<UOverlaySlot>(RootOverlay->AddChild(TopPanel)))
    {
        TopSlot->SetHorizontalAlignment(HAlign_Left);
        TopSlot->SetVerticalAlignment(VAlign_Top);
        TopSlot->SetPadding(FMargin(18.0f));
    }

    UTextBlock* Crosshair = MakeLabel(WidgetTree, TEXT("+"), 26);
    Crosshair->SetJustification(ETextJustify::Center);
    if (UOverlaySlot* CrosshairSlot = Cast<UOverlaySlot>(RootOverlay->AddChild(Crosshair)))
    {
        CrosshairSlot->SetHorizontalAlignment(HAlign_Center);
        CrosshairSlot->SetVerticalAlignment(VAlign_Center);
    }

    // Touch actions are grouped in the top-right so they do not cover either virtual joystick.
    UBorder* TouchPanel = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass());
    TouchPanel->SetPadding(FMargin(10.0f));
    TouchPanel->SetBrushColor(FLinearColor(0.025f, 0.035f, 0.05f, 0.72f));
    UVerticalBox* TouchButtons = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());
    TouchPanel->SetContent(TouchButtons);
    UButton* FireButton = MakeButton(WidgetTree, TouchButtons, TEXT("ОГОНЬ"));
    UButton* AimButton = MakeButton(WidgetTree, TouchButtons, TEXT("ПРИЦЕЛ"));
    UButton* ReloadButton = MakeButton(WidgetTree, TouchButtons, TEXT("ПЕРЕЗАРЯДКА"));
    UButton* SwitchButton = MakeButton(WidgetTree, TouchButtons, TEXT("СМЕНИТЬ"));
    UButton* JumpButton = MakeButton(WidgetTree, TouchButtons, TEXT("ПРЫЖОК"));
    UButton* SprintButton = MakeButton(WidgetTree, TouchButtons, TEXT("БЕГ"));
    UButton* CrouchButton = MakeButton(WidgetTree, TouchButtons, TEXT("ПРИСЕСТЬ"));
    FireButton->OnPressed.AddDynamic(this, &ULootyHUDWidget::FirePressed);
    FireButton->OnReleased.AddDynamic(this, &ULootyHUDWidget::FireReleased);
    AimButton->OnPressed.AddDynamic(this, &ULootyHUDWidget::AimPressed);
    AimButton->OnReleased.AddDynamic(this, &ULootyHUDWidget::AimReleased);
    ReloadButton->OnClicked.AddDynamic(this, &ULootyHUDWidget::ReloadPressed);
    SwitchButton->OnClicked.AddDynamic(this, &ULootyHUDWidget::SwitchWeaponPressed);
    JumpButton->OnPressed.AddDynamic(this, &ULootyHUDWidget::JumpPressed);
    JumpButton->OnReleased.AddDynamic(this, &ULootyHUDWidget::JumpReleased);
    SprintButton->OnPressed.AddDynamic(this, &ULootyHUDWidget::SprintPressed);
    SprintButton->OnReleased.AddDynamic(this, &ULootyHUDWidget::SprintReleased);
    CrouchButton->OnPressed.AddDynamic(this, &ULootyHUDWidget::CrouchPressed);
    CrouchButton->OnReleased.AddDynamic(this, &ULootyHUDWidget::CrouchReleased);
    if (UOverlaySlot* TouchSlot = Cast<UOverlaySlot>(RootOverlay->AddChild(TouchPanel)))
    {
        TouchSlot->SetHorizontalAlignment(HAlign_Right);
        TouchSlot->SetVerticalAlignment(VAlign_Top);
        TouchSlot->SetPadding(FMargin(18.0f));
    }

    // Centered settings card; it no longer stretches over the entire screen.
    SettingsPanel = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass());
    SettingsPanel->SetPadding(FMargin(22.0f));
    SettingsPanel->SetBrushColor(FLinearColor(0.035f, 0.045f, 0.065f, 0.97f));
    UVerticalBox* SettingsContent = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());
    SettingsPanel->SetContent(SettingsContent);

    SettingsContent->AddChild(MakeLabel(WidgetTree, TEXT("НАСТРОЙКИ"), 27));
    SettingsContent->AddChild(MakeLabel(WidgetTree, TEXT("Чувствительность камеры"), 17));

    SensitivitySlider = WidgetTree->ConstructWidget<USlider>(USlider::StaticClass());
    SensitivitySlider->SetMinValue(0.25f);
    SensitivitySlider->SetMaxValue(2.5f);
    SensitivitySlider->SetValue(Settings ? Settings->LookSensitivity : 1.0f);
    SettingsContent->AddChild(SensitivitySlider);
    SensitivitySlider->OnValueChanged.AddDynamic(this, &ULootyHUDWidget::OnSensitivityChanged);

    InvertLookCheck = WidgetTree->ConstructWidget<UCheckBox>(UCheckBox::StaticClass());
    InvertLookCheck->SetIsChecked(Settings && Settings->bInvertLook);
    SettingsContent->AddChild(InvertLookCheck);
    SettingsContent->AddChild(MakeLabel(WidgetTree, TEXT("Инверсия камеры"), 16));
    InvertLookCheck->OnCheckStateChanged.AddDynamic(this, &ULootyHUDWidget::OnInvertLookChanged);

    DamageNumbersCheck = WidgetTree->ConstructWidget<UCheckBox>(UCheckBox::StaticClass());
    DamageNumbersCheck->SetIsChecked(!Settings || Settings->bShowDamageNumbers);
    SettingsContent->AddChild(DamageNumbersCheck);
    SettingsContent->AddChild(MakeLabel(WidgetTree, TEXT("Показывать урон"), 16));
    DamageNumbersCheck->OnCheckStateChanged.AddDynamic(this, &ULootyHUDWidget::OnDamageNumbersChanged);

    SettingsContent->AddChild(MakeLabel(WidgetTree, TEXT("КАЧЕСТВО ГРАФИКИ"), 17));
    UButton* Low = MakeButton(WidgetTree, SettingsContent, TEXT("НИЗКОЕ"));
    UButton* Medium = MakeButton(WidgetTree, SettingsContent, TEXT("СРЕДНЕЕ"));
    UButton* High = MakeButton(WidgetTree, SettingsContent, TEXT("ВЫСОКОЕ"));
    Low->OnClicked.AddDynamic(this, &ULootyHUDWidget::SetLowQuality);
    Medium->OnClicked.AddDynamic(this, &ULootyHUDWidget::SetMediumQuality);
    High->OnClicked.AddDynamic(this, &ULootyHUDWidget::SetHighQuality);

    UButton* Close = MakeButton(WidgetTree, SettingsContent, TEXT("ПРОДОЛЖИТЬ"));
    Close->OnClicked.AddDynamic(this, &ULootyHUDWidget::ToggleSettings);

    if (UOverlaySlot* SettingsSlot = Cast<UOverlaySlot>(RootOverlay->AddChild(SettingsPanel)))
    {
        SettingsSlot->SetHorizontalAlignment(HAlign_Center);
        SettingsSlot->SetVerticalAlignment(VAlign_Center);
        SettingsSlot->SetPadding(FMargin(20.0f));
    }
    SettingsPanel->SetVisibility(ESlateVisibility::Collapsed);
}

void ULootyHUDWidget::SetWeaponStatus(const FText& Status)
{
    if (WeaponStatusText) WeaponStatusText->SetText(Status);
}

void ULootyHUDWidget::ToggleSettings()
{
    if (!SettingsPanel) return;
    const bool bOpen = SettingsPanel->GetVisibility() != ESlateVisibility::Visible;
    SettingsPanel->SetVisibility(bOpen ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);

    if (ALootyPlayerController* PC = Cast<ALootyPlayerController>(GetOwningPlayer()))
    {
        PC->SetMenuOpen(bOpen);
    }
}

void ULootyHUDWidget::OnSensitivityChanged(float Value)
{
    if (Settings) { Settings->LookSensitivity = FMath::Clamp(Value, 0.25f, 2.5f); SaveAndApply(); }
}

void ULootyHUDWidget::OnInvertLookChanged(bool bChecked)
{
    if (Settings) { Settings->bInvertLook = bChecked; SaveAndApply(); }
}

void ULootyHUDWidget::OnDamageNumbersChanged(bool bChecked)
{
    if (Settings) { Settings->bShowDamageNumbers = bChecked; SaveAndApply(); }
}

void ULootyHUDWidget::SaveAndApply()
{
    if (Settings) { Settings->Apply(); Settings->Save(); }
    if (ALootyPlayerController* PC = Cast<ALootyPlayerController>(GetOwningPlayer())) PC->RefreshPlayerSettings();
}

void ULootyHUDWidget::SetLowQuality()
{
    if (Settings) { Settings->GraphicsQuality = 0; SaveAndApply(); }
}

void ULootyHUDWidget::SetMediumQuality()
{
    if (Settings) { Settings->GraphicsQuality = 2; SaveAndApply(); }
}

void ULootyHUDWidget::SetHighQuality()
{
    if (Settings) { Settings->GraphicsQuality = 3; SaveAndApply(); }
}

void ULootyHUDWidget::JumpPressed()
{
    if (ALootyPlayerController* PC = Cast<ALootyPlayerController>(GetOwningPlayer())) PC->MobileJumpPressed();
}

void ULootyHUDWidget::JumpReleased()
{
    if (ALootyPlayerController* PC = Cast<ALootyPlayerController>(GetOwningPlayer())) PC->MobileJumpReleased();
}

void ULootyHUDWidget::SprintPressed()
{
    if (ALootyPlayerController* PC = Cast<ALootyPlayerController>(GetOwningPlayer())) PC->MobileSprintPressed();
}

void ULootyHUDWidget::SprintReleased()
{
    if (ALootyPlayerController* PC = Cast<ALootyPlayerController>(GetOwningPlayer())) PC->MobileSprintReleased();
}

void ULootyHUDWidget::CrouchPressed()
{
    if (ALootyPlayerController* PC = Cast<ALootyPlayerController>(GetOwningPlayer())) PC->MobileCrouchPressed();
}

void ULootyHUDWidget::CrouchReleased()
{
    if (ALootyPlayerController* PC = Cast<ALootyPlayerController>(GetOwningPlayer())) PC->MobileCrouchReleased();
}

void ULootyHUDWidget::FirePressed()
{
    if (ALootyPlayerController* PC = Cast<ALootyPlayerController>(GetOwningPlayer())) PC->MobileFirePressed();
}
void ULootyHUDWidget::FireReleased()
{
    if (ALootyPlayerController* PC = Cast<ALootyPlayerController>(GetOwningPlayer())) PC->MobileFireReleased();
}
void ULootyHUDWidget::AimPressed()
{
    if (ALootyPlayerController* PC = Cast<ALootyPlayerController>(GetOwningPlayer())) PC->MobileAimPressed();
}
void ULootyHUDWidget::AimReleased()
{
    if (ALootyPlayerController* PC = Cast<ALootyPlayerController>(GetOwningPlayer())) PC->MobileAimReleased();
}
void ULootyHUDWidget::ReloadPressed()
{
    if (ALootyPlayerController* PC = Cast<ALootyPlayerController>(GetOwningPlayer())) PC->MobileReload();
}
void ULootyHUDWidget::SwitchWeaponPressed()
{
    if (ALootyPlayerController* PC = Cast<ALootyPlayerController>(GetOwningPlayer())) PC->MobileSwitchWeapon();
}
