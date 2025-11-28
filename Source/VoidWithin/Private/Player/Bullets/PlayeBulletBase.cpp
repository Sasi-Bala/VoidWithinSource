	// Fill out your co	pyright notice in the Description page of Project Settings.


#include "Player/Bullets/PlayeBulletBase.h"

#include "Components/BoxComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"

	// Sets default values
APlayeBulletBase::APlayeBulletBase()
{


	PrimaryActorTick.bCanEverTick = true;
	BoxComponent=CreateDefaultSubobject<UBoxComponent>(FName("Box Component"));
	SetRootComponent(BoxComponent);
	ProjectileMovementComponent=CreateDefaultSubobject<UProjectileMovementComponent>(FName("ProjectileMovementComponent"));
	ProjectileMovementComponent->SetActive(false);
	SetActorHiddenInGame(true);
}

// Called when the game starts or when spawned
void APlayeBulletBase::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void APlayeBulletBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

	void APlayeBulletBase::OnActivateFromPool()
	{
	BPE_ActivateFromPool();
	bCurrentlyActive=true;
	}

	void APlayeBulletBase::OnDeactivateToPool()
	{
	BPE_DeactivatToPool();
	bCurrentlyActive=false;
	}

	


	void APlayeBulletBase::BPE_DeactivatToPool_Implementation()
	{
	}

	void APlayeBulletBase::BPE_ActivateFromPool_Implementation()
	{
	}

