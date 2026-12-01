#include "LootyPlayerCharacter.h"
#include "LootyDamageNumber.h"
#include "Camera/CameraComponent.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "Materials/MaterialInterface.h"
#include "Materials/MaterialInstanceDynamic.h"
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

    // Temporary low-poly body assembled from engine primitives until licensed character meshes are imported.
    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    static UMaterialInterface* BodyBaseMaterial = LoadObject<UMaterialInterface>(
        nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));

    auto AddBodyPart = [this](const FName& Name, bool bSphere,
        const FVector& Location, const FVector& Scale, const FLinearColor& Color)
    {
        UStaticMeshComponent* Part = CreateDefaultSubobject<UStaticMeshComponent>(Name);
        Part->SetupAttachment(RootComponent);
        if (bSphere && SphereMesh.Succeeded()) Part->SetStaticMesh(SphereMesh.Object);
        else if (CubeMesh.Succeeded()) Part->SetStaticMesh(CubeMesh.Object);
        Part->SetRelativeLocation(Location);
        Part->SetRelativeScale3D(Scale);
        Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        if (BodyBaseMaterial)
        {
            UMaterialInstanceDynamic* Mat = UMaterialInstanceDynamic::Create(BodyBaseMaterial, this);
            if (Mat)
            {
                Mat->SetVectorParameterValue(TEXT("Color"), Color);
                Part->SetMaterial(0, Mat);
            }
        }
        BlockoutBodyParts.Add(Part);
    };

    const FLinearColor Jacket(0.055f, 0.18f, 0.28f, 1.0f);
    const FLinearColor Pants(0.035f, 0.045f, 0.06f, 1.0f);
    const FLinearColor Skin(0.72f, 0.48f, 0.32f, 1.0f);
    AddBodyPart(TEXT("Body_Torso"), false, FVector(0, 0, 0), FVector(0.48f, 0.32f, 0.72f), Jacket);
    AddBodyPart(TEXT("Body_Head"), true, FVector(0, 0, 66), FVector(0.38f, 0.38f, 0.42f), Skin);
    AddBodyPart(TEXT("Body_LeftArm"), false, FVector(0, -37, 2), FVector(0.19f, 0.19f, 0.62f), Jacket);
    AddBodyPart(TEXT("Body_RightArm"), false, FVector(0, 37, 2), FVector(0.19f, 0.19f, 0.62f), Jacket);
    AddBodyPart(TEXT("Body_LeftLeg"), false, FVector(0, -17, -55), FVector(0.22f, 0.22f, 0.72f), Pants);
    AddBodyPart(TEXT("Body_RightLeg"), false, FVector(0, 17, -55), FVector(0.22f, 0.22f, 0.72f), Pants);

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
    PlayerInputComponent->BindAction("Crouch", IE_Pressed, this, &ALootyPlayerCharacter::StartCrouch);
    PlayerInputComponent->BindAction("Crouch", IE_Released, this, &ALootyPlayerCharacter::StopCrouch);
    PlayerInputComponent->BindAction("Fire", IE_Pressed, this, &ALootyPlayerCharacter::StartFire);
    PlayerInputComponent->BindAction("Fire", IE_Released, this, &ALootyPlayerCharacter::StopFire);
    PlayerInputComponent->BindAction("Reload", IE_Pressed, this, &ALootyPlayerCharacter::ReloadWeapon);
    PlayerInputComponent->BindAction("NextWeapon", IE_Pressed, this, &ALootyPlayerCharacter::SwitchWeapon);
    PlayerInputComponent->BindAction("Aim", IE_Pressed, this, &ALootyPlayerCharacter::StartAiming);
    PlayerInputComponent->BindAction("Aim", IE_Released, this, &ALootyPlayerCharacter::StopAiming);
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
            if (PlayerSettings && PlayerSettings->bShowDamageNumbers)
            {
                const FVector TextLocation = Hit.ImpactPoint + FVector(0.0f, 0.0f, 28.0f);
                if (ALootyDamageNumber* Number = GetWorld()->SpawnActor<ALootyDamageNumber>(
                    ALootyDamageNumber::StaticClass(), TextLocation, FRotator(0.0f, 0.0f, 0.0f)))
                {
                    Number->SetDamageValue(Weapon.Damage);
                }
            }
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
void ALootyPlayerCharacter::StartCrouch() { Crouch(); }
void ALootyPlayerCharacter::StopCrouch() { UnCrouch(); }
void ALootyPlayerCharacter::StartAiming() { SetAiming(true); }
void ALootyPlayerCharacter::StopAiming() { SetAiming(false); }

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
