// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Player/Weapons/WeaponBase.h"
#include "SGun.generated.h"

class USGunNFireRecoilComponent;
class USGunSFireCamShakeComponent;
class ASGunSBullet;
/**
 * 
 */
class USGunAnimInstance;
class UNiagaraComponent;
class UNiagaraSystem;

UENUM(BlueprintType)
enum class SGunState:uint8
{

	NFire,
	SFire
};

USTRUCT(BlueprintType)
struct FSGunSaveData
{
	
	GENERATED_BODY()
	float NFirePelletCount=8;
	float NFireSpreadConeHalfAngle=30;
	
};


UCLASS()
class VOIDWITHIN_API ASGun : public AWeaponBase
{


	
	GENERATED_BODY()
	protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	virtual void NFire(bool Value) override;
	virtual void SFire(bool Value) override;
	virtual void GFire() override;

	ASGun();

	
	UPROPERTY(EditAnywhere)
	UCurveFloat* NFireDamageCurve;

	

	UFUNCTION()
	void StartNFire();
	UFUNCTION()
	void ResetNfire();
	UFUNCTION()
	FVector GetTipLoc();
	UFUNCTION()
	void NFireSpawnTrails();
	UFUNCTION()
	void ReadyUpSMode();
	UFUNCTION()
	void CompletedReadyUpSMode();
	UFUNCTION()
	void ReleaseSMode();
	UFUNCTION()
	void CompletedReleaseSMode();
	UFUNCTION()
	void SetAnimState( );
	UFUNCTION()
	void StartSFire();
	UFUNCTION()
	void ResetSfire();

	UPROPERTY(EditAnywhere)
	float NFireDamage;


	bool bNFireDown;
	bool SFireDown;
	
	UPROPERTY()
	bool bNfired=false;
	UPROPERTY()
	bool bSfired=false;
	UPROPERTY()
	bool bSReady;
	UPROPERTY()
	bool bSwitchingToSFire=false;
	UPROPERTY()
	bool NClick;


	UPROPERTY(EditAnywhere)
	UNiagaraSystem* SFireProjectileVFX;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UNiagaraSystem* TrailVFX;


	UFUNCTION(BlueprintImplementableEvent)
	void BPE_SGun_NFire();
	
	UPROPERTY(EditAnywhere)
	FName SFireLocationSocket;


	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Cost")
	float NFireAmmoCost=1;

	FTimerHandle UpdateHudFillHandle;
	
	void UpdateHudFillNFire();
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Cost")
	float SFireAmmoCost=2;

	
	UPROPERTY(EditAnywhere)
		bool ShowNFireTrace=false;
	UPROPERTY(EditAnywhere)
	float NFireRate=0.5;
	UPROPERTY(EditAnywhere)
	float SFireRate=0.5;
	UPROPERTY(EditAnywhere)
	int NfirePelletCount=8;
	UPROPERTY(EditAnywhere)
	float BulletSpreadConeHalfAngle=30;
	UPROPERTY(EditAnywhere)
	float TraceDistance=9500.f;
	
	UPROPERTY()
	FTimerHandle NfireResetHandle;
	
	UPROPERTY()
	FTimerHandle SfireResetHandle;
	UPROPERTY()
	TArray<UNiagaraComponent*> BulletPartile;
	
	UPROPERTY(EditAnywhere)
	UNiagaraSystem* BulletNiagaraSystem;
	
	UPROPERTY(EditAnywhere)
	UNiagaraSystem* MuzzleFlashNiagaraSystem;
	
	UPROPERTY()
	UNiagaraComponent* MuzzleFlashNiagaraComponent;
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	SGunState CurrentState=SGunState::NFire;	


	UPROPERTY(EditAnywhere)
	UAnimMontage* SGunNFireMontage_Gun;
	

	virtual void BPActivateGun_Implementation() override;
	virtual void BPDeactivateGun_Implementation() override;
	virtual void ActivateGun() override;
	virtual void DeActivateGun() override;


 	FTimerHandle NFireRepeatHandle;
	void NFireRepeatCallBack();


	
	UPROPERTY(EditAnywhere)
	UAnimMontage* SModeReadyUpMont;
	UPROPERTY()
	FTimerHandle SModeReadyUpHandle;
	UPROPERTY(EditAnywhere)
	UAnimMontage* SModeRealaseMont;
	UPROPERTY()
	FTimerHandle SModeRelaseHandle;
	UPROPERTY()
	USGunAnimInstance* SGunAnimInstance;
	UPROPERTY(EditAnywhere)
	float SFireBulletSpreadConeHalfAngle=0.5f;
	UPROPERTY(EditAnywhere)
	UNiagaraSystem* SFireFlash;
	UPROPERTY()
	UNiagaraComponent* SFireFlashComponent;


	UPROPERTY(EditAnywhere)
	FName SFireBulletSPawnSocket=FName("SFireBulletSPawnSocket");


	UPROPERTY(EditAnywhere)
	TSubclassOf<ASGunSBullet> BP_SBullet;

	UPROPERTY(EditAnywhere)
	ASGunSBullet* SBulletRef;

	UPROPERTY(EditAnywhere)
	float SFireMaxTraceRange=5000;

	UPROPERTY(EditAnywhere)
	float SFireBulletSpeed=3500;


	UPROPERTY(EditAnywhere)
	UCurveFloat* SFireYawShakeCurve;
	UPROPERTY(EditAnywhere)
	UCurveFloat* SFirePitchShakeCurve;

	float CamShakeAlpha;
	
	void SFireCamShakeCallBack();

	FTimerHandle SFireCamShakeHandle;
	
	UPROPERTY(EditAnywhere)
	UNiagaraSystem* SFireAmmo;
	UPROPERTY()
	UNiagaraComponent* SFireAmmoComponent;
	UPROPERTY(EditAnywhere)
	float SFireTraceRadius=20.f;

	// UPROPERTY()
	// AVoidWithinCharacter *PlayerRef;

	UPROPERTY(EditAnywhere)
	UAnimMontage* ToSFirePlayerAnimation;
	UPROPERTY(EditAnywhere)
	UAnimMontage*  PlayerToNModeAnimation;
//	void TestCallback();

	FTimerHandle PlayerRelaseSModeHandle;
	
	UPROPERTY(EditAnywhere)
	UAnimMontage* PlayerNFireMontage;

	UPROPERTY(EditAnywhere)
	UAnimMontage* PlayerSFireMontage;
	
	virtual void DisableGun() override;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UNiagaraComponent *RightPistonVFX;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UNiagaraComponent *LeftPistonVFX;

	FTimerHandle PlayerSModeReadyUpHandle;

	
	UPROPERTY(EditAnywhere,Category="SFire|Recoil")
	float SFireForwardRecoilTime=0.5;

	UPROPERTY(EditAnywhere,Category="SFire|Recoil")
	float SFireRecoilCurveScale=120;
	UPROPERTY(EditAnywhere)
	USGunSFireCamShakeComponent* SFireCamShakeComponent;

	
	UPROPERTY(EditAnywhere,Category="SFire|Recoil")
	float RecoilPitchTolleranceSFire=0.1;

	UPROPERTY(EditAnywhere,Category="SFire")
	UAnimMontage* W_SfireMontage;

	UPROPERTY(EditAnywhere,Category="SFire")
	TSubclassOf<UCameraShakeBase> SFireCamShake;
	UPROPERTY()
	UCameraShakeBase* CamShakeSfireRef;


	UPROPERTY(EditAnywhere,Category="NFire|Recoil")
	UCurveFloat* NFireYawRecoilCurve;
	
	UPROPERTY(EditAnywhere,Category="NFire|Recoil")
	UCurveFloat* NFirePitchRecoilCurve;
	
	UPROPERTY(EditAnywhere,Category="NFire|Recoil")
	float NFireForwardRecoilTime=0.2;
	UPROPERTY(EditAnywhere,Category="NFire|Recoil")
	float NFireRecoilCurveScale=120;
	UPROPERTY(EditAnywhere,Category="NFire|Recoil")
	TSubclassOf<UCameraShakeBase> NFireCamShake;
	UPROPERTY()
	UCameraShakeBase* NFireCamShakeRef;

	UPROPERTY(EditAnywhere,Category="AnimMontages|Player")
	UAnimMontage* PlayerNFireSlideMontage;
	UPROPERTY(EditAnywhere,Category="AnimMontages|Player")
	UAnimMontage* PlayerSFireSlideMontage;
	UPROPERTY(EditAnywhere,Category="AnimMontages")
	UAnimMontage* Player_Slide_ToSModeAnimMontage;
	UPROPERTY(EditAnywhere,Category="AnimMontages")
	UAnimMontage* Player_Slide_ToNModeAnimMontage;

	
	UPROPERTY(EditAnywhere,Category="NFire|Recoil")
	float RecoilPitchTolleranceNFire=0.1;

	UAC_PlayerAmmoManager* PlayerAmmoManagerRef;
	UPROPERTY(EditAnywhere)
	USGunNFireRecoilComponent* UsGunNFireRecoilComponent;
	
};
