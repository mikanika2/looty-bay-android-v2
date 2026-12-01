#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "TimerManager.h"
#include "LootyPlayerCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class ULootySettingsSave;
class UStaticMeshComponent;

USTRUCT(BlueprintType)
struct FWeaponRuntimeSlot
{
    GENERATED_BODY()
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) FText DisplayName;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) int32 MagazineSize = 12;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) int32 AmmoInMagazine = 12;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) int32 ReserveAmmo = 60;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) float Damage = 25.0f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) float FireInterval = 0.22f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) float Range = 12000.0f;
};

UCLASS()
class LOOTYBAY_API ALootyPlayerCharacter : public ACharacter
{
    GENERATED_BODY()
public:
    ALootyPlayerCharacter();
    UFUNCTION(BlueprintCallable, Category="Movement") void StartSprint();
    UFUNCTION(BlueprintCallable, Category="Movement") void StopSprint();
    UFUNCTION(BlueprintCallable, Category="Settings") void ReloadSettings();
    void StartFire();
    void StopFire();
    void ReloadWeapon();
    void SwitchWeapon();
    void SetAiming(bool bNewAiming);
    void StartCrouch();
    void StopCrouch();
    void StartAiming();
    void StopAiming();
    FText GetWeaponStatus() const;
protected:
    virtual void BeginPlay() override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    void MoveForward(float Value);
    void MoveRight(float Value);
    void Turn(float Value);
    void LookUp(float Value);
    void FireOnce();
    void FinishReload();
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera") TObjectPtr<USpringArmComponent> CameraBoom;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera") TObjectPtr<UCameraComponent> FollowCamera;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Visual") TArray<TObjectPtr<UStaticMeshComponent>> BlockoutBodyParts;
    UPROPERTY() TObjectPtr<ULootySettingsSave> PlayerSettings;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Movement") float WalkSpeed = 420.0f;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Movement") float SprintSpeed = 650.0f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat") TArray<FWeaponRuntimeSlot> WeaponSlots;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat") int32 CurrentWeaponIndex = 0;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat") bool bIsReloading = false;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat") bool bIsAiming = false;
private:
    FTimerHandle FireTimer;
    FTimerHandle ReloadTimer;
    float DefaultCameraFOV = 90.0f;
    void UpdateHUDWeaponStatus();
};