// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Player/Weapons/WeaponBase.h"
#include "FireGun.generated.h"

class AFireGunSBullet;
class UNiagaraSystem;
class UAC_FireGunRecoil;
class AFireGunNBullet;
class APlayeBulletBase;
/**
 * 
 */
UCLASS()
class VOIDWITHIN_API AFireGun : public AWeaponBase
{
	GENERATED_BODY()

public:
	AFireGun();

	virtual void NFire(bool Value) override;
	virtual void SFire(bool Value) override;

	bool bCanFire;

	FName LaunchSocket="LaunchSocket";


	UMaterialInstanceDynamic* BarrelDynamicMaterial;
	bool NFireStarted=false;

	virtual void DisableGun() override;
	
	AFireGunNBullet* FireGunBulletRef;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	TSubclassOf<AFireGunNBullet> BPFireGunBUllet;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UCurveFloat* SpreadCurve;

	UPROPERTY(EditAnywhere)
	float MaxTraceRange=1500.f;

	UPROPERTY(EditAnywhere)
	float NFireBulletSpeed=1500.f;

	FTimerHandle BulletDelayHandle;
	
	float KeyIndex;
	

	FTimerHandle AlphaHandle;

	float PowerSignValue=-1;

	UPROPERTY(BlueprintReadOnly)
	float CurrentPowerValue=0;
	
	void IncreaseAlpha();

	FTimerHandle PowerAlphaHandle;

	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere)
	float MaxPowerValue=2;


	UPROPERTY(EditAnywhere)
	TSubclassOf<AFireGunSBullet> BPSBullet;

	UPROPERTY()
	AFireGunSBullet* SBulletRef;

	UPROPERTY(EditAnywhere)
	float PowerIncreaseRateMultiplier=1;

	UPROPERTY(EditAnywhere)
	float PowerDecreaseRateMultiplier=1;

	UPROPERTY(EditAnywhere)
	float SFireBulletSpeed=800;
	
	UPROPERTY(EditAnywhere)
	FName SBulletSpawnLocation;
	
	UPROPERTY()
	UMaterialInterface* ChargeMaterial;
	
	UPROPERTY(EditAnywhere)
	UCurveFloat *PowerCurve;

	
	float AlphaCallRate=0.1;



	
	float Alpha;
	UPROPERTY(EditAnywhere)
	UCurveFloat* BulletsPerSecondCurve;


	
	float PowerAlpha;
	
	void IncreasePowerAlphaCallBack();

	
	UPROPERTY(EditAnywhere)
	float TimeToRechMaxBulletsPerSecond=2;
	
	float DelayBetweenShots;

	FTimerHandle ReEnableNFireHandle;

	UPROPERTY(EditAnywhere)
	float DelayAfterSFire=2.f;

	UPROPERTY(EditAnywhere)
	float MinChargeValueForSFire=2;
	

	UPROPERTY(EditAnywhere)
	UNiagaraSystem* SFireFlash;

	UPROPERTY(EditAnywhere)
	FName SFireFlashLocation=FName("SFireFlashLocation");

	bool bCanIncreaseCharge=false;
	
	void SFireCallBack();
	
	UPROPERTY(EditAnywhere)
	UAC_FireGunRecoil* FireGunRecoil;

	UPROPERTY(EditAnywhere)
	FName NFireFlashSocket="NFireFlashSocket";

	UPROPERTY(EditAnywhere)
	UNiagaraSystem* NFireFlash;

	
	
	virtual void DeActivateGun() override;
	virtual void BPDeactivateGun_Implementation() override;
	virtual void BPActivateGun_Implementation() override;
	virtual void ActivateGun() override;
	
	FTimerHandle NFireHandle;

	UPROPERTY(EditAnywhere,Category="NFire|Recoil")
	TSubclassOf<UCameraShakeBase> NFireCamShake;
	UPROPERTY(EditAnywhere,Category="NFire|Recoil")
	UCurveFloat* NFireCamShakeAmplitudeCurve;
	
	UPROPERTY()
	UCameraShakeBase* NFireCamShakeRef;

	UPROPERTY(EditAnywhere,Category="AnimMontages")
	UAnimMontage* FireGunSFireMontage;
	
	
	void ShootNFire();

	
};
