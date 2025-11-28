// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/EnemyProjectileBase.h"

#include "NiagaraComponent.h"
#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"

// Sets default values
AEnemyProjectileBase::AEnemyProjectileBase()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	ProjectileMovementComponent= CreateDefaultSubobject<UProjectileMovementComponent>(FName("ProjectileMovementComponent"));
	
	BaseProjectileVFX=CreateDefaultSubobject<UNiagaraComponent>(FName("BaseProjectileVFX"));
	Root=CreateDefaultSubobject<USphereComponent>(FName("root"));
	SetRootComponent(Root);
	BaseProjectileVFX->SetupAttachment(Root);
	
	
	//BaseProjectileVFX = nullptr;

}

// Called when the game starts or when spawned
void AEnemyProjectileBase::BeginPlay()
{
	Super::BeginPlay();
		
}

// Called every frame
void AEnemyProjectileBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	

}

