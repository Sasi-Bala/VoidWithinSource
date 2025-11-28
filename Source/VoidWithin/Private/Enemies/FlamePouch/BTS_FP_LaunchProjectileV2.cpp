// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/FlamePouch/BTS_FP_LaunchProjectileV2.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Enemies/EnemyProjectileBase.h"
#include "Enemies/CommonActorComponents/AC_EnemyHealth.h"
#include "Enemies/FlamePouch/FlamePouch.h"
#include "Enemies/FlamePouch/FlamePouchAnimInstance.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Player/Bullets/PlayeBulletBase.h"
#include "Player/Bullets/PlayerBulletPoolManager.h"
#include "WorldActors/ObjectPooler.h"
#include "WorldActors/TokenManager.h"

void UBTS_FP_LaunchProjectileV2::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{

	
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

	
	
	if (Cast<AFlamePouch>(OwnerComp.GetAIOwner()->GetPawn()))
	{
		EnemyRef=Cast<AFlamePouch>(OwnerComp.GetAIOwner()->GetPawn());

		if (EnemyRef->GetMesh()->GetAnimInstance())
		{
			FlamePouchAnimInstance=Cast<UFlamePouchAnimInstance>(EnemyRef->GetMesh()->GetAnimInstance());
		
		}	
		
	}
	
	//	EnemyRef=Cast<AFlamePouch>(OwnerComp.GetAIOwner()->GetPawn());

	
	if (UGameplayStatics::GetPlayerCharacter(GetWorld(),0))
		PlayerRef=UGameplayStatics::GetPlayerCharacter(GetWorld(),0);
	TargetLoc=PlayerRef->GetMesh()->GetSocketLocation(FName("neck_01"));
	ETraceTypeQuery TraceChannel=TraceTypeQuery1;
	FHitResult Hit;
	
	if (!IsOnCoolDown&&!Hit.IsValidBlockingHit()&&OwnerComp.GetBlackboardComponent()->GetValueAsBool(CanLaunchProjectleKey.SelectedKeyName))
	{ 

		if (ATokenManager::Instance->GetBaseToken(TokenCostToShoot))
		{
			
			DrawDebugSphere(GetWorld(),EnemyRef->GetActorLocation(),320,12,FColor::Red,false,1.f);
			AvailableToken=TokenCostToShoot;
			
			this->ShootAtPlayer();
			if (!ReturnTokenHandle.IsValid())
			GetWorld()->GetTimerManager().SetTimer(ReturnTokenHandle,this,&UBTS_FP_LaunchProjectileV2::ReturnTokenCallback,TokenHoldTime,false);
			GetWorld()->GetTimerManager().SetTimer(ResetCoolDownHandle,this,&UBTS_FP_LaunchProjectileV2::ResetCoolDownCallback,CoolDownTime);

		}
		
		
	}
	else
	{
		/*if (!IsOnCoolDown&&!Hit.IsValidBlockingHit()&&OwnerComp.GetBlackboardComponent()->GetValueAsBool(CanLaunchProjectleKey.SelectedKeyName))
		{
		if (EnemyRef->bPlayerAtFront)
		if (GetWorld()->GetTimeSeconds()-EnemyRef->GameTimeAtWhichPlayerSaw>=0.5)
		{
			DrawDebugSphere(GetWorld(),EnemyRef->GetActorLocation(),320,12,FColor::Blue,false,1.f);
			this->ShootAtPlayer();
			//GetWorld()->GetTimerManager().SetTimer(ReturnTokenHandle,this,&UBTS_FP_LaunchProjectileV2::ReturnTokenCallback,TokenHoldTime);
			GetWorld()->GetTimerManager().SetTimer(ResetCoolDownHandle,this,&UBTS_FP_LaunchProjectileV2::ResetCoolDownCallback,CoolDownTime+UKismetMathLibrary::RandomFloatInRange(0,0.5));
		}
			
		}*/
	
		
	}
//	UpdateAnimations();
}

void UBTS_FP_LaunchProjectileV2::ShootAtPlayer()
{

	IsOnCoolDown=true;
	if (EnemyRef)
	{
	StartLoc=EnemyRef->GetMesh()->GetSocketLocation(FName("EyeLoc"));

		if (ClearShootHandle.IsValid())
			GetWorld()->GetTimerManager().ClearTimer(ClearShootHandle);
		GetWorld()->GetTimerManager().SetTimer(ShootHandle,this,&UBTS_FP_LaunchProjectileV2::CalculateDir,0.2,true);
		GetWorld()->GetTimerManager().SetTimer(ClearShootHandle,this,&UBTS_FP_LaunchProjectileV2::ClearShootHandleCallBack,1.f,false);
		CalculateDir();
		
		
		

		
	}
}

void UBTS_FP_LaunchProjectileV2::ReturnTokensToManager()
{

	ATokenManager::Instance->AvailableBaseTokenCount+=AvailableToken;
}

void UBTS_FP_LaunchProjectileV2::ReturnTokenCallback()
{
	
	if (ReturnTokenHandle.IsValid())
		GetWorld()->GetTimerManager().ClearTimer(ReturnTokenHandle);
	ReturnTokensToManager();
}

void UBTS_FP_LaunchProjectileV2::ResetCoolDownCallback()
{
	IsOnCoolDown=false;
}




void UBTS_FP_LaunchProjectileV2::CalculateDir()
{

	FVector ShootDir=TargetLoc-StartLoc;
	ShootDir.Normalize();
	
	for (auto Element : DirectionMap)
	{
		
	DrawDebugSphere(GetWorld(),EnemyRef->GetActorLocation(),200,12,FColor::Green,false,1.f);
		FSocketNames names=	Element.Value;
		FVector ArmDir=EnemyRef->GetMesh()->GetSocketLocation(names.TopSocket)-EnemyRef->GetMesh()->GetSocketLocation(names.ShoulderSocket);
		ShoulderLoc=EnemyRef->GetMesh()->GetSocketLocation(names.ShoulderSocket);
		ArmDir.Normalize();
		TargetLoc=PlayerRef->GetMesh()->GetSocketLocation(FName("neck_01"));
		FVector TargetDir=TargetLoc-EnemyRef->GetMesh()->GetSocketLocation(names.ShoulderSocket);
		TargetDir.Normalize();
		float Dot=FVector::DotProduct(ArmDir,TargetDir);

		if (Dot>=0.8)
		{
			
			AActor* Projectile=	AObjectPooler::GetInstance()->GetFromPool(ProjectileRef);
			
			BulletRef=Cast<AEnemyProjectileBase>(Projectile);
			BulletRef->SpawnOwner=EnemyRef;
			
			SpawnLoc=EnemyRef->GetMesh()->GetSocketLocation(names.TopSocket);
			
			SpawnProjectile();
			
			



			
			if (FlamePouchAnimInstance)
			{
				if (names.TopSocket==DirectionMap.Find(EFPDirection::ForwardRight)->TopSocket)
				{
		
					FlamePouchAnimInstance->FrontR=1;
				
				}
				
				
				if (names.TopSocket==DirectionMap.Find(EFPDirection::ForwardLeft)->TopSocket)
				{
			
					FlamePouchAnimInstance->FrontL=1;
				}
			}
				
			if (names.TopSocket==DirectionMap.Find(EFPDirection::BackRight)->TopSocket)
			{
		
				FlamePouchAnimInstance->BackR=1;
			}
				
				
			if (names.TopSocket==DirectionMap.Find(EFPDirection::BackLeft)->TopSocket)
			{
		
				FlamePouchAnimInstance->BackL=1;
			}
				
				
		}
	
			
		}
		
				
			
			
		}
	
	
	
	


void UBTS_FP_LaunchProjectileV2::SpawnProjectile()
{

	
		BulletRef->SetActorLocation(SpawnLoc);
 		BulletRef->SetActorRotation(UKismetMathLibrary::FindLookAtRotation(ShoulderLoc,SpawnLoc));
	FVector ProjectileDirection=(SpawnLoc-ShoulderLoc);
	ProjectileDirection.Normalize();
 		FVector Velocity=ProjectileDirection*ProjectileSpeed;
 		BulletRef->ProjectileMovementComponent->Velocity=Velocity;
		BulletRef->ProjectileMovementComponent->MaxSpeed=ProjectileSpeed;
		BulletRef->ProjectileMovementComponent->InitialSpeed=ProjectileSpeed;






	
}

void UBTS_FP_LaunchProjectileV2::ClearShootHandleCallBack()
{
	if (ShootHandle.IsValid())
	GetWorld()->GetTimerManager().ClearTimer(ShootHandle);
}

UBTS_FP_LaunchProjectileV2::UBTS_FP_LaunchProjectileV2()
{
	
	DirectionMap.Add(EFPDirection::ForwardRight,FSocketNames{FName("Arm_Front_R"),FName("Arm_Front_RSocket")});
	DirectionMap.Add(EFPDirection::ForwardLeft,FSocketNames{FName("Arm_Front_L"),FName("Arm_Front_LSocket")});
	DirectionMap.Add(EFPDirection::BackRight,FSocketNames{FName("Arm_Back_R"),FName("Arm_Back_RSocket")});
	DirectionMap.Add(EFPDirection::BackLeft,FSocketNames{FName("Arm_Back_L"),FName("Arm_Back_LSocket")});
	
	
}

void UBTS_FP_LaunchProjectileV2::UpdateAnimations()
{

	FVector ShootDir=TargetLoc-StartLoc;
	ShootDir.Normalize();
	
	for (auto Element : DirectionMap)
	{

		FSocketNames names=	Element.Value;
		
		FVector ArmDir=EnemyRef->GetMesh()->GetSocketLocation(names.TopSocket)-EnemyRef->GetMesh()->GetSocketLocation(names.ShoulderSocket);
		ArmDir.Normalize();
	FVector	AnimTargetLoc=PlayerRef->GetMesh()->GetSocketLocation(FName("neck_01"));
		FVector TargetDir=AnimTargetLoc-EnemyRef->GetMesh()->GetSocketLocation(names.ShoulderSocket);
		TargetDir.Normalize();
		float Dot=FVector::DotProduct(ArmDir,TargetDir);

		if (Dot>=0.8)
		{
			if (FlamePouchAnimInstance)
			{
				if (names.TopSocket==DirectionMap.Find(EFPDirection::ForwardRight)->TopSocket)
				{
		
					FlamePouchAnimInstance->FrontR=1;
				
				}
				
				
				if (names.TopSocket==DirectionMap.Find(EFPDirection::ForwardLeft)->TopSocket)
				{
		
					FlamePouchAnimInstance->FrontL=1;
				}
				}
				
				if (names.TopSocket==DirectionMap.Find(EFPDirection::BackRight)->TopSocket)
				{
		
					FlamePouchAnimInstance->BackR=1;
				}
				
				
				if (names.TopSocket==DirectionMap.Find(EFPDirection::BackLeft)->TopSocket)
				{
		
					FlamePouchAnimInstance->BackL=1;
				}
				
				
			}
		else
		{
			if (FlamePouchAnimInstance)
			{
				if (names.TopSocket==DirectionMap.Find(EFPDirection::ForwardRight)->TopSocket)
				{
		
					FlamePouchAnimInstance->FrontR=0;
				
				}
				
				
				if (names.TopSocket==DirectionMap.Find(EFPDirection::ForwardLeft)->TopSocket)
				{
		
					FlamePouchAnimInstance->FrontL=0;
				}
			}
				
			if (names.TopSocket==DirectionMap.Find(EFPDirection::BackRight)->TopSocket)
			{
		
				FlamePouchAnimInstance->BackR=0;
			}
				
				
			if (names.TopSocket==DirectionMap.Find(EFPDirection::BackLeft)->TopSocket)
			{
		
				FlamePouchAnimInstance->BackL=0;
			}


			
		}
			
		}
		
				
			
			
	}

	



