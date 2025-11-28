// Fill out your copyright notice in the Description page of Project Settings.


#include "WorldActors/CheckPoints/CheckPoint_Base.h"

#include "Components/CapsuleComponent.h"

// Sets default values
ACheckPoint_Base::ACheckPoint_Base()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	RootSceneComponent=CreateDefaultSubobject<USceneComponent>(FName("RootSceneComponent"));
	SetRootComponent(RootSceneComponent);
	
	PlayerTransform=CreateDefaultSubobject<UCapsuleComponent>(FName("PlayerTransform"));
	PlayerTransform->SetCollisionEnabled(ECollisionEnabled::Type::NoCollision);
	PlayerTransform->SetupAttachment(RootComponent);
}

// Called when the game starts or when spawned
void ACheckPoint_Base::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ACheckPoint_Base::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ACheckPoint_Base::OnCheckPointReached_Implementation()
{
	
}

