// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DeadHeadAnimInstance.h"
#include "Components/ActorComponent.h"
#include "AC_DeadHeadShootComponent.generated.h"


class AVoidWithinCharacter;
enum class ENewFPDirection : uint8;
class ADeadHeadProjectile;
struct FNewSocketNames;
class ADeadHead;

//Values to set- Projectile speed, projectile damage, cooldown time


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class VOIDWITHIN_API UAC_DeadHeadShootComponent : public UActorComponent
{
	
	GENERATED_BODY()

public:	
	
	UAC_DeadHeadShootComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	
	FTimerHandle CallerHandle;

	UPROPERTY(EditAnywhere)
	float TokenCostToShoot=2;
	
	UPROPERTY(EditAnywhere)
	float FireRatePerSecond=0.1;
	
	
	UPROPERTY(EditAnywhere)
	float CoolDownTime=2.f;

	UPROPERTY(EditAnywhere)
	float TokenHoldTime=0.5f;
	
	UPROPERTY(EditAnywhere)
	TSubclassOf<ADeadHeadProjectile> ProjectileBP;
	

	float ProjectileDamageValue;


	void LaunchFollowUpProjectile();

	float FollowUpTime=0.5f;

	FTimerHandle FollowUpHandle;
	

	
	
	FVector CalculateTargetLocation();
	
	void CheckForTokens();


	float AvailableToken=0;

	UPROPERTY()
	AVoidWithinCharacter* PlayerRef=nullptr;


	void ShootAtPlayer();

	UPROPERTY(EditAnywhere)
	FName ProjectileLaunchSocketName= "LaunchSocket";
	
	void ReturnTokensToManager();
	
	FTimerHandle ReturnTokenHandle;
	
	void ReturnTokenCallback();
	FTimerHandle ResetCoolDownHandle;
	void ResetCoolDownCallback();

	UPROPERTY(EditAnywhere)
	float ProjectileSpeed;

	UPROPERTY()
	UDeadHeadAnimInstance* DeadHeadAnimInstance;
	


	UPROPERTY(EditAnywhere)
	float TokenOverRideMaxTime=0.5;
	UPROPERTY()
	ADeadHeadProjectile *BulletRef;

	UPROPERTY(EditAnywhere)
	float InitalMovementSpeed;
	UPROPERTY(EditAnywhere)
	float InitalCoolDownTime;


	UPROPERTY()
	ADeadHead* EnemyRef;

	
	bool IsOnCoolDown=false;

	UPROPERTY(EditAnywhere)
	UAnimMontage* ShootMontage;

	bool CanShootAtPlayer=true;
	
	void PlayShootAnim();
	FTimerHandle  ShootAnimHandle;

	

		
};
