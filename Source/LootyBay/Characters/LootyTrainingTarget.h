#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Engine/DamageEvents.h"
#include "LootyTrainingTarget.generated.h"

class UStaticMeshComponent;

UCLASS()
class LOOTYBAY_API ALootyTrainingTarget : public AActor
{
    GENERATED_BODY()
public:
    ALootyTrainingTarget();
    virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,
        AController* EventInstigator, AActor* DamageCauser) override;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Target")
    TObjectPtr<UStaticMeshComponent> Mesh;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Target")
    float MaxHealth = 100.0f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Target")
    float Health = 100.0f;
};