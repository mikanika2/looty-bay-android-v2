#include "LootyPlayerCharacter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/DamageType.h"
#include "Components/InputComponent.h"
#include "Math/RotationMatrix.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"
#include "Engine/World.h"
#include "UI/LootySettingsSave.h"
#include "Game/LootyPlayerController.h"

ALootyPlayerCharacter::ALootyPlayerCharacter()
{
    PrimaryActorTick.bCanEverTick = false;
    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = true;
    bUseControllerRotationRoll = false;
    GetCharacterMovement()->bOrientRotationToMovement = false;
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
    GetCharacterMovement()->GetNavAgentPropertiesRef().bCanCrouch = true;

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 340.0f;
    CameraBoom->bUsePawnControlRotation = true;
    CameraBoom->SetRelativeLocation(FVector(0.0f, 0.0f, 65.0f));

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;
    FollowCamera->FieldOfView = 90.0f;

    FWeaponRuntimeSlot Pistol;
    Pistol.DisplayName = FText::FromString(TEXT("ПИСТОЛЕТ"));
    Pistol.MagazineSize = 12; Pistol.AmmoInMagazine = 12; Pistol.ReserveAmmo = 60;
    Pistol.Damage = 25.0f; Pistol.FireInterval = 0.28f; Pistol.Range = 12000.0f;
    WeaponSlots.Add(Pistol);

    FWeaponRuntimeSlot SMG;
    SMG.DisplayName = FText::FromString(TEXT("ПИСТОЛЕТ-ПУЛЕМЁТ"));
    SMG.MagazineSize = 30; SMG.AmmoInMagazine = 30; SMG.ReserveAmmo = 120;
    SMG.Damage = 12.0f; SMG.FireInterval = 0.09f; SMG.Range = 10000.0f;
    WeaponSlots.Add(SMG);

    FWeaponRuntimeSlot Shotgun;
    Shotgun.DisplayName = FText::FromString(TEXT("ДРОБОВИК"));
    Shotgun.MagazineSize = 6; Shotgun.AmmoInMagazine = 6; Shotgun.ReserveAmmo = 36;
    Shotgun.Damage = 70.0f; Shotgun.FireInterval = 0.85f; Shotgun.Range = 4500.0f;
    WeaponSlots.Add(Shotgun);
}

void ALootyPlayerCharacter::BeginPlay()
{
    Super::BeginPlay();
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
    DefaultCameraFOV = FollowCamera ? FollowCamera->FieldOfView : 90.0f;
    ReloadSettings();
    if (PlayerSettings) PlayerSettings->Apply();
    UpdateHUDWeaponStatus();
}

void ALootyPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    check(PlayerInputComponent);
    PlayerInputComponent->BindAxis("MoveForward", this, &ALootyPlayerCharacter::MoveForward);
    PlayerInputComponent->BindAxis("MoveRight", this, &ALootyPlayerCharacter::MoveRight);
    PlayerInputComponent->BindAxis("Turn", this, &ALootyPlayerCharacter::Turn);
    PlayerInputComponent->BindAxis("LookUp", this, &ALootyPlayerCharacter::LookUp);
    PlayerInputComponent->BindAction("Sprint", IE_Pressed, this, &ALootyPlayerCharacter::StartSprint);
    PlayerInputComponent->BindAction("Sprint", IE_Released, this, &ALootyPlayerCharacter::StopSprint);
    PlayerInputComponent->BindAction("Jump", IE_Pressed, this, &ACharacter::Jump);
    PlayerInputComponent->BindAction("Jump", IE_Released, this, &ACharacter::StopJumping);
    PlayerInputComponent->BindAction("Crouch", IE_Pressed, this, &ACharacter::Crouch);
    PlayerInputComponent->BindAction("Crouch", IE_Released, this, &ACharacter::UnCrouch);
    PlayerInputComponent->BindAction("Fire", IE_Pressed, this, &ALootyPlayerCharacter::StartFire);
    PlayerInputComponent->BindAction("Fire", IE_Released, this, &ALootyPlayerCharacter::StopFire);
    PlayerInputComponent->BindAction("Reload", IE_Pressed, this, &ALootyPlayerCharacter::ReloadWeapon);
    PlayerInputComponent->BindAction("NextWeapon", IE_Pressed, this, &ALootyPlayerCharacter::SwitchWeapon);
    PlayerInputComponent->BindAction("Aim", IE_Pressed, this, &ALootyPlayerCharacter::SetAiming, true);
    PlayerInputComponent->BindAction("Aim", IE_Released, this, &ALootyPlayerCharacter::SetAiming, false);
}

void ALootyPlayerCharacter::MoveForward(float Value)
{
    if (!Controller || FMath::IsNearlyZero(Value)) return;
    const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
    AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X), Value);
}
void ALootyPlayerCharacter::MoveRight(float Value)
{
    if (!Controller || FMath::IsNearlyZero(Value)) return;
    const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
    AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y), Value);
}
void ALootyPlayerCharacter::Turn(float Value)
{
    const float Sensitivity = PlayerSettings ? PlayerSettings->LookSensitivity : 1.0f;
    AddControllerYawInput(Value * Sensitivity);
}
void ALootyPlayerCharacter::LookUp(float Value)
{
    const float Sensitivity = PlayerSettings ? PlayerSettings->LookSensitivity : 1.0f;
    const float Invert = (PlayerSettings && PlayerSettings->bInvertLook) ? -1.0f : 1.0f;
    AddControllerPitchInput(Value * Sensitivity * Invert);
}
void ALootyPlayerCharacter::StartSprint() { GetCharacterMovement()->MaxWalkSpeed = SprintSpeed; }
void ALootyPlayerCharacter::StopSprint() { GetCharacterMovement()->MaxWalkSpeed = WalkSpeed; }
void ALootyPlayerCharacter::ReloadSettings() { PlayerSettings = ULootySettingsSave::LoadOrCreate(); }

void ALootyPlayerCharacter::StartFire()
{
    if (bIsReloading || WeaponSlots.IsEmpty()) return;
    FireOnce();
    if (WeaponSlots.IsValidIndex(CurrentWeaponIndex))
        GetWorldTimerManager().SetTimer(FireTimer, this, &ALootyPlayerCharacter::FireOnce,
            WeaponSlots[CurrentWeaponIndex].FireInterval, true);
}
void ALootyPlayerCharacter::StopFire() { GetWorldTimerManager().ClearTimer(FireTimer); }

void ALootyPlayerCharacter::FireOnce()
{
    if (bIsReloading || !WeaponSlots.IsValidIndex(CurrentWeaponIndex)) return;
    FWeaponRuntimeSlot& Weapon = WeaponSlots[CurrentWeaponIndex];
    if (Weapon.AmmoInMagazine <= 0) { StopFire(); UpdateHUDWeaponStatus(); return; }
    --Weapon.AmmoInMagazine;

    if (FollowCamera && GetWorld())
    {
        const FVector Start = FollowCamera->GetComponentLocation();
        const FVector End = Start + FollowCamera->GetForwardVector() * Weapon.Range;
        FHitResult Hit;
        FCollisionQueryParams Params(SCENE_QUERY_STAT(LootyWeaponTrace), true, this);
        Params.AddIgnoredActor(this);
        if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params))
        {
            UGameplayStatics::ApplyPointDamage(Hit.GetActor(), Weapon.Damage,
                (End - Start).GetSafeNormal(), Hit, Controller, this, UDamageType::StaticClass());
        }
    }
    UpdateHUDWeaponStatus();
}

void ALootyPlayerCharacter::ReloadWeapon()
{
    if (bIsReloading || !WeaponSlots.IsValidIndex(CurrentWeaponIndex)) return;
    const FWeaponRuntimeSlot& Weapon = WeaponSlots[CurrentWeaponIndex];
    if (Weapon.AmmoInMagazine >= Weapon.MagazineSize || Weapon.ReserveAmmo <= 0) return;
    StopFire();
    bIsReloading = true;
    UpdateHUDWeaponStatus();
    GetWorldTimerManager().SetTimer(ReloadTimer, this, &ALootyPlayerCharacter::FinishReload, 1.35f, false);
}
void ALootyPlayerCharacter::FinishReload()
{
    if (!WeaponSlots.IsValidIndex(CurrentWeaponIndex)) { bIsReloading = false; return; }
    FWeaponRuntimeSlot& Weapon = WeaponSlots[CurrentWeaponIndex];
    const int32 Loaded = FMath::Min(Weapon.MagazineSize - Weapon.AmmoInMagazine, Weapon.ReserveAmmo);
    Weapon.AmmoInMagazine += Loaded;
    Weapon.ReserveAmmo -= Loaded;
    bIsReloading = false;
    UpdateHUDWeaponStatus();
}
void ALootyPlayerCharacter::SwitchWeapon()
{
    if (WeaponSlots.Num() < 2) return;
    StopFire();
    bIsReloading = false;
    GetWorldTimerManager().ClearTimer(ReloadTimer);
    CurrentWeaponIndex = (CurrentWeaponIndex + 1) % WeaponSlots.Num();
    UpdateHUDWeaponStatus();
}
void ALootyPlayerCharacter::SetAiming(bool bNewAiming)
{
    bIsAiming = bNewAiming;
    if (FollowCamera) FollowCamera->SetFieldOfView(bIsAiming ? 62.0f : DefaultCameraFOV);
}
FText ALootyPlayerCharacter::GetWeaponStatus() const
{
    if (!WeaponSlots.IsValidIndex(CurrentWeaponIndex)) return FText::FromString(TEXT("ОРУЖИЕ: —"));
    const FWeaponRuntimeSlot& Weapon = WeaponSlots[CurrentWeaponIndex];
    const FString ReloadText = bIsReloading ? TEXT("  |  ПЕРЕЗАРЯДКА") : TEXT("");
    return FText::FromString(FString::Printf(TEXT("%s   %d / %d%s"),
        *Weapon.DisplayName.ToString(), Weapon.AmmoInMagazine, Weapon.ReserveAmmo, *ReloadText));
}
void ALootyPlayerCharacter::UpdateHUDWeaponStatus()
{
    if (ALootyPlayerController* PC = Cast<ALootyPlayerController>(Controller))
        PC->UpdateWeaponStatus(GetWeaponStatus());
}
