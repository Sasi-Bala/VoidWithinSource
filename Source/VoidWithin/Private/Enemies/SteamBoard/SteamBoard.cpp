// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/SteamBoard/SteamBoard.h"

#include "Enemies/CommonActorComponents/AC_EnemyHealth.h"
#include "Enemies/CommonActorComponents/EnemyGeneralShootingManager.h"
#include "Enemies/SteamBoard/AC_SteamBoardDashComponent.h"
#include "Kismet/KismetSystemLibrary.h"


void ASteamBoard::BeginPlay()
{
	Super::BeginPlay();
	
}

ASteamBoard::ASteamBoard()
{
	DashComponent=CreateDefaultSubobject<UAC_SteamBoardDashComponent>(FName("DashComponent"));
	WrappingComponent=CreateDefaultSubobject<UMotionWarpingComponent>(FName("MotionWrappingComp"));

	ShootingManager=CreateDefaultSubobject<UEnemyGeneralShootingManager>(FName("ShootingManagerBoard"));
	EnemyHealthComponent->DeadDelegate.BindUObject(this,&ASteamBoard::ProcessDeath);
	EnemyHealthComponent->HitDelegate.BindUObject(this,&ASteamBoard::CallProcessDamage);
	
}

void ASteamBoard::DamageToEnemy(FDamageToEnemyInfo DamageToEnemyInfo)
{
	Super::DamageToEnemy(DamageToEnemyInfo);
	
	
	if (HeadHitBox==DamageToEnemyInfo.HitComponent)
	{

		EnemyHealthComponent->ReduceHealth(DamageToEnemyInfo.Amount*2);
	}
	else
	{
		EnemyHealthComponent->ReduceHealth(DamageToEnemyInfo.Amount);
	for (auto Element : ShakeBoardHitBoxes)
	{
		if (Element==DamageToEnemyInfo.HitComponent)
		{
		//	BreakTheBoard(6);
			BoardHealth-=DamageToEnemyInfo.Amount;
			break;
		}
		
	}
		
	}

	

	
	if (BoardHealth<= 10)
		{
			BreakTheBoard(6);
			
		}
	else if (BoardHealth<= 20)
		{
			BreakTheBoard(5);
		
		}

	else if (BoardHealth<= 30)
		{
			BreakTheBoard(4);
	
		}
	else if (BoardHealth<= 40)
		{
			BreakTheBoard(3);
			
		}
	else if (BoardHealth<= 60)
		{
			BreakTheBoard(2);
			
		}
	else if (BoardHealth<= 80)
		{
			BreakTheBoard(1);
			
		}


	else if (BoardHealth<= 90)
		{
			BreakTheBoard(0);
			
		}

		
		
	UpdateHud(EnemyHealthComponent->HealthComponentVars.CurrentHealth/EnemyHealthComponent->HealthComponentVars.MaxHealth);
	


	
}

void ASteamBoard::BreakTheBoard(int MaxBreakIndex)
{

	int Index=0;
	for (auto Element : BoardBoneNames)
	{

		BoardMesh->BreakConstraint(FVector::Zero(),FVector::ZeroVector,Element);
		BoardMesh->SetAllBodiesBelowSimulatePhysics(Element,true);
		BoardMesh->SetEnableGravityOnAllBodiesBelow(true,Element);
		if (Index>MaxBreakIndex)
		{
			break;
		}
			Index+=1;
	}
	
}

void ASteamBoard::ProcessDamage_Implementation(UPrimitiveComponent* HitComponent, FVector ImpactLocation)
{	
}



void ASteamBoard::EnableRotateToPlayer_Implementation()
{
}

