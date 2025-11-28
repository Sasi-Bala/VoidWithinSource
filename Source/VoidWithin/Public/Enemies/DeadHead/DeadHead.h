// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Enemies/Public/EnemyBase.h"
#include "DeadHead.generated.h"

class UMotionWarpingComponent;
class UDeadHeadAnimInstance;
class ADeadHeadProjectile;
class UAC_DeadHeadShootComponent;
/**
 * 
 */
UCLASS()
class VOIDWITHIN_API ADeadHead : public AEnemyBase
{
	GENERATED_BODY()
public:
	ADeadHead();
	UPROPERTY(EditAnywhere)
	UAC_DeadHeadShootComponent* DeadHeadShootComponent;

	UPROPERTY(EditAnywhere)
float TimeToReachMaxHeadPump;


	UPROPERTY(EditAnywhere)
	UCurveFloat* DamageCurve;

	UPROPERTY(EditAnywhere)
	UCurveFloat* MovementSpeedCurve;

	UPROPERTY(EditAnywhere)
	UCurveFloat* ProjectileSpeedCurve;

	UPROPERTY(EditAnywhere)
	UCurveFloat* CoolDownCurve; 

	
	float Time;
	FTimerHandle AlphHandle;
	virtual void BeginPlay() override;

	float NormalizedAlpha;
	void AlphaIncreaseCallBack();

	UPROPERTY(EditAnywhere)
	float TipHealth=100;
	
	virtual void DamageToEnemy(FDamageToEnemyInfo) override;

	UPROPERTY(BlueprintReadWrite)
	TMap<UPrimitiveComponent*,float> DamageMultiplierMap;

	UPROPERTY(BlueprintReadWrite)
	UPrimitiveComponent* TipCollider;

	bool bTipDestroyed=false;


	UPROPERTY()
	UDeadHeadAnimInstance* DeadHeadAnimInstance;
	
	UFUNCTION(BlueprintNativeEvent)
	void DestroyTip();

	UFUNCTION(BlueprintCallable)
	void DoneDestroyTip();

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float ProjectileTraceRadius=200;

	UFUNCTION(BlueprintNativeEvent)
	void BPE_ProcessDeath();


	virtual void CallJumpToTarget(FVector TargetLocation) override;

	FVector GlobalJumpTargetLocation;

	FTimerHandle RotateToJumpTargetHandle;

	void JumpToTarget();


	void CompletedJump();

	UMotionWarpingComponent* WarpingComponent;
	
	UPROPERTY(EditAnywhere,Category="JumpMontages")
	UAnimMontage* JumpLowMontage;
	UPROPERTY(EditAnywhere,Category="JumpMontages")

	UAnimMontage* JumpHighMontage;

	void RotateToJumpTarget();
	
	UPROPERTY(BlueprintReadWrite)
	bool bCanRotateToPlayer=true;
	
	FDamageToEnemyInfo LastHitInfo;

	void DeadHead_CriticalHit();
	void DeadHead_Dead();

	UFUNCTION(BlueprintNativeEvent)
	void BPE_ProcessDamage(UPrimitiveComponent* HitComponent,FVector HitLocation,FVector HitNormal,HitType DamageType);


	
	
}

;
