// Fill out your copyright notice in the Description page of Project Settings.


#include "WorldActors/TokenManager.h"

// Sets default values
ATokenManager* ATokenManager::Instance = nullptr;

ATokenManager::ATokenManager()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ATokenManager::BeginPlay()
{
	Super::BeginPlay();
	Instance=this;
}

// Called every frame
void ATokenManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

bool ATokenManager::GetBaseToken(float Cost)
{
	if (AvailableBaseTokenCount-Cost>=0)
	{
		AvailableBaseTokenCount=AvailableBaseTokenCount-Cost;
		return true;
	}
	else
	{
		return false;
	}
}

