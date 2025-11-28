// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "BrokenJawAnimInstance.generated.h"

enum class BrokenJawArms : uint8;
class ABrokenJaw;
/**
 * 
 */
UCLASS()
class VOIDWITHIN_API UBrokenJawAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

public:
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;
	UPROPERTY()
	ABrokenJaw *JawRef;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float DeadZoneInterpSpeed=0.5f;
	UPROPERTY(BlueprintReadOnly)
	FRotator SpineLookAtAngle;

	UFUNCTION()
	void CalculateSpineAngle();
	UPROPERTY(BlueprintReadWrite,EditAnywhere)
	int SpineCount=3;
	UPROPERTY(BlueprintReadOnly)
	float DifAmount;
	UPROPERTY(BlueprintReadOnly)
	float Speed;
	UPROPERTY(BlueprintReadOnly)
	float Direction;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	BrokenJawArms CurrentArmState;
};
