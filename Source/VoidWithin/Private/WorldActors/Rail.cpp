// Fill out your copyright notice in the Description page of Project Settings.


#include "WorldActors/Rail.h"

#include "Components/SplineComponent.h"

// Sets default values
ARail::ARail()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	Root=CreateDefaultSubobject<USceneComponent>(FName("RootComponent"));
	SetRootComponent(Root);
	RailSpline=CreateDefaultSubobject<USplineComponent>(FName("RailSplineComponent"));
	RailSpline->SetupAttachment(GetRootComponent());
	this->Tags=TArray<FName>{FName("Rail")};
	
}

// Called when the game starts or when spawned
void ARail::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ARail::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	

}

