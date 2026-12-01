#include "LootyPlayerCharacter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "Components/InputComponent.h"
#include "Math/RotationMatrix.h"
#include "UI/LootySettingsSave.h"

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
}

void ALootyPlayerCharacter::BeginPlay()
{
    Super::BeginPlay();
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;

    ReloadSettings();
    if (PlayerSettings) PlayerSettings->Apply();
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
    const float InvertMultiplier = (PlayerSettings && PlayerSettings->bInvertLook) ? -1.0f : 1.0f;
    AddControllerPitchInput(Value * Sensitivity * InvertMultiplier);
}

void ALootyPlayerCharacter::StartSprint()
{
    GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
}

void ALootyPlayerCharacter::StopSprint()
{
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}

void ALootyPlayerCharacter::ReloadSettings()
{
    PlayerSettings = ULootySettingsSave::LoadOrCreate();
}
