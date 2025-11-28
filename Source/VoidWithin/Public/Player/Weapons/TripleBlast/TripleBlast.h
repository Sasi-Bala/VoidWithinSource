// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Player/Weapons/WeaponBase.h"
#include "Player/Weapons/SGun/SGunNFireRecoilComponent.h"
#include "Player/Weapons/SGun/SGunSFireCamShakeComponent.h"

#include "TripleBlast.generated.h"

class UBaseSingleShotRecoilComponent;
class USGunSFireCamShakeComponent;
class ATripleBlastBullet;

UCLASS()
class VOIDWITHIN_API ATripleBlast : public AWeaponBase
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ATripleBlast();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float OffsetDistance=10;
	virtual void NFire(bool Value) override;
	void NFireCont();

	FTimerHandle ResetHandle;


	UPROPERTY(EditAnywhere)
	UNiagaraSystem* ProjectileVFX;


	TArray<UNiagaraComponent*> ProjectileVFXArray;
	
	

	TArray<UNiagaraComponent*> MuzzleVFXArray;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UNiagaraSystem* MuzzleVFX;

	bool IsGunActivated=true;


	virtual void ActivateGun() override;
	virtual void DeActivateGun() override;

	UPROPERTY(EditAnywhere)
	TArray<FName> MuzzleFlashSocketNames;

	UPROPERTY(EditAnywhere)
	UCurveFloat* NFireDamageCurve;
	
	FTimerHandle NFireHandle;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	FName RightSpawnLocation;
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	FName LeftSpawnLocation;
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	FName CenterSpawnLocation;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float FireDelay=0.5;
	
	
	UPROPERTY(EditAnywhere)
	USGunNFireRecoilComponent* SFireCamShakeComponent;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)

	UCurveFloat* RecoilCurveYaw;


	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UCurveFloat* RecoilCurvePitch;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UAnimMontage* PlayerShootMontage;


	UFUNCTION()
	virtual void DisableGun() override;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UAnimMontage* GunShootMontage;

	bool IsFiring=false;

	void ResetFiring();


	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UBaseSingleShotRecoilComponent* RecoilComponentRef;
	
	

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float BulletSpeed=3000;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	bool DrawDebug=false;
};
