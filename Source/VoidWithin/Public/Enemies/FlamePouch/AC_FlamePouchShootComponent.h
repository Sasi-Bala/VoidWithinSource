// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AC_FlamePouchShootComponent.generated.h"


class AFlamePouch;
class AEnemyProjectileBase;
class UFlamePouchAnimInstance;
class UBrokenJawAnimInstance;
class AEnemyProjectileBase;
class APlayeBulletBase;

UENUM(BlueprintType)
enum class ENewFPDirection:uint8
{
	ForwardRight,
	ForwardLeft,
	BackRight,
	BackLeft

};

USTRUCT()
struct FNewSocketNames
{
	GENERATED_USTRUCT_BODY()
	FName ShoulderSocket;
	FName TopSocket;
	
};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class VOIDWITHIN_API UAC_FlamePouchShootComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UAC_FlamePouchShootComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;


	UFUNCTION(BlueprintCallable)
	void StartToShoot();
	FTimerHandle CallerHandle;

	UPROPERTY(EditAnywhere)
	float TokenCostToShoot=2;
	
	UPROPERTY(EditAnywhere)
    	float FireRatePerSecond=0.1;
	
	UPROPERTY(EditAnywhere)
	float ProjectileSpeed=150.f;

	UPROPERTY(EditAnywhere)
	float CoolDownTime=2.f;

	UPROPERTY(EditAnywhere)
	float TokenHoldTime=0.5f;

	UPROPERTY(EditAnywhere)
	UCurveFloat* InaccuracyCurve;
	
	UPROPERTY(EditAnywhere)
	TSubclassOf<APlayeBulletBase> BP_TestProjectile;

	UPROPERTY(EditAnywhere)
	TSubclassOf<AEnemyProjectileBase> ProjectileRef;
	
	TMap<ENewFPDirection,FNewSocketNames> DirectionMap;


	bool CanShootWithoutToken=true;

	void OverRideShootReset();
	
	void CheckForTokens();


	float AvailableToken=0;

	UPROPERTY()
	ACharacter* PlayerRef=nullptr;

	UPROPERTY(EditAnywhere)
	UCurveFloat* YawOffsetCurve;

	FVector CalculatePlayerPosition(FVector ToSpawnLoc);

	UPROPERTY(EditAnywhere)
	int TotalLoopCount=1;

	void ShootAtPlayer();


	UPROPERTY(EditAnywhere)
	float MaxInaccuracyAngle=2.f;


	UPROPERTY(EditAnywhere)
	float InAccuracyCharacterMinSpeed=200.f;

	UPROPERTY(EditAnywhere)
	float InAccuracyMaxCharacterSpeed=1500.f;
	
	
	void ReturnTokensToManager();
	FTimerHandle ReturnTokenHandle;
	void ReturnTokenCallback();
	FTimerHandle ResetCoolDownHandle;
	void ResetCoolDownCallback();

	UPROPERTY(EditAnywhere)
	float DeBuffProjectileSpeed=150.f;

	UPROPERTY(EditAnywhere)
	TSubclassOf<AEnemyProjectileBase> BP_DeBuffProjectile;

	void CalculateDir();
	void SpawnProjectile();
UPROPERTY()
	AEnemyProjectileBase *BulletRef;


	


	FTimerHandle ShootHandle;
	FTimerHandle ClearShootHandle;
	void ClearShootHandleCallBack();

	FVector TargetLoc;
	FVector StartLoc;
	FVector SpawnLoc;

	bool bShouldShoot;

	FVector ShoulderLoc;


	void UpdateAnimations();

	UPROPERTY()
	AFlamePouch* EnemyRef;


	bool IsOnCoolDown=false;


	

	UPROPERTY()
	APlayeBulletBase* TestProjectileRef;
	UPROPERTY()
	UFlamePouchAnimInstance* FlamePouchAnimInstance;


		
};
