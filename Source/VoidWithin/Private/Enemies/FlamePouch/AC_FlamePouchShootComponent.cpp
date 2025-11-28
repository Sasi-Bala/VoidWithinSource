// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/FlamePouch/AC_FlamePouchShootComponent.h"

/*#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Enemies/EnemyProjectileBase.h"
#include "Enemies/FlamePouch/BTS_FP_LaunchProjectileV2.h"
#include "Enemies/FlamePouch/FlamePouch.h"
#include "Enemies/FlamePouch/FlamePouchAnimInstance.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "WorldActors/ObjectPooler.h"
#include "WorldActors/TokenManager.h"*/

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
#include "Player/PlayerActorComponents/AC_PlayerHealthComponent.h"
#include "VoidWithin/VoidWithinCharacter.h"
#include "WorldActors/ObjectPooler.h"
#include "WorldActors/TokenManager.h"


// Sets default values for this component's properties
UAC_FlamePouchShootComponent::UAC_FlamePouchShootComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
	DirectionMap.Add(ENewFPDirection::ForwardRight,FNewSocketNames{FName("Arm_Front_R"),FName("Arm_Front_RSocket")});
	DirectionMap.Add(ENewFPDirection::ForwardLeft,FNewSocketNames{FName("Arm_Front_L"),FName("Arm_Front_LSocket")});
	DirectionMap.Add(ENewFPDirection::BackRight,FNewSocketNames{FName("Arm_Back_R"),FName("Arm_Back_RSocket")});
	DirectionMap.Add(ENewFPDirection::BackLeft,FNewSocketNames{FName("Arm_Back_L"),FName("Arm_Back_LSocket")});

	// ...
}



// Called when the game starts
void UAC_FlamePouchShootComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UAC_FlamePouchShootComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UAC_FlamePouchShootComponent::StartToShoot()
{

	GetWorld()->GetTimerManager().SetTimer(CallerHandle,this,&UAC_FlamePouchShootComponent::CheckForTokens,0.1f,true);
}

void UAC_FlamePouchShootComponent::OverRideShootReset()
{
	CanShootWithoutToken=false;
}

void UAC_FlamePouchShootComponent::CheckForTokens()
{
	
	if (Cast<AFlamePouch>(GetOwner()))
	{
		EnemyRef=Cast<AFlamePouch>(GetOwner());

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

	AAIController* Controller=Cast<AAIController>(EnemyRef->GetController());
	if (!IsOnCoolDown&&!Hit.IsValidBlockingHit()&&Controller->GetBlackboardComponent()->GetValueAsBool(FName("CanShoot")))
	{ 
	
		if (ATokenManager::Instance->GetBaseToken(TokenCostToShoot))
		{
			
		//	DrawDebugSphere(GetWorld(),EnemyRef->GetActorLocation(),320,12,FColor::Red,false,1.f);
			AvailableToken=TokenCostToShoot;
			
			this->ShootAtPlayer();
			if (!ReturnTokenHandle.IsValid())
			GetWorld()->GetTimerManager().SetTimer(ReturnTokenHandle,this,&UAC_FlamePouchShootComponent::ReturnTokenCallback,TokenHoldTime,false);
			GetWorld()->GetTimerManager().SetTimer(ResetCoolDownHandle,this,&UAC_FlamePouchShootComponent::ResetCoolDownCallback,CoolDownTime+UKismetMathLibrary::RandomFloatInRange(0,0.5));

		}
		else
		{
			
			if (EnemyRef->bPlayerAtFront)
				{
				
				
					if ((GetWorld()->TimeSeconds-EnemyRef->GameTimeAtWhichPlayerSaw)>=0.3)
					//if (GetWorld()->GetTimeSeconds()-EnemyRef->GameTimeAtWhichPlayerSaw>=0.5)
					{
						CanShootWithoutToken=false;
						DrawDebugSphere(GetWorld(),EnemyRef->GetActorLocation(),320,12,FColor::Blue,false,1.f);
						this->ShootAtPlayer();
						//GetWorld()->GetTimerManager().SetTimer(ReturnTokenHandle,this,&UBTS_FP_LaunchProjectileV2::ReturnTokenCallback,TokenHoldTime);
						GetWorld()->GetTimerManager().SetTimer(ResetCoolDownHandle,this,&UAC_FlamePouchShootComponent::ResetCoolDownCallback,CoolDownTime+UKismetMathLibrary::RandomFloatInRange(0,0.5));
					}
			
				}
			}
		
		}
		
		
	}
	
//	UpdateAnimations();


FVector UAC_FlamePouchShootComponent::CalculatePlayerPosition(FVector ToSpawnLoc)
{

	FVector PlayerLoc=PlayerRef->GetActorLocation();
	FVector StarLocation=ToSpawnLoc;
	
	float InverseSpeed=1/ProjectileSpeed;

	float DistanceToTarget=(StarLocation-PlayerLoc).Length();
	
	float InitalTimeToTarget=InverseSpeed*DistanceToTarget;
	FVector FinalPoistion=PlayerRef->GetActorLocation()+(PlayerRef->GetVelocity()*InitalTimeToTarget);

	for (int i=0;i<TotalLoopCount;i++)
	{
		DistanceToTarget=(StarLocation-FinalPoistion).Length();
		InitalTimeToTarget=InverseSpeed*DistanceToTarget;
		FinalPoistion=PlayerRef->GetActorLocation()+(PlayerRef->GetVelocity()*InitalTimeToTarget);
		
	}
	
	
	return  FinalPoistion;

	
}

void UAC_FlamePouchShootComponent::ShootAtPlayer()
{
		

	IsOnCoolDown=true;
	if (EnemyRef)
	{
		StartLoc=EnemyRef->GetMesh()->GetSocketLocation(FName("EyeLoc"));

		if (ClearShootHandle.IsValid())
			GetWorld()->GetTimerManager().ClearTimer(ClearShootHandle);

		
		GetWorld()->GetTimerManager().SetTimer(ShootHandle,this,&UAC_FlamePouchShootComponent::CalculateDir,0.2,true);

		
		GetWorld()->GetTimerManager().SetTimer(ClearShootHandle,this,&UAC_FlamePouchShootComponent::ClearShootHandleCallBack,1.f,false);
		CalculateDir();
		
		
		

		
	}
	
}

void UAC_FlamePouchShootComponent::ReturnTokensToManager()
{
	ATokenManager::Instance->AvailableBaseTokenCount+=AvailableToken;
}

void UAC_FlamePouchShootComponent::ReturnTokenCallback()
{
	if (ReturnTokenHandle.IsValid())
		GetWorld()->GetTimerManager().ClearTimer(ReturnTokenHandle);
	ReturnTokensToManager();
}

void UAC_FlamePouchShootComponent::ResetCoolDownCallback()
{
	
	IsOnCoolDown=false;
}

void UAC_FlamePouchShootComponent::CalculateDir()
{
	FVector ShootDir=TargetLoc-StartLoc;
	ShootDir.Normalize();
	AAIController* Controller=Cast<AAIController>(EnemyRef->GetController());
	if (Controller->GetBlackboardComponent()->GetValueAsBool(FName("CanShoot")))
	{
	for (auto Element : DirectionMap)
	{
		FNewSocketNames names=	Element.Value;
		FVector ArmDir=EnemyRef->GetMesh()->GetSocketLocation(names.TopSocket)-EnemyRef->GetMesh()->GetSocketLocation(names.ShoulderSocket);
		ShoulderLoc=EnemyRef->GetMesh()->GetSocketLocation(names.ShoulderSocket);
		ArmDir.Normalize();
		TargetLoc=PlayerRef->GetMesh()->GetSocketLocation(FName("neck_01"));
		FVector TargetDir=TargetLoc-EnemyRef->GetMesh()->GetSocketLocation(names.ShoulderSocket);
		TargetDir.Normalize();
		float Dot=FVector::DotProduct(ArmDir,TargetDir);

		
		
		if (Dot>=0.9)
		{
			if (!(EnemyRef->bPouchDestroyed))
			{
			AActor* Projectile=	AObjectPooler::GetInstance()->GetFromPool(ProjectileRef);
			BulletRef=Cast<AEnemyProjectileBase>(Projectile);
			BulletRef->SpawnOwner=EnemyRef;
				
			}

			else
			{

				AActor* Projectile=	AObjectPooler::GetInstance()->GetFromPool(BP_DeBuffProjectile);
			
				BulletRef=Cast<AEnemyProjectileBase>(Projectile);
				BulletRef->SpawnOwner=EnemyRef;

				
			}

			
			SpawnLoc=EnemyRef->GetMesh()->GetSocketLocation(names.TopSocket);
			
			SpawnProjectile();
			
			



			
			if (FlamePouchAnimInstance)
			{
				if (names.TopSocket==DirectionMap.Find(ENewFPDirection::ForwardRight)->TopSocket)
				{
		
					FlamePouchAnimInstance->FrontR=1;
				
				}
				
				
				if (names.TopSocket==DirectionMap.Find(ENewFPDirection::ForwardLeft)->TopSocket)
				{
			
					FlamePouchAnimInstance->FrontL=1;
				}
			}
				
			if (names.TopSocket==DirectionMap.Find(ENewFPDirection::BackRight)->TopSocket)
			{
		
				FlamePouchAnimInstance->BackR=1;
			}
				
				
			if (names.TopSocket==DirectionMap.Find(ENewFPDirection::BackLeft)->TopSocket)
			{
		
				FlamePouchAnimInstance->BackL=1;
			}
				
				
		}
	
			
	}
	}
}

void UAC_FlamePouchShootComponent::SpawnProjectile()
{


		
	BulletRef->SpawnOwner=GetOwner();
	
	FVector PlayerTargetLoc=CalculatePlayerPosition(SpawnLoc);
	

	
	BulletRef->SetActorRotation(UKismetMathLibrary::FindLookAtRotation(SpawnLoc,PlayerTargetLoc));
	BulletRef->SetActorLocation(SpawnLoc);
	FVector ProjectileDirection=(PlayerTargetLoc-SpawnLoc);
	ProjectileDirection.Normalize();



	AVoidWithinCharacter* VoidChar=Cast<AVoidWithinCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(),0));
	float InAccuracyAngle=InaccuracyCurve->GetFloatValue(VoidChar->PlayerHealthComponent->CurrentArmour);	

	//float InAccuracyAngle=UKismetMathLibrary::MapRangeClamped(PlayerRef->GetVelocity().Length(),InAccuracyCharacterMinSpeed,InAccuracyMaxCharacterSpeed,0,MaxInaccuracyAngle);
	ProjectileDirection=UKismetMathLibrary::RandomUnitVectorInConeInDegrees(ProjectileDirection,InAccuracyAngle);
	ProjectileDirection.Normalize();
	
	FVector Velocity=ProjectileDirection*ProjectileSpeed;
	BulletRef->ProjectileMovementComponent->Velocity=Velocity;
	BulletRef->ProjectileMovementComponent->MaxSpeed=ProjectileSpeed;
	BulletRef->ProjectileMovementComponent->InitialSpeed=ProjectileSpeed;
		

	
}

void UAC_FlamePouchShootComponent::ClearShootHandleCallBack()
{
	if (ShootHandle.IsValid())
		GetWorld()->GetTimerManager().ClearTimer(ShootHandle);
}

void UAC_FlamePouchShootComponent::UpdateAnimations()
{
	FVector ShootDir=TargetLoc-StartLoc;
	ShootDir.Normalize();
	
	for (auto Element : DirectionMap)
	{

		FNewSocketNames names=	Element.Value;
		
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
				if (names.TopSocket==DirectionMap.Find(ENewFPDirection::ForwardRight)->TopSocket)
				{
		
					FlamePouchAnimInstance->FrontR=1;
				
				}
				
				
				if (names.TopSocket==DirectionMap.Find(ENewFPDirection::ForwardLeft)->TopSocket)
				{
		
					FlamePouchAnimInstance->FrontL=1;
				}
			}
				
			if (names.TopSocket==DirectionMap.Find(ENewFPDirection::BackRight)->TopSocket)
			{
		
				FlamePouchAnimInstance->BackR=1;
			}
				
				
			if (names.TopSocket==DirectionMap.Find(ENewFPDirection::BackLeft)->TopSocket)
			{
		
				FlamePouchAnimInstance->BackL=1;
			}
				
				
		}
		else
		{
			if (FlamePouchAnimInstance)
			{
				if (names.TopSocket==DirectionMap.Find(ENewFPDirection::ForwardRight)->TopSocket)
				{
		
					FlamePouchAnimInstance->FrontR=0;
				
				}
				
				
				if (names.TopSocket==DirectionMap.Find(ENewFPDirection::ForwardLeft)->TopSocket)
				{
		
					FlamePouchAnimInstance->FrontL=0;
				}
			}
				
			if (names.TopSocket==DirectionMap.Find(ENewFPDirection::BackRight)->TopSocket)
			{
		
				FlamePouchAnimInstance->BackR=0;
			}
				
				
			if (names.TopSocket==DirectionMap.Find(ENewFPDirection::BackLeft)->TopSocket)
			{
		
				FlamePouchAnimInstance->BackL=0;
			}


			
		}
			
	}

	
}

