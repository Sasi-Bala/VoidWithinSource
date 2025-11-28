// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/RotorHips/RotorHip.h"

#include "AIController.h"
#include "MotionWarpingComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Enemies/CommonActorComponents/AC_EnemyHealth.h"
#include "Enemies/RotorHips/RotorHipShootComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetSystemLibrary.h"
#include "WorldActors/TokenManager.h"

class AAIController;

void ARotorHip::BeginPlay()
{
	Super::BeginPlay();
	EnemyHealthComponent->HitDelegate.BindUObject(this,&ARotorHip::CriticalHit);
	EnemyHealthComponent->DeadDelegate.BindUObject(this,&ARotorHip::ProcessDeath);
}
ARotorHip::ARotorHip()
{
	RotorHipShootComponent=CreateDefaultSubobject<URotorHipShootComponent>(FName("RotorHipShootComponent"));
	WarpingComponent=CreateDefaultSubobject<UMotionWarpingComponent>(FName("WarpingComponentCPP"));
}

void ARotorHip::DamageToEnemy(FDamageToEnemyInfo DamageToEnemyInfo)
{
	Super::DamageToEnemy(DamageToEnemyInfo);
	EnemyHealthComponent->ReduceHealth(DamageToEnemyInfo.Amount);
	UpdateHud(EnemyHealthComponent->HealthComponentVars.CurrentHealth/EnemyHealthComponent->HealthComponentVars.MaxHealth);

	if (EnemyHealthComponent->HealthComponentVars.CurrentHealth<=0)
	{
		ProcessDeath();
		return;
	}
	
	if (DamageToEnemyInfo.HitComponent==HipCollider)
	{
		HipHealth-=DamageToEnemyInfo.Amount;
	}
	if (HipHealth<=0)
	{
		DestoryHip();
	}
	
}

void ARotorHip::CallJumpToTarget(FVector TargetLocation)
{
	Super::CallJumpToTarget(TargetLocation);

	if (!JumpStarted)
	{
		AAIController* Cont= Cast<AAIController>(this->GetController());
		Cont->GetBlackboardComponent()->SetValueAsBool(FName("IsJumping"),true);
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
			AAIController* Cont= Cast<AAIController>(this->GetController());
			if (!Cont)
				return;
			Cont->GetBlackboardComponent()->SetValueAsBool(FName("IsJumping"),false);
			GetCharacterMovement()->SetMovementMode(MOVE_Walking);
			JumpStarted=false;
		}),Duration,false);
	}
}

void ARotorHip::DestoryHip_Implementation()
{
	
}

void ARotorHip::CriticalHit_Implementation()
{
	
}

void ARotorHip::ProcessDeath_Implementation()
{
	
	ATokenManager::Instance->AvailableBaseTokenCount+=RotorHipShootComponent->AvailableToken;
	
}


