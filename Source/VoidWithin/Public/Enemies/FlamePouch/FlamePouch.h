// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Enemies/Public/EnemyBase.h"
#include "FlamePouch.generated.h"
class UMotionWarpingComponent;
class UAC_FlamePouchShootComponent;
struct FHealthComponentStats;
class APlayeBulletBase;
class UNiagaraSystem;
/**
 * 
 */

UENUM(BlueprintType)
enum class EFPDamagePartsName:uint8
{
	None,
	Pouch,
	ChestFront,
	ChestBack,
	AbsRight,
	AbsLeft
	
};
USTRUCT(BlueprintType)
struct FFPHitDataSet
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UAnimMontage* AnimationToPlay=nullptr;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	bool CanSpawnNS=false;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UStaticMeshComponent* SpawnMeshComponent=nullptr;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UNiagaraSystem* NSBlood=nullptr;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UNiagaraSystem* NSGore=nullptr;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	EFPDamagePartsName DamagePartName=EFPDamagePartsName::None;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	bool HasDamageMesh=false;
	
};

UCLASS()
class VOIDWITHIN_API AFlamePouch : public AEnemyBase
{
	GENERATED_BODY()
	AFlamePouch();	
	virtual void BeginPlay() override;
	void FPDead();
	void FPCriticalHit();
	virtual void DamageToEnemy(FDamageToEnemyInfo) override;
public:
	UPROPERTY(EditAnywhere)
	TSubclassOf<APlayeBulletBase> BP_TestProjectile;

	UFUNCTION(BlueprintNativeEvent)
	void ProcessDamage(UPrimitiveComponent* HitComponent,FVector HitLocation,FVector HitNormal,HitType DamageType );

	FDamageToEnemyInfo LastHitInfo;

	UPROPERTY(BlueprintReadWrite)
	bool bPouchDestroyed=false;
	
	UPROPERTY(BlueprintReadWrite)
	TMap<UPrimitiveComponent*,float> DamageMultiplier;

	UPROPERTY(BlueprintReadWrite)
	TMap<UPrimitiveComponent*,FFPHitDataSet> HitDataSet;


	UPROPERTY(BlueprintReadWrite)
	UPrimitiveComponent* PouchComponent;

	UFUNCTION(BlueprintCallable)
	void InitializeFlamePouchVars(FHealthComponentStats Stats);

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UAC_FlamePouchShootComponent* FlamePouchShootComponent;

	UFUNCTION(BlueprintNativeEvent)
	void BPE_ProcessDeath();
	
	
	
	FTimerHandle PouchHealthRegenHandle;
	
	void PouchHealthRegenCallBack();
	UPROPERTY(EditAnywhere,BlueprintReadWrite);
	float PouchMaxHealth=100;
	UPROPERTY(EditAnywhere,BlueprintReadWrite);
	float PouchCurrentHealth;

	UPROPERTY(EditAnywhere)
	float PouchDamageMultiplier=10;

	UFUNCTION(BlueprintNativeEvent)
	void BPEUpdateHealthHud(float CurrentAmount);


	UPROPERTY(EditAnywhere)
	UAnimMontage* JumpDownMontage;

	float LastPouchHealth;
	void CheckToStartRegen();
	FTimerHandle ChecktoStartRegenHandle;
	

	UPROPERTY(EditAnywhere)
	float RegenRateMultiplier=1;

	UPROPERTY(EditAnywhere)
	UAnimMontage* JumpHighMontage;

	UFUNCTION()
	void JumpCompletedCallback();

	

	FVector GlobalJumpTargetLocation;
	
			FTimerHandle JumpCompletedHandle;
	
	UMotionWarpingComponent* WarpingComponent;


	FTimerHandle RotateToJumpPointHandle;

	void RotateToJumpPoint();


	void DeadCallback();
	
	UPROPERTY(EditAnywhere)
	UNiagaraSystem* DeadVfxSystem;
	
	UFUNCTION()
	void BPE_JumpToTarget(FVector TargetLocation);

	virtual void CallJumpToTarget(FVector TargetLocation) override;
	

	

	UFUNCTION(BlueprintNativeEvent)
	void BPE_PlayPouchDamage();
	
};	




