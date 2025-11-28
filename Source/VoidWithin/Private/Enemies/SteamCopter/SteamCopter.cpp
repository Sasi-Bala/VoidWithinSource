// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/SteamCopter/SteamCopter.h"

#include "AIController.h"
#include "MotionWarpingComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Enemies/CommonActorComponents/AC_EnemyHealth.h"
#include "Enemies/SteamCopter/AC_SteamCopterDashComponent.h"
#include "Enemies/SteamCopter/AC_SteamCopter_ShootingManager.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetSystemLibrary.h"


// Sets default values
ASteamCopter::ASteamCopter()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	SteamCopter_ShootingManager=CreateDefaultSubobject<UAC_SteamCopter_ShootingManager>(FName("SteamCopter_ShootingManager"));
	SteamCopterDashComponent=CreateDefaultSubobject<UAC_SteamCopterDashComponent>(FName("DashComponent"));
	WarpingComponent=CreateDefaultSubobject<UMotionWarpingComponent>(FName("WarpingComponentCPP"));

}

void ASteamCopter::CallJumpToTarget(FVector TargetLocation)
{
	Super::CallJumpToTarget(TargetLocation);
	WarpingComponent->AddOrUpdateWarpTargetFromLocation(FName("TargetLocation"),TargetLocation);
	AAIController* Cont=Cast<AAIController>(GetController());
	Cont->GetBlackboardComponent()->SetValueAsBool(FName("bIsJumping"),true);
	GetCharacterMovement()->SetMovementMode(MOVE_Flying);
	
	UAnimMontage* ToPlayMontage=GetActorLocation().Z>TargetLocation.Z?JumpLowMontage:JumpHighMontage;
	
	float Duration=GetMesh()->GetAnimInstance()->Montage_Play(ToPlayMontage);

	//	GetCharacterMovement()->Launch(FVector(0,0,1500.f));
	if (JumpCompletedHandle.IsValid())
		GetWorld()->GetTimerManager().ClearTimer(JumpCompletedHandle);

	GetWorld()->GetTimerManager().SetTimer(JumpCompletedHandle,this,&ASteamCopter::JumpCompleted,Duration);
	
}


// Called when the game starts or when spawned
void ASteamCopter::BeginPlay()
{
	
	Super::BeginPlay();
	LeftWingHealth=WingsHealth;
	RightWingHealth=WingsHealth;
	
	EnemyHealthComponent->HitDelegate.BindUObject(this
		,&ASteamCopter::CriticalHit);
	EnemyHealthComponent->DeadDelegate.BindUObject(this,&ASteamCopter::BPE_ProcessDead);
	
	
}

void ASteamCopter::BPE_ProcessDead_Implementation()
{
	SteamCopter_ShootingManager->ReturnTokenCallback();
	
}


void ASteamCopter::CriticalHit()
{
	BPE_ProcessDamage(LastHitInfo.HitComponent, LastHitInfo.HitLocation);
	
}

void ASteamCopter::BPE_DestroyWing_Implementation(UPrimitiveComponent* HitComponent)
{
	if (SteamCopterDashComponent)
	{
	SteamCopterDashComponent->Deactivate();
	SteamCopterDashComponent->UnregisterComponent();
	SteamCopterDashComponent->DestroyComponent();
	}
}

void ASteamCopter::BPE_ProcessDamage_Implementation(UPrimitiveComponent* HitComponent, FVector ImpactLocation)
{

	
}


void ASteamCopter::DamageToEnemy(FDamageToEnemyInfo DamageToEnemyInfo)
{
	Super::DamageToEnemy(DamageToEnemyInfo);
	LastHitInfo=DamageToEnemyInfo;
	
	float Multuplier;
	if (LastHitInfo.HitComponent)
	{
	if (LastHitInfo.HitComponent)
		if (DamageMap.Find(LastHitInfo.HitComponent))
	Multuplier=DamageMap.FindChecked(LastHitInfo.HitComponent);
	else
	{
		Multuplier=1;
	}

	
	{
	if (DamageToEnemyInfo.HitComponent==LeftWingHitBox)
	{
		if (DamageToEnemyInfo.BulletType==BulletType::SGunSecondary)
		{
			LeftWingHealth=0;
			LostLeftWing=true;
			
			BPE_DestroyWing(LeftWingHitBox);
			
		}
		else
		{
			
		
		LeftWingHealth-=DamageToEnemyInfo.Amount*Multuplier;
		if (LeftWingHealth<=0)
		{


			LostLeftWing=true;
			
				BPE_DestroyWing(LeftWingHitBox);
			}
			
		}
	}
	}
	
	{
	if (DamageToEnemyInfo.HitComponent==RightWingHitBox)
	{
		if (DamageToEnemyInfo.BulletType==BulletType::SGunSecondary)
		{
			RightWingHealth=0;
			LostRightWing=true;
			BPE_DestroyWing(RightWingHitBox);
		}
		else
		{
			
		
		RightWingHealth-=DamageToEnemyInfo.Amount*Multuplier;
		if (RightWingHealth<=0)
		{
				LostRightWing=true;
			BPE_DestroyWing(RightWingHitBox);
			}
		}
	}
		
	}
		EnemyHealthComponent->ReduceHealth(Multuplier*DamageToEnemyInfo.Amount);
	HealthPercent=EnemyHealthComponent->HealthComponentVars.CurrentHealth/EnemyHealthComponent->HealthComponentVars.MaxHealth;
	UpdateHud(HealthPercent);
	}	
	
}


void ASteamCopter::JumpCompleted()
{
	AAIController* Cont=Cast<AAIController>(GetController());
	Cont->GetBlackboardComponent()->SetValueAsBool(FName("bIsJumping"),false);
	GetCharacterMovement()->SetMovementMode(MOVE_Walking);
}

UAC_SteamCopterDashComponent* ASteamCopter::GetDashComponent()
{
	return SteamCopterDashComponent;
}

// Called every frame
void ASteamCopter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void ASteamCopter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

