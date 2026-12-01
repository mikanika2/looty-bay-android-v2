#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LootyDamageNumber.generated.h"

class UTextRenderComponent;

UCLASS()
class LOOTYBAY_API ALootyDamageNumber : public AActor
{
    GENERATED_BODY()
public:
    ALootyDamageNumber();
    void SetDamageValue(float Damage);
protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
private:
    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UTextRenderComponent> TextComponent;
};