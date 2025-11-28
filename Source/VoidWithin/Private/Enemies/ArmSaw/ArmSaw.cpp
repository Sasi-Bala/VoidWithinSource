// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/ArmSaw/ArmSaw.h"

#include "AIController.h"
#include "MotionWarpingComponent.h"
#include "NavigationSystem.h"
#include "RuntimePlayerDataManager.h"
#include "AI/NavigationSystemBase.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Components/CapsuleComponent.h"
#include "Enemies/CommonActorComponents/AC_EnemyHealth.h"
#include "Enemies/DeadHead/AC_DeadHeadShootComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Navigation/PathFollowingComponent.h"
#include "WorldActors/TokenManager.h"


class UNavigationSystemV1;


void AArmSaw::PlayAttackMOntage()
{

	
	AAIController *Cont= Cast<AAIController>(this->GetController());
	
	Cont->GetBlackboardComponent()->SetValueAsBool(FName("IsAttacking"),true);
	
	UAnimMontage* AttackMontage=FMath::RandBool()?AttackMontage1:AttackMontage2;
	float duration;
	duration= GetMesh()->GetAnimInstance()->Montage_Play(AttackMontage);
	
	//if (AttackCompleteHandle.IsValid())
	//	GetWorld()->GetTimerManager().ClearTimer(AttackCompleteHandle);

	GetWorld()->GetTimerManager().SetTimer(AttackCompleteHandle,this,&AArmSaw::AttackComplete,duration,false);
	
	if (ReturnTokenHandle.IsValid())
		GetWorld()->GetTimerManager().ClearTimer(ReturnTokenHandle);
		
	GetWorld()->GetTimerManager().SetTimer(ReturnTokenHandle,this,&AArmSaw::ReturnTokensToManager,TokenHoldTime,false);


}

AArmSaw::AArmSaw()
{
	WarpingComponent=CreateDefaultSubobject<UMotionWarpingComponent>(FName("WarpingComponentCPP"));
	PrimaryActorTick.bCanEverTick = true;
	EnemyHealthComponent->DeadDelegate.BindUObject(this,&AArmSaw::BPE_Dead);
	EnemyHealthComponent->HitDelegate.BindUObject(this,&AArmSaw::BPE_CriticalHit);
}

void AArmSaw::DamageToEnemy(FDamageToEnemyInfo DamageToEnemyInfo)
{
	Super::DamageToEnemy(DamageToEnemyInfo);

	LastHitResult=DamageToEnemyInfo;
	if (DamageToEnemyInfo.HitComponent==HeadCollider)
	{
		DamageToEnemyInfo.Amount=DamageToEnemyInfo.Amount*2;
	}
	else
	{
		EnemyHealthComponent->ReduceHealth(DamageToEnemyInfo.Amount);

	}
	UpdateHud(EnemyHealthComponent->HealthComponentVars.CurrentHealth/EnemyHealthComponent->HealthComponentVars.MaxHealth);
	
}

void AArmSaw::Arm_Saw_CriticalHit()
{
	BPE_CriticalHit();
}

void AArmSaw::Arm_Saw_Dead()
{
	ReturnTokensToManager();
BPE_Dead();
	
}


void AArmSaw::BPE_CriticalHit_Implementation()
{
}

void AArmSaw::BPE_Dead_Implementation()
{
}

void AArmSaw::AttackComplete()
{

	AAIController *Cont= Cast<AAIController>(this->GetController());
	IsAttacking=false;
	Cont->GetBlackboardComponent()->SetValueAsBool(FName("IsAttacking"),false);

	
}

void AArmSaw::BeginPlay()
{
	Super::BeginPlay();

	
		
	ARuntimePlayerDataManagerRef=Cast<ARuntimePlayerDataManager>(UGameplayStatics::GetActorOfClass(GetWorld(),ARuntimePlayerDataManager::StaticClass()));
	FTimerHandle ReqTokenHandle;
	FTimerHandle CheckDistanceHandle;
	Sq_MinDistanceToRageAttack=MinDistanceToRageAttack*MinDistanceToRageAttack;
	GetWorldTimerManager().SetTimer(ReqTokenHandle,this,&AArmSaw::CheckForTokens,0.1f,true,0.5f);

	GetWorldTimerManager().SetTimer(CheckDistanceHandle,this,&AArmSaw::CheckDistanceToPlayer,0.1f,true,0.5f);

}

void AArmSaw::CheckForTokens()
{
	AAIController *Cont= Cast<AAIController>(this->GetController());

	if (Cont)
	{
		bool IsOnHitState=Cont->GetBlackboardComponent()->GetValueAsBool(FName("IsOnHitState"));
		bool IsJumping=Cont->GetBlackboardComponent()->GetValueAsBool(FName("IsJumping"));
	
		if (!IsOnHitState&&!IsJumping&&!IsAttacking)
		{
			if (UGameplayStatics::GetPlayerCharacter(GetWorld(),0))
				ACharacter* 	PlayerRef=Cast<ACharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(),0));
		
			if (ATokenManager::Instance->GetBaseToken(TokenCostToShoot))
			{
			
				AvailableToken=TokenCostToShoot;
				
				this->AttackPlayer();
		
			}
			
		
		}
	}
	}
void AArmSaw::ReturnTokensToManager()
{
	ATokenManager::Instance->AvailableBaseTokenCount+=AvailableToken;
}

void AArmSaw::CheckDistanceToPlayer()
{
	float Distance=FVector::DistSquared(this->GetActorLocation(),PlayerCharacter->GetActorLocation());

	if (Distance<Sq_MinDistanceToRageAttack)
	{
		if (IsAttacking)
		{
			return;
		}
		
		IsDoingRageAttack=true;
		CanDoRandomCheckToTurnOffAttack=true;
		
		AttackPlayer();
		
	}
	
	else
	{
		if (IsDoingRageAttack)
		{
			if (CanDoRandomCheckToTurnOffAttack)
			{
				CanDoRandomCheckToTurnOffAttack=false;
				FMath::RandBool()?IsDoingRageAttack=false:CanDoRandomCheckToTurnOffAttack=true;
			if (!IsDoingRageAttack)
			{
				 StopAttack();
			}
			}
		}
	}
}


void AArmSaw::StopAttack()
{
	if (!IsAttacking)
	{
		return;
	}
	IsAttacking=false;
	
	GetCharacterMovement()->StopMovementImmediately();
	
	AAIController* Cont= Cast<AAIController>(this->GetController());

	Cont->GetBlackboardComponent()->SetValueAsBool(FName("IsAttacking"),false);
}





void AArmSaw::AttackPlayer()
{
	AAIController* Cont= Cast<AAIController>(this->GetController());
	
	IsAttacking=true;

	Cont->StopMovement();
	
	
	GetWorld()->GetTimerManager().SetTimer(MoveToPlayerHandle,this,&AArmSaw::MoveToPlayer,0.1f,true);
	
}
void AArmSaw::MoveToPlayer()
{

	AAIController* Cont= Cast<AAIController>(this->GetController());

	if (Cont->GetBlackboardComponent()->GetValueAsBool(FName("IsOnHitState")))
	{
		return;
	}
	
	UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(this->GetWorld());
	FNavLocation ProjectedLocation;
	NavSys->ProjectPointToNavigation(ARuntimePlayerDataManagerRef->PlayerLocationProjectedToGround,ProjectedLocation,FVector(500,500,500),&this->GetNavAgentPropertiesRef());

	
	
	Cont->MoveToLocation(ProjectedLocation,200,true,true,false,false,nullptr,true);

	Cont->ReceiveMoveCompleted.AddDynamic(this,&AArmSaw::CheckForMoveToFail);
	
	if ((this->GetActorLocation()-PlayerCharacter->GetActorLocation()).Length()<=500)
	{
		if (MoveToPlayerHandle.IsValid())
			GetWorldTimerManager().ClearTimer(MoveToPlayerHandle);
		PlayAttackMOntage();
	}

	
}

void AArmSaw::CheckForMoveToFail(FAIRequestID RequestID,EPathFollowingResult::Type Result)
{
	PreviousResult=Result;
	if (!DelayedCheckForMoveToFailHandle.IsValid())
	GetWorldTimerManager().SetTimer(DelayedCheckForMoveToFailHandle,this,&AArmSaw::DelayedCheckForMoveToFail,1.f,false);
}

void AArmSaw::DelayedCheckForMoveToFail()
{
	AAIController* Cont= Cast<AAIController>(this->GetController());

	if (PreviousResult!=EPathFollowingResult::Type::Success)
	{
	
		if (!CanSnapEnemyToNavMesh)
		{
			return;
		}
		Cont->ReceiveMoveCompleted.RemoveDynamic(this,&AArmSaw::CheckForMoveToFail);
		UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(this->GetWorld());
		FNavLocation ProjectedLocation;
		NavSys->ProjectPointToNavigation(GetActorLocation(),ProjectedLocation,FVector(500,500,500),&this->GetNavAgentPropertiesRef());
	if (ProjectedLocation.Location.IsNearlyZero())
	{
		return;
	}
		
		SetActorLocation(ProjectedLocation.Location+FVector(0,0,this->GetCapsuleComponent()->GetScaledCapsuleHalfHeight()));

		CanSnapEnemyToNavMesh=false;
		FTimerHandle TimerHandle;
		
		
		GetWorld()->GetTimerManager().SetTimer(
			TimerHandle,
			FTimerDelegate::CreateLambda([=,this]()
			{
				CanSnapEnemyToNavMesh=true;
			}),
			2.0f, // Delay in seconds
			false // Looping?
		);
	}
	
}

void AArmSaw::CallJumpToTarget(FVector TargetLocation)
{
	Super::CallJumpToTarget(TargetLocation);
	if (!WarpingComponent)
		return;
	
	if (!JumpStarted)
	{
		AAIController* Cont= Cast<AAIController>(this->GetController());
		if (!Cont)
		{
			return;
		}
		if (!Cont->GetBlackboardComponent())
		{
			return;
		}		
		Cont->GetBlackboardComponent()->SetValueAsBool(FName("bIsJumping"),true);
		
		
	JumpStarted=true;
	GetCharacterMovement()->SetMovementMode(MOVE_Flying);
		FRotator LookAtRotation= ((TargetLocation - GetActorLocation())).Rotation();

		
	WarpingComponent->AddOrUpdateWarpTargetFromLocationAndRotation(FName("TargetLocation"),FVector(GetActorLocation().X,GetActorLocation().Y,TargetLocation.Z+200),FRotator(0,LookAtRotation.Yaw,0));
		WarpingComponent->AddOrUpdateWarpTargetFromLocationAndRotation(FName("TargetLocation_2"),FVector(TargetLocation.X,TargetLocation.Y,TargetLocation.Z),FRotator(0,LookAtRotation.Yaw,0));
		WarpingComponent->AddOrUpdateWarpTargetFromLocationAndRotation(FName("TargetLocation_3"),FVector((GetActorLocation().X+TargetLocation.X)/2,(GetActorLocation().Y+TargetLocation.Y)/2,GetActorLocation().Z+150),FRotator(0,LookAtRotation.Yaw,0));
DrawDebugSphere(GetWorld(),FVector((GetActorLocation().X+TargetLocation.X)/2,(GetActorLocation().Y+TargetLocation.Y)/2,GetActorLocation().Z+150),50,12,FColor::Red,false,5,0,2);
		
		UKismetSystemLibrary::PrintString(GetWorld(),FString("Jumping"));
		UAnimMontage* JumpMontage;
		if (TargetLocation.Z>=GetActorLocation().Z)
		{
			//Jumping up
			JumpMontage=JumpUpMontage;
		}
		else
		{
			//Jumping down
			JumpMontage=JumpDownMontage;
		}
		float Duration=	GetMesh()->GetAnimInstance()->Montage_Play(JumpMontage);

		FTimerHandle JumpCompletedHandle;
		GetWorld()->GetTimerManager().SetTimer(JumpCompletedHandle,FTimerDelegate::CreateLambda([=,this]()
		{
			//AAIController* Cont= Cast<AAIController>(this->GetController());
			Cont->GetBlackboardComponent()->SetValueAsBool(FName("bIsJumping"),false);
			GetCharacterMovement()->SetMovementMode(MOVE_Walking);
			JumpStarted=false;
		}),Duration,false);
	}
}




