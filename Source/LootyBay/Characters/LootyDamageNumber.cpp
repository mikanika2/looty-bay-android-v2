#include "LootyDamageNumber.h"
#include "Components/TextRenderComponent.h"
#include "TimerManager.h"

ALootyDamageNumber::ALootyDamageNumber()
{
    PrimaryActorTick.bCanEverTick = true;
    TextComponent = CreateDefaultSubobject<UTextRenderComponent>(TEXT("DamageText"));
    RootComponent = TextComponent;
    TextComponent->SetHorizontalAlignment(EHTA_Center);
    TextComponent->SetVerticalAlignment(EVRTA_TextCenter);
    TextComponent->SetWorldSize(42.0f);
    TextComponent->SetTextRenderColor(FColor(255, 205, 70));
    TextComponent->SetText(FText::FromString(TEXT("0")));
    TextComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}
void ALootyDamageNumber::SetDamageValue(float Damage)
{
    if (TextComponent) TextComponent->SetText(FText::AsNumber(FMath::RoundToInt(Damage)));
}
void ALootyDamageNumber::BeginPlay()
{
    Super::BeginPlay();
    FTimerHandle LifeTimer;
    GetWorldTimerManager().SetTimer(LifeTimer, this, &AActor::K2_DestroyActor, 0.9f, false);
}
void ALootyDamageNumber::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    AddActorWorldOffset(FVector(0.0f, 0.0f, 55.0f * DeltaSeconds));
}