// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/SteamCopter/AC_SteamCopter_ShootingManager.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Enemies/DeadHead/AC_DeadHeadShootComponent.h"
#include "Enemies/SteamCopter/SteamCopter.h"
#include "Enemies/SteamCopter/SteamCopterAnimInstance.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "VoidWithin/VoidWithinCharacter.h"
#include "WorldActors/TokenManager.h"

class AAIController;
// Sets default values for this component's properties
UAC_SteamCopter_ShootingManager::UAC_SteamCopter_ShootingManager()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

}


// Called when the game starts
void UAC_SteamCopter_ShootingManager::BeginPlay()
{
	Super::BeginPlay();
	if (Cast<ASteamCopter>(GetOwner()))
	{
		EnemyRef=Cast<ASteamCopter>(GetOwner());

		if (EnemyRef->GetMesh()->GetAnimInstance())
		{
			SteamCopterAnimRef=Cast<USteamCopterAnimInstance>(EnemyRef->GetMesh()->GetAnimInstance());

			
		}
		
	}


	
}


// Called every frame
void UAC_SteamCopter_ShootingManager::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
CheckForTokens();

}

void UAC_SteamCopter_ShootingManager::CheckForTokens()
{
	
	if (UGameplayStatics::GetPlayerCharacter(GetWorld(),0))
		PlayerRef=Cast<AVoidWithinCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(),0));
	if (!IsOnCoolDown)
	{
	ETraceTypeQuery TraceChannel=TraceTypeQuery1;
	FHitResult HitResult;
	AAIController* Controller=Cast<AAIController>(EnemyRef->GetController());
	UKismetSystemLibrary::LineTraceSingle(GetWorld(),EnemyRef->GetMesh()->GetSocketLocation(EyeSocketName),
		PlayerRef->GetActorLocation(),TraceChannel,false,TArray<AActor*>{},EDrawDebugTrace::None,HitResult,true);

		if (Controller&&Controller->GetBlackboardComponent())
	if ((!HitResult.IsValidBlockingHit())&&Controller->GetBlackboardComponent()->GetValueAsBool(FName("CanShoot")))
	{ 
	
		if (ATokenManager::Instance->GetBaseToken(TokenCostToShoot))
		{
			AvailableToken=TokenCostToShoot;
			
			this->Shoot();
			

		}	
		else
		{
			
				if (EnemyRef->bPlayerAtFront)
				{
					
					if ((GetWorld()->TimeSeconds-EnemyRef->GameTimeAtWhichPlayerSaw)>=TokenOverRideMaxTime)
					{
					
						this->Shoot();
						
					}
			
				}
			
		}
	}
}
}

void UAC_SteamCopter_ShootingManager::ResetCoolDownCallback()
{
	IsOnCoolDown=false;
}

void UAC_SteamCopter_ShootingManager::Shoot()
{
	if (!EnemyRef->LostRightWing&&!EnemyRef->LostLeftWing)
	{
	float RandomValue=FMath::RandRange(0.f,1.f);
	if (HeavyAttackProbabiliy<RandomValue)
	{
		ChosenMontage=BothArmLightFireMontage;
		LaunchLightAttack();
	}
	else
	{
		LaunchHeavyAttack();
	}
	}
	else
	{
		if (EnemyRef->LostRightWing)
		{
			ChosenMontage=LeftLostLightFireMontage;
			LaunchLightAttack();

		}
		else
		{
			ChosenMontage=RightLostLightFireMontage;
			LaunchLightAttack();

		}

		
	}
	
}

void UAC_SteamCopter_ShootingManager::LaunchLightAttack()
{
	IsOnCoolDown=true;
	EnemyRef->GetMesh()->GetAnimInstance()->Montage_Play(ChosenMontage);
	if (!ReturnTokenHandle.IsValid())
		GetWorld()->GetTimerManager().ClearTimer(ReturnTokenHandle);
		
	GetWorld()->GetTimerManager().SetTimer(ReturnTokenHandle,this,&UAC_SteamCopter_ShootingManager::ReturnTokenCallback,LightAttackTokenHoldTime,false);
	GetWorld()->GetTimerManager().SetTimer(ResetCoolDownHandle,this,&UAC_SteamCopter_ShootingManager::ResetCoolDownCallback,LightAttackCoolDownTime+UKismetMathLibrary::RandomFloatInRange(0,0.5));
}

void UAC_SteamCopter_ShootingManager::LaunchHeavyAttack()
{
	
	IsOnCoolDown=true;
	AAIController* Controller=Cast<AAIController>(EnemyRef->GetController());
	if (Controller&&Controller->GetBlackboardComponent())
	{
		Controller->GetBlackboardComponent()->SetValueAsBool(FName("CanMove"),false);
		EnemyRef->GetCharacterMovement()->StopMovementImmediately();
		
	float Duration=EnemyRef->GetMesh()->GetAnimInstance()->Montage_Play(HeavyFireMontage);
GetWorld()->GetTimerManager().SetTimer(UnsetLookAtHandle,this,&UAC_SteamCopter_ShootingManager::UnsetLookAt,Duration,false);

		Cast<USteamCopterAnimInstance>(EnemyRef->GetMesh()->GetAnimInstance())->TargetHeadAlpha=1;
		Cast<USteamCopterAnimInstance>(EnemyRef->GetMesh()->GetAnimInstance())->StartInterp();
	
	}
		if (!ReturnTokenHandle.IsValid())
    			GetWorld()->GetTimerManager().ClearTimer(ReturnTokenHandle);
	GetWorld()->GetTimerManager().SetTimer(ReturnTokenHandle,this,&UAC_SteamCopter_ShootingManager::ReturnTokenCallback,HeavyAttackTokenHoldTime,false);
	GetWorld()->GetTimerManager().SetTimer(ResetCoolDownHandle,this,&UAC_SteamCopter_ShootingManager::ResetCoolDownCallback,HeavyAttackCoolDownTime+UKismetMathLibrary::RandomFloatInRange(0,0.5));
	
}

void UAC_SteamCopter_ShootingManager::UnsetLookAt()
{
	if (UnsetLookAtHandle.IsValid())
	{
		GetWorld()->GetTimerManager().ClearTimer(UnsetLookAtHandle);
	}
	Cast<USteamCopterAnimInstance>(EnemyRef->GetMesh()->GetAnimInstance())->TargetHeadAlpha=0;
	Cast<USteamCopterAnimInstance>(EnemyRef->GetMesh()->GetAnimInstance())->StartInterp();
}

void UAC_SteamCopter_ShootingManager::ReturnTokenCallback()
{
	ATokenManager::Instance->AvailableBaseTokenCount+=AvailableToken;
	
	
}




