// Fill out your copyright notice in the Description page of Project Settings.


#include "WorldActors/LoadUnLoad/LevelLoderBox.h"

#include "Components/BoxComponent.h"
#include "Engine/TriggerBox.h"

// Sets default values
ALevelLoderBox::ALevelLoderBox()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	TriggerBox=CreateDefaultSubobject<UBoxComponent>(FName("TriggerBoxComponent"));
	TriggerBox->OnComponentBeginOverlap.AddDynamic(this,&ALevelLoderBox::OnCheckPointReached);
}

// Called when the game starts or when spawned
void ALevelLoderBox::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ALevelLoderBox::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ALevelLoderBox::BPEOnCheckPointReached_Implementation()
{

	
}

