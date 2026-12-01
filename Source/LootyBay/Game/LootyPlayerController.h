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

protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditDefaultsOnly, Category="UI")
    TSubclassOf<class UUserWidget> HUDWidgetClass;

private:
    UPROPERTY()
    TObjectPtr<UUserWidget> HUDWidget;
};