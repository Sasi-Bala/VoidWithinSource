// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/Bullets/SpinTip.h"

#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"

// Sets default values
ASpinTip::ASpinTip()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	SphereComponent=CreateDefaultSubobject<USphereComponent>(FName("SphereComponent"));
	SetRootComponent(SphereComponent);
	SphereComponent->SetSphereRadius(5.f);
	TipMesh=CreateDefaultSubobject<UStaticMeshComponent>(FName("staticMesh"));
	TipMesh->SetupAttachment(SphereComponent);
	TipMesh->FirstPersonPrimitiveType=EFirstPersonPrimitiveType::FirstPerson;
	
	ProjectileMovementComponent=CreateDefaultSubobject<UProjectileMovementComponent>(FName("ProjectileMovement"));
}

// Called when the game starts or when spawned
void ASpinTip::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ASpinTip::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

