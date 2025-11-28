// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/Bullets/FireGunNBullet.h"

#include "NiagaraSystem.h"
#include "Components/BoxComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"


// Sets default values
AFireGunNBullet::AFireGunNBullet()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	BoxComponent->SetCollisionEnabled(ECollisionEnabled::Type::NoCollision);
	ProjectileMovementComponent->ProjectileGravityScale=0;

}
 void AFireGunNBullet::OnActivateFromPool()
{
	Super::OnActivateFromPool();
	BoxComponent->SetCollisionEnabled(ECollisionEnabled::Type::QueryAndPhysics);
	SetActorHiddenInGame(false);
	ProjectileMovementComponent->Activate();
	
}

 void AFireGunNBullet::OnDeactivateToPool()
{
	Super::OnDeactivateToPool();
	BoxComponent->SetCollisionEnabled(ECollisionEnabled::Type::NoCollision);
	SetActorHiddenInGame(true);
	ProjectileMovementComponent->Deactivate();
	
}
// Called when the game starts or when spawned
void AFireGunNBullet::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AFireGunNBullet::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

