#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "LootyBayGameMode.generated.h"

UCLASS()
class LOOTYBAY_API ALootyBayGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    ALootyBayGameMode();

protected:
    virtual void BeginPlay() override;
};