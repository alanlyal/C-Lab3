// Fill out your copyright notice in the Description page of Project Settings.

#include "LightMaterialController.h"
#include "Components/StaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Materials/MaterialInstanceDynamic.h"

// Sets default values
ALightMaterialController::ALightMaterialController()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
    PrimaryActorTick.bCanEverTick = true;

    // Create and assign the Static Mesh component
    MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
    RootComponent = MeshComponent;

    // Create and assign the Point Light component
    PointLightComponent = CreateDefaultSubobject<UPointLightComponent>(TEXT("PointLightComponent"));
    PointLightComponent->SetupAttachment(RootComponent);

}

// Called when the game starts or when spawned
void ALightMaterialController::BeginPlay()
{
	Super::BeginPlay();

    // Create a dynamic material instance from the Static Mesh's material
    if (MeshComponent)
    {
        MaterialInstance = MeshComponent->CreateDynamicMaterialInstance(0);
    }
	
}

// Called every frame
void ALightMaterialController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
    // Update the point light's intensity using a sine wave function for flickering
    float Time = GetWorld()->GetTimeSeconds();
    float Intensity = (FMath::Sin(Time * 2.0f) + 1.0f) * 3000.0f; // oscillates between 0 and 6000

    PointLightComponent->SetIntensity(Intensity);

    // Update the material's emissive color parameter to match the light's intensity
    if (MaterialInstance)
    {
        FLinearColor EmissiveColor = FLinearColor::LerpUsingHSV(FLinearColor::Black, FLinearColor::Yellow, Intensity / 6000.0f);
        MaterialInstance->SetVectorParameterValue(TEXT("EmissiveColorParam"), EmissiveColor);
    }

}

