// Fill out your copyright notice in the Description page of Project


#include "Enemies/Public/EnemyBase.h"
#include "Enemies/CommonActorComponents/AC_EnemyHealth.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"


// Sets default values
AEnemyBase::AEnemyBase()
{

	
 	// Set this character to call Tick() every frame. You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	EnemyHealthComponent=CreateDefaultSubobject<UAC_EnemyHealth>("EnemyHealthComponent");
	
}

// Called when the game starts or when spawned
void AEnemyBase::BeginPlay()
{
	Super::BeginPlay();
	GetWorld()->GetTimerManager().SetTimer(CheckVisiblityHandle,this,&AEnemyBase::UpdateVisibility,UpdateVisibilityRate,true);
	HealthPercent=EnemyHealthComponent->HealthComponentVars.CurrentHealth/EnemyHealthComponent->HealthComponentVars.MaxHealth;
	UpdateHud(HealthPercent);
	GetCharacterMovement()->MaxWalkSpeed=LOSSpeed;
	
}

void AEnemyBase::UpdateVisibility()
{

		if (UGameplayStatics::GetPlayerCharacter(GetWorld(),0))
		{
    	PlayerCharacter=UGameplayStatics::GetPlayerCharacter(GetWorld(),0);
    	FVector DirectionToEnemy=(GetActorLocation()+EyeOffsetFromActorLocation)-(PlayerCharacter->GetActorLocation()+80.0);
    	DirectionToEnemy.Normalize();
    	
    	float dot=FVector::DotProduct(PlayerCharacter->GetActorForwardVector(),DirectionToEnemy);
    	if (dot>0.9)
    	{
    		
    		bPlayerAtFront=true;
    		if (SeeingPlayerForFirstTime)
    		{
    			SeeingPlayerForFirstTime=false;
    			GameTimeAtWhichPlayerSaw=GetWorld()->GetTimeSeconds();
    		}
    		
    	}
    	else
    	{
    		bPlayerAtFront=false;
    		SeeingPlayerForFirstTime=true;
    	}
		}
}

void AEnemyBase::Tick(float DeltaTime)
{

	Super::Tick(DeltaTime);
	

}

void AEnemyBase::UpdateHud_Implementation(float Alpha)
{
	
}

void AEnemyBase::BPDamageToEnemy(FDamageToEnemyInfo Info)
{

	DamageToEnemy(Info);
	
	
}


// Called to bind functionality to input
void AEnemyBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void AEnemyBase::CallJumpToTarget(FVector TargetLocation)
{
}



