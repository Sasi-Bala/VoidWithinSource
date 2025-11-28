// Fill out your copyright notice in the Description page of Project Settings.


#include "WorldActors/VS/VS_EnemyLoader.h"

#include "Components/BoxComponent.h"

// Sets default values
AVS_EnemyLoader::AVS_EnemyLoader()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
RootSceneComponent=CreateDefaultSubobject<USceneComponent>(FName("RootSceneComponent"));
	SetRootComponent(RootSceneComponent);
	BoxComponent=CreateDefaultSubobject<UBoxComponent>(FName("LoaderBox"));
	BoxComponent->SetupAttachment(RootSceneComponent);
}

// Called when the game starts or when spawned
void AVS_EnemyLoader::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AVS_EnemyLoader::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

