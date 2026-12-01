#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "LootySettingsSave.generated.h"

UCLASS()
class LOOTYBAY_API ULootySettingsSave : public USaveGame
{
    GENERATED_BODY()

public:
    UPROPERTY(BlueprintReadWrite, Category="Settings")
    float LookSensitivity = 1.0f;

    UPROPERTY(BlueprintReadWrite, Category="Settings")
    float JoystickOpacity = 0.75f;

    UPROPERTY(BlueprintReadWrite, Category="Settings")
    int32 GraphicsQuality = 2;

    UPROPERTY(BlueprintReadWrite, Category="Settings")
    bool bInvertLook = false;

    UPROPERTY(BlueprintReadWrite, Category="Settings")
    bool bShowDamageNumbers = true;

    static ULootySettingsSave* LoadOrCreate();
    void Apply();
    void Save();
};