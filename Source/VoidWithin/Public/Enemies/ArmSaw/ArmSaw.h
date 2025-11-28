// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Enemies/Public/EnemyBase.h"
#include "RuntimePlayerDataManager.h"
#include "Enemies/BrokenJaw/BT_Jaw_New_ResetSpecial.h"
#include "ArmSaw.generated.h"

class UMotionWarpingComponent;

namespace EPathFollowingResult
{
	enum Type : int;
}

/**
 * 
 */
UCLASS()
class VOIDWITHIN_API AArmSaw : public AEnemyBase
{
	GENERATED_BODY()

	void PlayAttackMOntage();

public:
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UAnimMontage* AttackMontage1;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UAnimMontage* AttackMontage2;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float	TokenCostToShoot=1;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float TokenHoldTime=0.5f;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float MinDistanceToRageAttack=600;

	float Sq_MinDistanceToRageAttack;
	float AvailableToken=0;
	FTimerHandle ReturnTokenHandle;

	AArmSaw();
	bool JumpStarted=false;

	virtual void DamageToEnemy(FDamageToEnemyInfo) override;

	FDamageToEnemyInfo LastHitResult;

	UFUNCTION()
	void Arm_Saw_CriticalHit();

	
	
	UFUNCTION()
	void Arm_Saw_Dead();

	UFUNCTION(BlueprintNativeEvent)
	void BPE_CriticalHit();

	UFUNCTION(BlueprintNativeEvent)
	void BPE_Dead();
	
	UPROPERTY(BlueprintReadWrite)
	UPrimitiveComponent* HeadCollider;
	
	
	void AttackComplete();
	void CheckForTokens();

	bool IsAttacking=false;

	virtual void BeginPlay() override;

	void ReturnTokensToManager();

	void CheckDistanceToPlayer();
	bool IsDoingRageAttack=true;

	void StopAttack();

	UFUNCTION()
	void AttackPlayer();

	bool CanDoRandomCheckToTurnOffAttack=false;
	
	FTimerHandle AttackCompleteHandle;
	FTimerHandle TryMoveToPlayerAgainHalndle;
	FTimerHandle MoveToPlayerHandle;
	void MoveToPlayer();
	UPROPERTY()
	ARuntimePlayerDataManager* ARuntimePlayerDataManagerRef;
	
	UFUNCTION()
	void CheckForMoveToFail(FAIRequestID RequestID,EPathFollowingResult::Type Result);
	float FailTime=0;
	bool CanSnapEnemyToNavMesh=true;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UMotionWarpingComponent* WarpingComponent;
	
	EPathFollowingResult::Type PreviousResult;
	void DelayedCheckForMoveToFail();
	FTimerHandle DelayedCheckForMoveToFailHandle;

	virtual void CallJumpToTarget(FVector TargetLocation) override;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UAnimMontage* JumpUpMontage;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UAnimMontage* JumpDownMontage;
	
};
