// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/Bullets/FireGunSBullet.h"

#include "Components/BoxComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"

void AFireGunSBullet::OnActivateFromPool()
{
	Super::OnActivateFromPool();
	BoxComponent->SetCollisionEnabled(ECollisionEnabled::Type::QueryAndPhysics);
	SetActorHiddenInGame(false);
	ProjectileMovementComponent->Activate();
}

void AFireGunSBullet::OnDeactivateToPool()
{
	Super::OnDeactivateToPool();
	BoxComponent->SetCollisionEnabled(ECollisionEnabled::Type::NoCollision);
	SetActorHiddenInGame(true);
	ProjectileMovementComponent->Deactivate();
}
