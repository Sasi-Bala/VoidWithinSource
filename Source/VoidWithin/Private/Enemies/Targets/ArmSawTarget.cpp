// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/Targets/ArmSawTarget.h"

#include "Enemies/CommonActorComponents/AC_EnemyHealth.h"


// Sets default values
AArmSawTarget::AArmSawTarget()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AArmSawTarget::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AArmSawTarget::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
void AArmSawTarget::DamageToEnemy(FDamageToEnemyInfo DamageToEnemyInfo)
{
	Super::DamageToEnemy(DamageToEnemyInfo);
	BP_Dead();
	
		EnemyHealthComponent->ReduceHealth(DamageToEnemyInfo.Amount);

	
	UpdateHud(EnemyHealthComponent->HealthComponentVars.CurrentHealth/EnemyHealthComponent->HealthComponentVars.MaxHealth);
	
}

void AArmSawTarget::Dead()
{
	Super::Dead();
	
}

void AArmSawTarget::BP_Dead_Implementation()
{

	
}


// Called to bind functionality to input
void AArmSawTarget::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

