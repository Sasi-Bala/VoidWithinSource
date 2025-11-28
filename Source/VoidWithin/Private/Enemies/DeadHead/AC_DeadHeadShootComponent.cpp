	// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/DeadHead/AC_DeadHeadShootComponent.h"

#include "AIController.h"
#include "FrameTypes.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Components/SphereComponent.h"
#include "Enemies/EnemyProjectileBase.h"
#include "Enemies/DeadHead/DeadHead.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "WorldActors/ObjectPooler.h"
#include "WorldActors/TokenManager.h"
#include"Enemies/DeadHead/DeadHeadProjectile.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Player/PlayerActorComponents/AC_PlayerHealthComponent.h"
#include "VoidWithin/VoidWithinCharacter.h"

	// Sets default values for this component's properties
UAC_DeadHeadShootComponent::UAC_DeadHeadShootComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UAC_DeadHeadShootComponent::BeginPlay()
{
	Super::BeginPlay();
	if (Cast<ADeadHead>(GetOwner()))
	{
		EnemyRef=Cast<ADeadHead>(GetOwner());

		if (EnemyRef->GetMesh()->GetAnimInstance())
		{
			DeadHeadAnimInstance=Cast<UDeadHeadAnimInstance>(EnemyRef->GetMesh()->GetAnimInstance());
		
		}
		
	}


	
}


void UAC_DeadHeadShootComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
CheckForTokens();
	
}



void UAC_DeadHeadShootComponent::CheckForTokens()
{
	
	
	if (CanShootAtPlayer)
	{
	if (UGameplayStatics::GetPlayerCharacter(GetWorld(),0))
		PlayerRef=Cast<AVoidWithinCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(),0));
	
	ETraceTypeQuery TraceChannel=TraceTypeQuery1;
	FHitResult Hit;

	AAIController* Controller=Cast<AAIController>(EnemyRef->GetController());
	if (!IsOnCoolDown&&!Hit.IsValidBlockingHit()&&Controller->GetBlackboardComponent()->GetValueAsBool(FName("CanShoot")))
	{ 
	
		if (ATokenManager::Instance->GetBaseToken(TokenCostToShoot))
		{
			
			AvailableToken=TokenCostToShoot;
			
			//this->PlayShootAnim();
			this->ShootAtPlayer();
			if (!ReturnTokenHandle.IsValid())
			GetWorld()->GetTimerManager().SetTimer(ReturnTokenHandle,this,&UAC_DeadHeadShootComponent::ReturnTokenCallback,TokenHoldTime,false);
			GetWorld()->GetTimerManager().SetTimer(ResetCoolDownHandle,this,&UAC_DeadHeadShootComponent::ResetCoolDownCallback,CoolDownTime+UKismetMathLibrary::RandomFloatInRange(0,0.1));

		}
		else
		{
			
			if (EnemyRef->bPlayerAtFront)
				{
				
				
					if ((GetWorld()->TimeSeconds-EnemyRef->GameTimeAtWhichPlayerSaw)>=TokenOverRideMaxTime)
					{
					
					
						//this->PlayShootAnim();
						this->ShootAtPlayer();
						if (ResetCoolDownHandle.IsValid())
							GetWorld()->GetTimerManager().ClearTimer(ResetCoolDownHandle);
						
						GetWorld()->GetTimerManager().SetTimer(ResetCoolDownHandle,this,&UAC_DeadHeadShootComponent::ResetCoolDownCallback,CoolDownTime+UKismetMathLibrary::RandomFloatInRange(0,0.1));
					}
			
				}
			}
		
		}
	}
}


void UAC_DeadHeadShootComponent::ShootAtPlayer()
{
	IsOnCoolDown=true;
	PlayShootAnim();
	if (EnemyRef)
	{
		

		FVector	StartLoc=EnemyRef->GetMesh()->GetSocketLocation(ProjectileLaunchSocketName);
		FVector Direction=PlayerRef->GetActorLocation()-StartLoc;
		Direction.Normalize();
		FVector LaunchVelocity=ProjectileSpeed*Direction;
		float TimeToTarget=UKismetMathLibrary::Lerp(0.1f,1.f,(PlayerRef->GetActorLocation()-StartLoc).Length()/1500);
		TimeToTarget=UKismetMathLibrary::Clamp(TimeToTarget,0.1,1);

		UGameplayStatics::SuggestProjectileVelocity_CustomArc(GetWorld(),LaunchVelocity,StartLoc,CalculateTargetLocation(),-4900,0.8);

		BulletRef= Cast<ADeadHeadProjectile>(AObjectPooler::GetInstance()->GetFromPool(ProjectileBP));
	BulletRef->OwningEnemy=EnemyRef;
		
		BulletRef->SetActorLocation(StartLoc);

		BulletRef->ProjectileMovementComponent->MaxSpeed=LaunchVelocity.Length();

		BulletRef->ProjectileMovementComponent->Velocity=LaunchVelocity;
		
			BulletRef->BaseDamage=ProjectileDamageValue;
		

	}
	GetWorld()->GetTimerManager().SetTimer(FollowUpHandle,this,&UAC_DeadHeadShootComponent::LaunchFollowUpProjectile,FollowUpTime,false);
	
}

void UAC_DeadHeadShootComponent::LaunchFollowUpProjectile()
{
	PlayShootAnim();
	if (EnemyRef)
	{
		

		FVector	StartLoc=EnemyRef->GetMesh()->GetSocketLocation(ProjectileLaunchSocketName);
		FVector Direction=PlayerRef->GetActorLocation()-StartLoc;
		Direction.Normalize();
		FVector LaunchVelocity=ProjectileSpeed*Direction;
		float TimeToTarget=UKismetMathLibrary::Lerp(0.1f,1.f,(PlayerRef->GetActorLocation()-StartLoc).Length()/1500);
		TimeToTarget=UKismetMathLibrary::Clamp(TimeToTarget,0.1,1);
		UGameplayStatics::SuggestProjectileVelocity_CustomArc(GetWorld(),LaunchVelocity,StartLoc,CalculateTargetLocation(),-4900,0.9);

		
		BulletRef= Cast<ADeadHeadProjectile>(AObjectPooler::GetInstance()->GetFromPool(ProjectileBP));
		BulletRef->OwningEnemy=EnemyRef;

		
		BulletRef->SetActorLocation(StartLoc);

		BulletRef->ProjectileMovementComponent->MaxSpeed=LaunchVelocity.Length();

		BulletRef->ProjectileMovementComponent->Velocity=LaunchVelocity;
		
		BulletRef->BaseDamage=ProjectileDamageValue;
		

	}

	
}




void UAC_DeadHeadShootComponent::ReturnTokensToManager()
{
	ATokenManager::Instance->AvailableBaseTokenCount+=AvailableToken;
}

void UAC_DeadHeadShootComponent::ReturnTokenCallback()
{
	if (ReturnTokenHandle.IsValid())
		GetWorld()->GetTimerManager().ClearTimer(ReturnTokenHandle);
	ReturnTokensToManager();
}

void UAC_DeadHeadShootComponent::ResetCoolDownCallback()
{
		
	IsOnCoolDown=false;
}

void UAC_DeadHeadShootComponent::PlayShootAnim()
{
	float Duration=EnemyRef->GetMesh()->GetAnimInstance()->Montage_Play(ShootMontage);
	
//	Duration=(Duration*0.3);

	
//	GetWorld()->GetTimerManager().SetTimer(ShootAnimHandle,this,&UAC_DeadHeadShootComponent::ShootAtPlayer,Duration);
	
}


FVector UAC_DeadHeadShootComponent::CalculateTargetLocation()
{
		
	FVector TargetLoc=PlayerRef->GetMesh()->GetSocketLocation(FName("head"));
	FVector StarLocation=EnemyRef->GetMesh()->GetSocketLocation(ProjectileLaunchSocketName);
	float InverseSpeed=1/ProjectileSpeed;

	float DistanceToTarget=(StarLocation-TargetLoc).Length();
	
	float InitalTimeToTarget=InverseSpeed*DistanceToTarget;
	FVector FinalPoistion=PlayerRef->GetMesh()->GetSocketLocation(FName("head"))+(PlayerRef->PlayerHealthComponent->AverageVelocity*InitalTimeToTarget);

	for (int i=0;i<2;i++)
	{
		DistanceToTarget=(StarLocation-FinalPoistion).Length();
		InitalTimeToTarget=InverseSpeed*DistanceToTarget;
		FinalPoistion=PlayerRef->GetMesh()->GetSocketLocation(FName("head"))+(PlayerRef->PlayerHealthComponent->AverageVelocity*InitalTimeToTarget);
		
	}
	
	
		
	return  FinalPoistion;;
		
}

