#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "LootyPlayerCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class ULootySettingsSave;

UCLASS()
class LOOTYBAY_API ALootyPlayerCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    ALootyPlayerCharacter();

    UFUNCTION(BlueprintCallable, Category="Movement")
    void StartSprint();

    UFUNCTION(BlueprintCallable, Category="Movement")
    void StopSprint();

    UFUNCTION(BlueprintCallable, Category="Settings")
    void ReloadSettings();

protected:
    virtual void BeginPlay() override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

    void MoveForward(float Value);
    void MoveRight(float Value);
    void Turn(float Value);
    void LookUp(float Value);

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
    TObjectPtr<UCameraComponent> FollowCamera;

    UPROPERTY()
    TObjectPtr<ULootySettingsSave> PlayerSettings;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Movement")
    float WalkSpeed = 420.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Movement")
    float SprintSpeed = 650.0f;
};