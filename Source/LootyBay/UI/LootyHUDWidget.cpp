#include "LootyHUDWidget.h"
#include "LootySettingsSave.h"
#include "Components/Overlay.h"
#include "Components/OverlaySlot.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/Button.h"
#include "Components/CheckBox.h"
#include "Components/Slider.h"
#include "Components/TextBlock.h"
#include "Components/Border.h"
#include "Blueprint/WidgetTree.h"\n#include "Fonts/SlateFontInfo.h"

namespace
{
    UTextBlock* MakeLabel(UWidgetTree* Tree, const FString& Text, int32 Size = 20)
    {
        UTextBlock* Label = Tree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
        Label->SetText(FText::FromString(Text));
        Label->SetFont(FSlateFontInfo(FName("Roboto"), Size));
        return Label;
    }

    UButton* MakeButton(UWidgetTree* Tree, UVerticalBox* Parent, const FString& Text)
    {
        UButton* Button = Tree->ConstructWidget<UButton>(UButton::StaticClass());
        UTextBlock* Label = MakeLabel(Tree, Text, 18);
        Button->AddChild(Label);
        Parent->AddChild(Button);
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

    UVerticalBox* TopHUD = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());
    RootOverlay->AddChild(TopHUD);
    UTextBlock* Logo = MakeLabel(WidgetTree, TEXT("LOOTY BAY  |  STREET OPERATIONS"), 22);
    TopHUD->AddChild(Logo);
    StatusText = MakeLabel(WidgetTree, TEXT("ЗДОРОВЬЕ 100     БРОНЯ 0     РОЗЫСК ☆☆☆☆☆"), 16);
    TopHUD->AddChild(StatusText);

    UButton* SettingsButton = MakeButton(WidgetTree, TopHUD, TEXT("НАСТРОЙКИ"));
    SettingsButton->OnClicked.AddDynamic(this, &ULootyHUDWidget::ToggleSettings);

    SettingsPanel = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());
    RootOverlay->AddChild(SettingsPanel);
    SettingsPanel->SetVisibility(ESlateVisibility::Collapsed);

    SettingsPanel->AddChild(MakeLabel(WidgetTree, TEXT("НАСТРОЙКИ"), 28));
    SettingsPanel->AddChild(MakeLabel(WidgetTree, TEXT("Чувствительность камеры"), 18));
    SensitivitySlider = WidgetTree->ConstructWidget<USlider>(USlider::StaticClass());
    SensitivitySlider->SetMinValue(0.25f);
    SensitivitySlider->SetMaxValue(2.5f);
    SensitivitySlider->SetValue(Settings ? Settings->LookSensitivity : 1.0f);
    SettingsPanel->AddChild(SensitivitySlider);
    SensitivitySlider->OnValueChanged.AddDynamic(this, &ULootyHUDWidget::OnSensitivityChanged);

    InvertLookCheck = WidgetTree->ConstructWidget<UCheckBox>(UCheckBox::StaticClass());
    InvertLookCheck->SetIsChecked(Settings && Settings->bInvertLook);
    SettingsPanel->AddChild(InvertLookCheck);
    SettingsPanel->AddChild(MakeLabel(WidgetTree, TEXT("Инверсия камеры"), 16));
    InvertLookCheck->OnCheckStateChanged.AddDynamic(this, &ULootyHUDWidget::OnInvertLookChanged);

    DamageNumbersCheck = WidgetTree->ConstructWidget<UCheckBox>(UCheckBox::StaticClass());
    DamageNumbersCheck->SetIsChecked(!Settings || Settings->bShowDamageNumbers);
    SettingsPanel->AddChild(DamageNumbersCheck);
    SettingsPanel->AddChild(MakeLabel(WidgetTree, TEXT("Показывать урон"), 16));
    DamageNumbersCheck->OnCheckStateChanged.AddDynamic(this, &ULootyHUDWidget::OnDamageNumbersChanged);

    SettingsPanel->AddChild(MakeLabel(WidgetTree, TEXT("КАЧЕСТВО ГРАФИКИ"), 18));
    UButton* Low = MakeButton(WidgetTree, SettingsPanel, TEXT("НИЗКОЕ"));
    UButton* Medium = MakeButton(WidgetTree, SettingsPanel, TEXT("СРЕДНЕЕ"));
    UButton* High = MakeButton(WidgetTree, SettingsPanel, TEXT("ВЫСОКОЕ"));
    Low->OnClicked.AddDynamic(this, &ULootyHUDWidget::SetLowQuality);
    Medium->OnClicked.AddDynamic(this, &ULootyHUDWidget::SetMediumQuality);
    High->OnClicked.AddDynamic(this, &ULootyHUDWidget::SetHighQuality);
    UButton* Close = MakeButton(WidgetTree, SettingsPanel, TEXT("ЗАКРЫТЬ"));
    Close->OnClicked.AddDynamic(this, &ULootyHUDWidget::ToggleSettings);
}

void ULootyHUDWidget::ToggleSettings()
{
    if (!SettingsPanel) return;
    const bool bOpen = SettingsPanel->GetVisibility() != ESlateVisibility::Visible;
    SettingsPanel->SetVisibility(bOpen ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
}

void ULootyHUDWidget::OnSensitivityChanged(float Value)
{
    if (Settings) { Settings->LookSensitivity = Value; Settings->Save(); }
}

void ULootyHUDWidget::OnInvertLookChanged(bool bChecked)
{
    if (Settings) { Settings->bInvertLook = bChecked; Settings->Save(); }
}

void ULootyHUDWidget::OnDamageNumbersChanged(bool bChecked)
{
    if (Settings) { Settings->bShowDamageNumbers = bChecked; Settings->Save(); }
}

void ULootyHUDWidget::SaveAndApply()
{
    if (Settings) { Settings->Apply(); Settings->Save(); }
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