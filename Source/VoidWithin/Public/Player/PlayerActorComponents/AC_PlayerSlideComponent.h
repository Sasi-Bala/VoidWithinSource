// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AC_PlayerSlideComponent.generated.h"


class AVoidWithinCharacter;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class VOIDWITHIN_API UAC_PlayerSlideComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UAC_PlayerSlideComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	void BeginSlide();
	AVoidWithinCharacter* PlayerRef;
	FHitResult HitResult;
	bool IsOnGroundForSlide=false;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	FVector FinalForce;

	bool CheckForDownSlope();

	void StopSlide();

	float InitalSpeed;

	FTimerHandle LastSlideHandle;

	void ApplyLastSlideForce();

	FVector PlayerGroundLoction;
	float StartSlideSpeed;
	float EndSlideSpeed=0;


	UPROPERTY(EditAnywhere)
	float DownTraceOffsetWhileSliding;
	
	UPROPERTY(EditAnywhere)
	float SpeedDecreaseRate=10.f;
	FHitResult ForwardHit;
	FVector ForwardImpactPoint;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	FVector ParallelVector;

	UPROPERTY(EditAnywhere)
	float MaxSpeedMultiplier=2;

	UPROPERTY(EditAnywhere)
	float MinSpeedMulitplier=1.2;

	UPROPERTY(EditAnywhere)
	float MaxSlideSpeedCap=2000.f;

	UPROPERTY(EditAnywhere)
	float MinSlideSpeedCap=800.f;
	UPROPERTY(EditAnywhere)
	float TotalSlideTime=0.5f;

	float CurrentCapsuleHalfHeight;
	
	FVector SlideDirection;
	
	void HandleCapsuleHeight();
	 FTimerHandle CapsuleHeightTimerHandle;	

	
	UPROPERTY(EditAnywhere)
	float SlopeSpeedMultiplier=2;

	UPROPERTY(EditAnywhere)
	float UpSlopePenalty=500;

	UPROPERTY(EditAnywhere)
		UCurveFloat* CapsuleHeightCurve;

	float OriginalCapsuleHalfHeight;

	float SlideCountDown;


	bool CanSlide=true;
	 

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	bool IsSlideActive=false;
		
};
