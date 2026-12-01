#include "LootyBayGameMode.h"
#include "Characters/LootyPlayerCharacter.h"
#include "Characters/LootyTrainingTarget.h"
#include "LootyPlayerController.h"
#include "Engine/World.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/StaticMesh.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInterface.h"
#include "Engine/DirectionalLight.h"
#include "Components/DirectionalLightComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
    void SpawnBlockoutMesh(UWorld* World, UStaticMesh* Cube, const FVector& Location,
        const FVector& Scale, const FLinearColor& Color, const TCHAR* DebugName)
    {
        if (!World || !Cube) return;

        AStaticMeshActor* Block = World->SpawnActor<AStaticMeshActor>(
            AStaticMeshActor::StaticClass(), Location, FRotator::ZeroRotator);
        if (!Block) return;

        Block->SetActorScale3D(Scale);
        UStaticMeshComponent* Mesh = Block->GetStaticMeshComponent();
        Mesh->SetStaticMesh(Cube);
        Mesh->SetCollisionProfileName(TEXT("BlockAll"));

        static UMaterialInterface* BaseMaterial = LoadObject<UMaterialInterface>(
            nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
        if (BaseMaterial)
        {
            UMaterialInstanceDynamic* Material = UMaterialInstanceDynamic::Create(BaseMaterial, Block);
            if (Material)
            {
                Material->SetVectorParameterValue(TEXT("Color"), Color);
                Mesh->SetMaterial(0, Material);
            }
        }
    }
}

ALootyBayGameMode::ALootyBayGameMode()
{
    DefaultPawnClass = ALootyPlayerCharacter::StaticClass();
    PlayerControllerClass = ALootyPlayerController::StaticClass();
}

void ALootyBayGameMode::BeginPlay()
{
    Super::BeginPlay();

    UWorld* World = GetWorld();
    if (!World) return;

    UStaticMesh* Cube = LoadObject<UStaticMesh>(
        nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (!Cube) return;

    // Runtime greybox blockout: a small street intersection with walkable cover.
    const FLinearColor Asphalt(0.055f, 0.065f, 0.075f, 1.0f);
    const FLinearColor Concrete(0.24f, 0.25f, 0.26f, 1.0f);
    const FLinearColor BuildingA(0.19f, 0.22f, 0.25f, 1.0f);
    const FLinearColor BuildingB(0.28f, 0.25f, 0.21f, 1.0f);
    const FLinearColor Cover(0.12f, 0.14f, 0.16f, 1.0f);

    SpawnBlockoutMesh(World, Cube, FVector(0, 0, -106), FVector(70, 70, 0.2f), Asphalt, TEXT("Blockout_Ground"));
    SpawnBlockoutMesh(World, Cube, FVector(0, 0, -94), FVector(70, 3.2f, 0.025f), Concrete, TEXT("Main_Road"));
    SpawnBlockoutMesh(World, Cube, FVector(0, 0, -94), FVector(3.2f, 70, 0.025f), Concrete, TEXT("Cross_Road"));

    // Buildings frame the street and leave the central area open for movement.
    SpawnBlockoutMesh(World, Cube, FVector(-1900, -1450, 229), FVector(8, 8, 6.5f), BuildingA, TEXT("Blockout_Building_01"));
    SpawnBlockoutMesh(World, Cube, FVector(1650, -1750, 379), FVector(9, 7, 9.5f), BuildingB, TEXT("Blockout_Building_02"));
    SpawnBlockoutMesh(World, Cube, FVector(-1850, 1650, 329), FVector(8, 9, 8.5f), BuildingB, TEXT("Blockout_Building_03"));
    SpawnBlockoutMesh(World, Cube, FVector(1900, 1600, 179), FVector(7, 8, 5.5f), BuildingA, TEXT("Blockout_Building_04"));
    SpawnBlockoutMesh(World, Cube, FVector(-650, -2350, 129), FVector(5, 5, 4.5f), BuildingB, TEXT("Blockout_Building_05"));
    SpawnBlockoutMesh(World, Cube, FVector(750, 2450, 229), FVector(6, 5, 6.5f), BuildingA, TEXT("Blockout_Building_06"));

    // Waist-high cover props for basic movement tests.
    SpawnBlockoutMesh(World, Cube, FVector(-420, -180, -46), FVector(1.8f, 0.8f, 1.0f), Cover, TEXT("Cover_Crate_01"));
    SpawnBlockoutMesh(World, Cube, FVector(430, 250, -46), FVector(1.6f, 1.0f, 1.0f), Cover, TEXT("Cover_Crate_02"));
    SpawnBlockoutMesh(World, Cube, FVector(150, -620, -46), FVector(1.2f, 1.2f, 1.0f), Cover, TEXT("Cover_Crate_03"));


    // Shooting-range targets with health; hitscan weapons can destroy them.
    const FVector TargetLocations[] = {
        FVector(900.0f, 900.0f, -20.0f),
        FVector(1350.0f, 900.0f, -20.0f),
        FVector(1800.0f, 900.0f, -20.0f)
    };
    for (const FVector& TargetLocation : TargetLocations)
    {
        World->SpawnActor<ALootyTrainingTarget>(
            ALootyTrainingTarget::StaticClass(), TargetLocation, FRotator::ZeroRotator);
    }

    // Basic sun light so the greybox is visible in a new empty project.
    ADirectionalLight* Sun = World->SpawnActor<ADirectionalLight>(
        ADirectionalLight::StaticClass(), FVector::ZeroVector, FRotator(-45.0f, -35.0f, 0.0f));
    if (Sun)
    {
        Sun->GetLightComponent()->SetIntensity(100000.0f);
        Sun->GetLightComponent()->SetLightColor(FLinearColor(1.0f, 0.91f, 0.78f));
    }
}