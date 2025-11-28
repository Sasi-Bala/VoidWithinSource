// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AC_FireGunRecoil.generated.h"


class AVoidWithinCharacter;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class VOIDWITHIN_API UAC_FireGunRecoil : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UAC_FireGunRecoil();

public:
	// Called when the game starts
	virtual void BeginPlay() override;

	void StartRecoil();

	void ApplyRecoil();

	UPROPERTY(EditAnywhere)
	UCurveFloat* YawRecoilCurve;

	UPROPERTY(EditAnywhere)
	UCurveFloat* PitchRecoilCurve;

	FRotator InitalBoomRotation;

	FRotator StartingControlRotation;

	TArray<float> AddedControlRotationYaw;
	TArray<float> AdedControlRotationPitch;

	void AlphaCounter();

	FTimerHandle AlphaHandle;
	FTimerHandle ApplyRecoilHandle;

	FRotator StartingRotation;
	void StopRecoil();

	void DeApplyRecoil();

	FTimerHandle DeApplyHandle;

	float Alpha;

	AVoidWithinCharacter* PlayerRef;
	

	
public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
