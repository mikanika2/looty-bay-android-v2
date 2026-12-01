#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "LootyPlayerController.generated.h"

UCLASS()
class LOOTYBAY_API ALootyPlayerController : public APlayerController
{
    GENERATED_BODY()

public:
    ALootyPlayerController();

    UFUNCTION(BlueprintCallable, Category="UI")
    void SetMenuOpen(bool bOpen);

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY()
    TObjectPtr<UUserWidget> HUDWidget;
};