// Fill out your copyright notice in the Description page of Project Settings.


#include "WorldActors/LoadUnLoad/LevelUnLoaderBox.h"

#include "Components/BoxComponent.h"

// Sets default values
ALevelUnLoaderBox::ALevelUnLoaderBox()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	TriggerBox=CreateDefaultSubobject<UBoxComponent>(FName("TriggerBoxComponent"));
	TriggerBox->OnComponentBeginOverlap.AddDynamic(this,&ALevelUnLoaderBox::OnCheckPointReached);


}

// Called when the game starts or when spawned
void ALevelUnLoaderBox::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ALevelUnLoaderBox::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ALevelUnLoaderBox::OnCheckPointReached(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	BPEOnCheckPointReached();
}

void ALevelUnLoaderBox::BPEOnCheckPointReached_Implementation()
{
}

