// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTService.h"
#include "BTS_FP_LaunchProjectileV2.generated.h"


class APlayeBulletBase;
class UFlamePouchAnimInstance;
class UBrokenJawAnimInstance;
class AEnemyProjectileBase;

UENUM(BlueprintType)
enum class EFPDirection:uint8
{
	ForwardRight,
	ForwardLeft,
	BackRight,
	BackLeft

};

USTRUCT()
struct FSocketNames
{
	GENERATED_USTRUCT_BODY()
	FName ShoulderSocket;
	FName TopSocket;
	
};


class AFlamePouch;
/**
 * 
 */
UCLASS()
class VOIDWITHIN_API UBTS_FP_LaunchProjectileV2 : public UBTService
{
	GENERATED_BODY()
UPROPERTY(EditAnywhere)
	FBlackboardKeySelector CanLaunchProjectleKey;
	float AvailableToken=0;
	UPROPERTY(EditAnywhere)
	float TokenCostToShoot;
protected:
	ACharacter* PlayerRef=nullptr;	
	virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

	void ShootAtPlayer();
	void ReturnTokensToManager();
	FTimerHandle ReturnTokenHandle;
	void ReturnTokenCallback();
	FTimerHandle ResetCoolDownHandle;
	void ResetCoolDownCallback();


	UPROPERTY(EditAnywhere)
	float FireRatePerSecond=0.1;

	UPROPERTY(EditAnywhere)
	float CoolDownTime=2.f;

	void CalculateDir();
	void SpawnProjectile();
	AEnemyProjectileBase *BulletRef;

	UPROPERTY(EditAnywhere)
	FBlackboardKeySelector OwnerKey;


	FTimerHandle ShootHandle;
	FTimerHandle ClearShootHandle;
	void ClearShootHandleCallBack();
	
	FVector TargetLoc;
	FVector StartLoc;
	FVector SpawnLoc;

	bool bShouldShoot;

	FVector ShoulderLoc;

	UPROPERTY(EditAnywhere)
	float TokenHoldTime=0.3f;


	void UpdateAnimations();

	UPROPERTY(EditAnywhere)
		TMap<EFPDirection,FSocketNames> DirectionMap;
	AFlamePouch* EnemyRef;

	UBTS_FP_LaunchProjectileV2();
	

	bool IsOnCoolDown=false;


	UPROPERTY(EditAnywhere)
	TSubclassOf<APlayeBulletBase> BP_TestProjectile;

	APlayeBulletBase* TestProjectileRef;

	UPROPERTY(EditAnywhere)
	float ProjectileSpeed=10.f;

	UFlamePouchAnimInstance* FlamePouchAnimInstance;

UPROPERTY(EditAnywhere)
	TSubclassOf<AEnemyProjectileBase> ProjectileRef;
};
