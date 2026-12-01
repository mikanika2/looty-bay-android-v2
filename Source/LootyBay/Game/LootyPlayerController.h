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
    UFUNCTION(BlueprintCallable, Category="UI") void SetMenuOpen(bool bOpen);
    UFUNCTION(BlueprintCallable, Category="Mobile Controls") void MobileJumpPressed();
    UFUNCTION(BlueprintCallable, Category="Mobile Controls") void MobileJumpReleased();
    UFUNCTION(BlueprintCallable, Category="Mobile Controls") void MobileSprintPressed();
    UFUNCTION(BlueprintCallable, Category="Mobile Controls") void MobileSprintReleased();
    UFUNCTION(BlueprintCallable, Category="Mobile Controls") void MobileCrouchPressed();
    UFUNCTION(BlueprintCallable, Category="Mobile Controls") void MobileCrouchReleased();
    UFUNCTION(BlueprintCallable, Category="Mobile Controls") void MobileFirePressed();
    UFUNCTION(BlueprintCallable, Category="Mobile Controls") void MobileFireReleased();
    UFUNCTION(BlueprintCallable, Category="Mobile Controls") void MobileReload();
    UFUNCTION(BlueprintCallable, Category="Mobile Controls") void MobileSwitchWeapon();
    UFUNCTION(BlueprintCallable, Category="Mobile Controls") void MobileAimPressed();
    UFUNCTION(BlueprintCallable, Category="Mobile Controls") void MobileAimReleased();
    UFUNCTION(BlueprintCallable, Category="Settings") void RefreshPlayerSettings();
    void UpdateWeaponStatus(const FText& Status);
protected:
    virtual void BeginPlay() override;
private:
    UPROPERTY() TObjectPtr<UUserWidget> HUDWidget;
};