// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SGunSFireCamShakeComponent.generated.h"


class AVoidWithinCharacter;
class ASGun;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class VOIDWITHIN_API USGunSFireCamShakeComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	USGunSFireCamShakeComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	UPROPERTY()
	ASGun* GunRef;
	UPROPERTY()
	UCurveFloat* YawCurve;
	UPROPERTY()
	UCurveFloat* PitchCurve;
	void StartRecoil();
	void StopRecoil();

	float CurrentAlpha;

	UPROPERTY()
	AVoidWithinCharacter* PlayerRef;
	
	void ForwardRecoilCallBack();
	void ReverseRecoilCallBack();
	FTimerHandle ForwardHandle;
	FTimerHandle ReverseHandle;

		FRotator InitalControlRotation;

	void ForceStopRecoil();

	
	int CurrentReverseIndex;
	int FinalReverseIndex;
	
	FTimerHandle StopHandle;
	float ForwardRecoilTime=0.5f;
UPROPERTY()
	TArray<float> YawValues;
	UPROPERTY()
	TArray<float> PitchValues;
	
	float CurveScale=1;
		
};
