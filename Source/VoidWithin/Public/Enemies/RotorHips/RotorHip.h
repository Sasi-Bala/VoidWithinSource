// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Enemies/Public/EnemyBase.h"
#include "RotorHip.generated.h"

class UMotionWarpingComponent;
class URotorHipShootComponent;
/**
 * 
 */
UCLASS()
class VOIDWITHIN_API ARotorHip : public AEnemyBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	URotorHipShootComponent* RotorHipShootComponent;
	virtual void BeginPlay() override;
	ARotorHip();
	virtual void DamageToEnemy(FDamageToEnemyInfo) override;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float HipHealth=100;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UPrimitiveComponent* HipCollider;
	
	UFUNCTION(BlueprintNativeEvent)
	void ProcessDeath();

	UFUNCTION(BlueprintNativeEvent)
	void CriticalHit();

	UFUNCTION(BlueprintNativeEvent)
	void DestoryHip();
	bool JumpStarted;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UAnimMontage* JumpUpMontage;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UAnimMontage* JumpDownMontage;

	virtual void CallJumpToTarget(FVector TargetLocation) override;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UMotionWarpingComponent* WarpingComponent;
};
