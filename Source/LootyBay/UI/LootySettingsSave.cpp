#include "LootySettingsSave.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/GameUserSettings.h"

namespace
{
    const TCHAR* LootySettingsSlot = TEXT("LootyBay_Settings");
}

ULootySettingsSave* ULootySettingsSave::LoadOrCreate()
{
    if (UGameplayStatics::DoesSaveGameExist(LootySettingsSlot, 0))
    {
        if (USaveGame* Loaded = UGameplayStatics::LoadGameFromSlot(LootySettingsSlot, 0))
        {
            if (ULootySettingsSave* Settings = Cast<ULootySettingsSave>(Loaded))
            {
                return Settings;
            }
        }
    }

    ULootySettingsSave* Settings = Cast<ULootySettingsSave>(
        UGameplayStatics::CreateSaveGameObject(StaticClass()));
    if (Settings)
    {
        Settings->Save();
    }
    return Settings;
}

void ULootySettingsSave::Apply()
{
    if (UGameUserSettings* UserSettings = GEngine ? GEngine->GetGameUserSettings() : nullptr)
    {
        UserSettings->SetOverallScalabilityLevel(FMath::Clamp(GraphicsQuality, 0, 3));
        UserSettings->ApplySettings(false);
    }
}

void ULootySettingsSave::Save()
{
    UGameplayStatics::SaveGameToSlot(this, LootySettingsSlot, 0);
}