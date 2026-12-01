#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "LootyPlayerCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;\nclass ULootySettingsSave;

UCLASS()
class LOOTYBAY_API ALootyPlayerCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    ALootyPlayerCharacter();

protected:
    virtual void BeginPlay() override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

    void MoveForward(float Value);
    void MoveRight(float Value);
    void Turn(float Value);
    void LookUp(float Value);
    void StartSprint();
    void StopSprint();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
    TObjectPtr<UCameraComponent> FollowCamera;\n\n    UPROPERTY()\n    TObjectPtr<ULootySettingsSave> PlayerSettings;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Movement")
    float WalkSpeed = 420.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Movement")
    float SprintSpeed = 650.0f;
};