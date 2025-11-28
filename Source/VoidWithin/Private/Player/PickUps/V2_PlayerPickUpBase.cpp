// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/PickUps/V2_PlayerPickUpBase.h"

// Sets default values
AV2_PlayerPickUpBase::AV2_PlayerPickUpBase()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AV2_PlayerPickUpBase::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AV2_PlayerPickUpBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AV2_PlayerPickUpBase::DisablePickUp_Implementation()
{
	
}

void AV2_PlayerPickUpBase::EnablePickUp_Implementation()
{
}

