// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "BaseSingleShotRecoilComponent.generated.h"


class AVoidWithinCharacter;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class VOIDWITHIN_API UBaseSingleShotRecoilComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UBaseSingleShotRecoilComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
	

	UPROPERTY(EditAnywhere)
	UCurveFloat* YawCurve;
	UPROPERTY(EditAnywhere)
	UCurveFloat* PitchCurve;
	UPROPERTY(EditAnywhere)
	float ForwardRecoilTime=0.2f;
	UPROPERTY(EditAnywhere)
	float CurveScale=500;
	UPROPERTY(EditAnywhere)
	float RecoilPitchTolleranceNFire=0.1f;
	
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
	UPROPERTY()
	TArray<float> YawValues;
	UPROPERTY()
	TArray<float> PitchValues;

};
