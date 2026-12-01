#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "LootyPlayerController.generated.h"

class UUserWidget;

UCLASS()
class LOOTYBAY_API ALootyPlayerController : public APlayerController
{
    GENERATED_BODY()

public:
    ALootyPlayerController();

    UFUNCTION(BlueprintCallable, Category="UI")
    void SetMenuOpen(bool bOpen);

    UFUNCTION(BlueprintCallable, Category="Mobile Controls")
    void MobileJumpPressed();

    UFUNCTION(BlueprintCallable, Category="Mobile Controls")
    void MobileJumpReleased();

    UFUNCTION(BlueprintCallable, Category="Mobile Controls")
    void MobileSprintPressed();

    UFUNCTION(BlueprintCallable, Category="Mobile Controls")
    void MobileSprintReleased();

    UFUNCTION(BlueprintCallable, Category="Mobile Controls")
    void MobileCrouchPressed();

    UFUNCTION(BlueprintCallable, Category="Mobile Controls")
    void MobileCrouchReleased();

    UFUNCTION(BlueprintCallable, Category="Settings")
    void RefreshPlayerSettings();

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY()
    TObjectPtr<UUserWidget> HUDWidget;
};