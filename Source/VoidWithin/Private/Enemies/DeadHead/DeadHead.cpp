// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/DeadHead/DeadHead.h"

#include "AIController.h"
#include "MotionWarpingComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Enemies/CommonActorComponents/AC_EnemyHealth.h"
#include "Enemies/DeadHead/AC_DeadHeadShootComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"

ADeadHead::ADeadHead()
{
	DeadHeadShootComponent=CreateDefaultSubobject<UAC_DeadHeadShootComponent>(FName("DeadHeadShootComponent"));
	EnemyHealthComponent->DeadDelegate.BindUObject(this,&ADeadHead::DeadHead_Dead);
	EnemyHealthComponent->HitDelegate.BindUObject(this,&ADeadHead::DeadHead_CriticalHit);
	if (ProjectileSpeedCurve)
	DeadHeadShootComponent->ProjectileSpeed=ProjectileSpeedCurve->GetFloatValue(0);
	if (DamageCurve)
	DeadHeadShootComponent->ProjectileDamageValue=DamageCurve->GetFloatValue(0);
	if (CoolDownCurve)
	DeadHeadShootComponent->CoolDownTime=CoolDownCurve->GetFloatValue(0);
	if (MovementSpeedCurve)
	GetCharacterMovement()->MaxWalkSpeed=MovementSpeedCurve->GetFloatValue(0);

	WarpingComponent=CreateDefaultSubobject<UMotionWarpingComponent>(FName("WarpingComponentCPP"));
	
}

void ADeadHead::BeginPlay()
{
	
	Super::BeginPlay();
	DeadHeadShootComponent->ProjectileSpeed=ProjectileSpeedCurve->GetFloatValue(0);
	DeadHeadShootComponent->ProjectileDamageValue=DamageCurve->GetFloatValue(0);
	DeadHeadShootComponent->CoolDownTime=CoolDownCurve->GetFloatValue(0);
	GetCharacterMovement()->MaxWalkSpeed=MovementSpeedCurve->GetFloatValue(0);
	

	GetWorld()->GetTimerManager().SetTimer(AlphHandle,this,&ADeadHead::AlphaIncreaseCallBack,0.01f,true);

	DeadHeadAnimInstance=Cast<UDeadHeadAnimInstance>(GetMesh()->GetAnimInstance());
	
}


void ADeadHead::AlphaIncreaseCallBack()
{
	
	Time+=0.01;

	NormalizedAlpha=Time/TimeToReachMaxHeadPump;
	DeadHeadAnimInstance->NormalizedAlpha=NormalizedAlpha;
	
	DeadHeadShootComponent->ProjectileSpeed=ProjectileSpeedCurve->GetFloatValue(Time);
	DeadHeadShootComponent->ProjectileDamageValue=DamageCurve->GetFloatValue(Time);
	DeadHeadShootComponent->CoolDownTime=CoolDownCurve->GetFloatValue(Time);
	GetCharacterMovement()->MaxWalkSpeed=MovementSpeedCurve->GetFloatValue(Time);

	
}

void ADeadHead::DamageToEnemy(FDamageToEnemyInfo DamageToEnemyInfo)
{
	Super::DamageToEnemy(DamageToEnemyInfo);
	LastHitInfo=DamageToEnemyInfo;
	if (DamageMultiplierMap.Contains(DamageToEnemyInfo.HitComponent))
	{
		
	EnemyHealthComponent->ReduceHealth(DamageToEnemyInfo.Amount*DamageMultiplierMap.FindChecked(DamageToEnemyInfo.HitComponent));
		UpdateHud(EnemyHealthComponent->HealthComponentVars.CurrentHealth/EnemyHealthComponent->HealthComponentVars.MaxHealth);
		
	if ((DamageToEnemyInfo.HitComponent==TipCollider)&&!bTipDestroyed)
	{

		TipHealth-=DamageMultiplierMap.FindChecked(DamageToEnemyInfo.HitComponent)*DamageToEnemyInfo.Amount;
		if (TipHealth<=0)
		{
			DeadHeadShootComponent->CanShootAtPlayer=false;
			bTipDestroyed=true;
			DestroyTip();

			
			DeadHeadShootComponent->ProjectileSpeed=ProjectileSpeedCurve->GetFloatValue(0);
			DeadHeadShootComponent->ProjectileDamageValue=DamageCurve->GetFloatValue(0);
			DeadHeadShootComponent->CoolDownTime=CoolDownCurve->GetFloatValue(0);
			GetCharacterMovement()->MaxWalkSpeed=MovementSpeedCurve->GetFloatValue(0);

			
			if (AlphHandle.IsValid())
				GetWorld()->GetTimerManager().ClearTimer(AlphHandle);
			NormalizedAlpha=0;
			
			Time=0;
		}
		
	}
		
	}
}





void ADeadHead::DestroyTip_Implementation()
{
}

void ADeadHead::DoneDestroyTip()
{

	DeadHeadShootComponent->CanShootAtPlayer=true;
}

void ADeadHead::CallJumpToTarget(FVector TargetLocation)
{
	Super::CallJumpToTarget(TargetLocation);
	GlobalJumpTargetLocation=TargetLocation;
	bCanRotateToPlayer=false;
	GetWorld()->GetTimerManager().SetTimer(RotateToJumpTargetHandle,this,&ADeadHead::RotateToJumpTarget,0.01f,true);
	WarpingComponent->AddOrUpdateWarpTargetFromLocation(FName("JumpTarget"),GlobalJumpTargetLocation+FVector(0,0,0.f));
	AAIController* Cont=Cast<AAIController>(GetController());
	DeadHeadShootComponent->CanShootAtPlayer=false;
	Cont->GetBlackboardComponent()->SetValueAsBool(FName("bIsJumping"),true);
	
}

void ADeadHead::JumpToTarget()
{
	UAnimMontage*ToPlayMontage=GetActorLocation().Z>GlobalJumpTargetLocation.Z?JumpLowMontage:JumpHighMontage;
	GetCharacterMovement()->SetMovementMode(MOVE_Flying);
	GetMesh()->GetAnimInstance()->StopAllMontages(0);
	float Duration=GetMesh()->GetAnimInstance()->Montage_Play(ToPlayMontage,1.f);
	FTimerHandle JumpDoneHandle;
	GetWorld()->GetTimerManager().SetTimer(JumpDoneHandle,this,&ADeadHead::CompletedJump,Duration,false);

	GetWorld()->GetTimerManager().ClearTimer(RotateToJumpTargetHandle);
	
	
}

void ADeadHead::CompletedJump()
{
	AAIController* Cont=Cast<AAIController>(GetController());
	Cont->GetBlackboardComponent()->SetValueAsBool(FName("bIsJumping"),false);
	DeadHeadShootComponent->CanShootAtPlayer=true	;
	GetCharacterMovement()->SetMovementMode(MOVE_Walking);
	bCanRotateToPlayer=true;
	SetActorLocation(GlobalJumpTargetLocation);
	
}

void ADeadHead::RotateToJumpTarget()
{
	FRotator TargetLocation=UKismetMathLibrary::FindLookAtRotation(GetActorLocation(),GlobalJumpTargetLocation);
	FRotator NewRotation=UKismetMathLibrary::RInterpTo(GetActorRotation(),TargetLocation,GetWorld()->GetDeltaSeconds(),5.f);
	SetActorRotation(FRotator(GetActorRotation().Pitch,TargetLocation.Yaw,GetActorRotation().Roll));
	
	if ( FMath::IsNearlyEqual(abs(NewRotation.Yaw-GetActorRotation().Yaw),0,0.1f))
	{
		GetWorld()->GetTimerManager().ClearTimer(RotateToJumpTargetHandle);
		JumpToTarget();
		
	}

	
}

void ADeadHead::BPE_ProcessDeath_Implementation()
{
}

void ADeadHead::DeadHead_CriticalHit()
{

	BPE_ProcessDamage(LastHitInfo.HitComponent,LastHitInfo.HitLocation,LastHitInfo.HitNormal,LastHitInfo.DamageType);
}

void ADeadHead::DeadHead_Dead()
{

	DeadHeadShootComponent->CanShootAtPlayer=false;	
		BPE_ProcessDeath();
	
}

void ADeadHead::BPE_ProcessDamage_Implementation(UPrimitiveComponent* HitComponent, FVector HitLocation,
	FVector HitNormal, HitType DamageType)
{
	
}




