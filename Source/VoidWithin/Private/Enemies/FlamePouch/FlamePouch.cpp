	// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/FlamePouch/FlamePouch.h"

#include "AIController.h"
#include "KismetAnimationLibrary.h"
#include "MotionWarpingComponent.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "BehaviorTree/Decorators/BTDecorator_DoesPathExist.h"
#include "Components/CapsuleComponent.h"
#include"Player/Bullets/PlayeBulletBase.h"
#include "Enemies/CommonActorComponents/AC_EnemyHealth.h"
#include "Enemies/FlamePouch/AC_FlamePouchShootComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Player/Bullets/PlayerBulletPoolManager.h"


AFlamePouch::AFlamePouch()
{
	EnemyHealthComponent->DeadDelegate.BindUObject(this,&AFlamePouch::FPDead);
	EnemyHealthComponent->HitDelegate.BindUObject(this,&AFlamePouch::FPCriticalHit);
	FlamePouchShootComponent=CreateDefaultSubobject<UAC_FlamePouchShootComponent>(FName("ShootComponent"));
	WarpingComponent=CreateDefaultSubobject<UMotionWarpingComponent>(FName("UMotionWarpingComponent"));

}

void AFlamePouch::BeginPlay()
{
	Super::BeginPlay();
	PouchCurrentHealth=PouchMaxHealth;
	UpdateHud(EnemyHealthComponent->HealthComponentVars.CurrentHealth/EnemyHealthComponent->HealthComponentVars.MaxHealth);
	
	
}

void AFlamePouch::FPDead()
{
UNiagaraComponent* NiagaraComponent=	UNiagaraFunctionLibrary::SpawnSystemAttached(DeadVfxSystem,GetMesh(),FName("None"),FVector::Zero(),FRotator::ZeroRotator,
	EAttachLocation::Type::SnapToTarget,false,false,ENCPoolMethod::AutoRelease);

	NiagaraComponent->SetFloatParameter(FName("BloodSpriteScale"),3);
	NiagaraComponent->SetFloatParameter(FName("SpawnRateMultiplier"),3);
	NiagaraComponent->SetFloatParameter(FName("AnticipationSpriteScale"),2);
	NiagaraComponent->SetFloatParameter(FName("ForceScale_"),2);
	NiagaraComponent->SetFloatParameter(FName("TextureScale"),0.2);
	
	
	
NiagaraComponent->Activate();
	FTimerHandle DieHandle;
	BPE_ProcessDeath();
	GetWorld()->GetTimerManager().SetTimer(DieHandle,this,&AFlamePouch::DeadCallback,0.1f);
}

void AFlamePouch::FPCriticalHit()
{

	ProcessDamage(LastHitInfo.HitComponent,LastHitInfo.HitLocation,LastHitInfo.HitNormal,LastHitInfo.DamageType);
}

void AFlamePouch::DamageToEnemy(FDamageToEnemyInfo DamageToEnemyInfo)
{
	
	Super::DamageToEnemy(DamageToEnemyInfo);
	LastHitInfo=DamageToEnemyInfo;
	
	float DamageMultiplierValue;
	if (DamageMultiplier.Contains(DamageToEnemyInfo.HitComponent))
	 DamageMultiplierValue = DamageMultiplier.FindChecked(DamageToEnemyInfo.HitComponent);
	else
	{
		DamageMultiplierValue=1;
	}
	
	EnemyHealthComponent->ReduceHealth(DamageToEnemyInfo.Amount*DamageMultiplierValue);
	BPEUpdateHealthHud(EnemyHealthComponent->HealthComponentVars.CurrentHealth/EnemyHealthComponent->HealthComponentVars.MaxHealth);
	if (DamageToEnemyInfo.HitComponent==PouchComponent)
	{
		if (!bPouchDestroyed)
		{
		if (PouchHealthRegenHandle.IsValid())
		{
			GetWorld()->GetTimerManager().ClearTimer(PouchHealthRegenHandle);
		}
		
		PouchCurrentHealth-=(PouchDamageMultiplier*DamageToEnemyInfo.Amount);
		if (PouchCurrentHealth<=0)
		{
			bPouchDestroyed=true;
			FlamePouchShootComponent->ProjectileSpeed=FlamePouchShootComponent->DeBuffProjectileSpeed;
			EnemyHealthComponent->ReduceHealth(DamageToEnemyInfo.Amount*5);
			BPE_PlayPouchDamage();
		}

		
		{
		if (ChecktoStartRegenHandle.IsValid())
			GetWorld()->GetTimerManager().ClearTimer(ChecktoStartRegenHandle);
		LastPouchHealth=PouchCurrentHealth;
			GetWorld()->GetTimerManager().SetTimer(ChecktoStartRegenHandle,this,&AFlamePouch::CheckToStartRegen,0.2,false);
		}
		
	}
	}
	UpdateHud(EnemyHealthComponent->HealthComponentVars.CurrentHealth/EnemyHealthComponent->HealthComponentVars.MaxHealth);
}

void AFlamePouch::InitializeFlamePouchVars(FHealthComponentStats Stats)
{

	EnemyHealthComponent->HealthComponentVars=Stats;

}

	void AFlamePouch::BPE_ProcessDeath_Implementation()
	{
	}

	void AFlamePouch::PouchHealthRegenCallBack()
{
	float MaterialValue=UKismetMathLibrary::MapRangeClamped(PouchCurrentHealth,0,PouchMaxHealth,8,0);

	GetMesh()->SetScalarParameterValueOnMaterials(FName("PouchGlowMulti"),MaterialValue);
	if ((PouchCurrentHealth+0.01)>=PouchMaxHealth)
	{
		
		PouchCurrentHealth=PouchMaxHealth;
		if (PouchHealthRegenHandle.IsValid())
		{
			GetWorld()->GetTimerManager().ClearTimer(PouchHealthRegenHandle);
		}
	}
	
	else
	{
		PouchCurrentHealth+=0.01f*RegenRateMultiplier;
	}
	
}


void AFlamePouch::CheckToStartRegen()
{

	if ( (PouchCurrentHealth>=LastPouchHealth)&&(!PouchHealthRegenHandle.IsValid()))
	{
		
			GetWorld()->GetTimerManager().SetTimer(PouchHealthRegenHandle,this,&AFlamePouch::PouchHealthRegenCallBack,0.01f,true);

		
		
	}
	
}

void AFlamePouch::JumpCompletedCallback()
{

	AAIController* Cont=Cast<AAIController>(GetController());
	Cont->GetBlackboardComponent()->SetValueAsBool(FName("bIsJumping"),false);
	GetCharacterMovement()->SetMovementMode(MOVE_Walking);
}




void AFlamePouch::BPE_JumpToTarget(FVector TargetLocation)
{
//if (GetActorLocation().Z<TargetLocation.Z)
{

	
	GetMesh()->GetAnimInstance()->StopAllMontages(0);
	AAIController* Cont=Cast<AAIController>(GetController());
	Cont->GetBlackboardComponent()->SetValueAsBool(FName("bIsJumping"),true);
	GetCharacterMovement()->SetMovementMode(MOVE_Flying);
	GetCharacterMovement()->StopActiveMovement();
	GetCharacterMovement()->StopMovementImmediately();
	GetCharacterMovement()->Velocity=FVector::ZeroVector;
	GetCharacterMovement()->StopMovementImmediately();
	

	WarpingComponent->AddOrUpdateWarpTargetFromLocation(FName("JumpTarget"),TargetLocation+FVector(0,0,0.f));

	
	
	if (JumpCompletedHandle.IsValid())
		GetWorld()->GetTimerManager().ClearTimer(JumpCompletedHandle);
	
	
	UAnimMontage* ToPlayMontage=GetActorLocation().Z>TargetLocation.Z?JumpDownMontage:JumpHighMontage;
	
	float Duration=GetMesh()->GetAnimInstance()->Montage_Play(ToPlayMontage);

//	GetCharacterMovement()->Launch(FVector(0,0,1500.f));
if (JumpCompletedHandle.IsValid())
	GetWorld()->GetTimerManager().ClearTimer(JumpCompletedHandle);
	
	GetWorld()->GetTimerManager().SetTimer(JumpCompletedHandle,this,&AFlamePouch::JumpCompletedCallback,Duration);
}
	
}

void AFlamePouch::CallJumpToTarget(FVector TargetLocation)
{
	Super::CallJumpToTarget(TargetLocation);
	GlobalJumpTargetLocation=TargetLocation;
	GetWorld()->GetTimerManager().SetTimer(RotateToJumpPointHandle,this,&AFlamePouch::RotateToJumpPoint,0.01f,true);

}

 void AFlamePouch::RotateToJumpPoint()
{

	FRotator LookAtRotation=UKismetMathLibrary::FindLookAtRotation(GetActorLocation(),GlobalJumpTargetLocation);
	FRotator TargetRotation=UKismetMathLibrary::RInterpTo(GetActorRotation(),LookAtRotation,GetWorld()->GetDeltaSeconds(),10.f);

	SetActorRotation(FRotator(GetActorRotation().Pitch,GetActorRotation().Yaw,TargetRotation.Roll));
	if (UKismetMathLibrary::NearlyEqual_FloatFloat(GetActorRotation().Yaw,LookAtRotation.Yaw,5))
	{
		
		GetWorld()->GetTimerManager().ClearTimer(RotateToJumpPointHandle);
		
		BPE_JumpToTarget(GlobalJumpTargetLocation);
		
	}

	
}

void AFlamePouch::DeadCallback()
{
	if (!(this->IsPendingKillPending()))

	Destroy();
}

void AFlamePouch::BPEUpdateHealthHud_Implementation(float CurrentAmount)
{

	
	
}

void AFlamePouch::BPE_PlayPouchDamage_Implementation()
{
}

void AFlamePouch::ProcessDamage_Implementation(UPrimitiveComponent* HitComponent, FVector HitLocation,
                                               FVector HitNormal,HitType DamageType)
{
	
}
