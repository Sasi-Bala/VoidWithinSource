// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "DeadHeadAnimInstance.generated.h"

class ADeadHead;
/**
 * 
 */
UCLASS()
class VOIDWITHIN_API UDeadHeadAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

public:
	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;

public:
	ADeadHead* DeadHeadRef;

	FVector LookAtLocation;

	FTransform StartingPoint;

	UPROPERTY(BlueprintReadOnly)
	float  RotationYaw;
	UPROPERTY(BlueprintReadOnly)
	float  RotationPitch;
	
	UPROPERTY(EditAnywhere)
	float RotationInterpSpeed=5.f;

	UPROPERTY(EditAnywhere)
	FName CenterPoint="CenterPoint";

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	bool FocusPlayer=true;

	UPROPERTY(BlueprintReadOnly)
	float NormalizedAlpha=0;
	
};
