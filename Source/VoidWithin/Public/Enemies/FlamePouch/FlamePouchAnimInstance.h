// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "FlamePouchAnimInstance.generated.h"

class AVoidWithinCharacter;
/**
 * 
 */
UCLASS()
class VOIDWITHIN_API UFlamePouchAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

public:
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;
	virtual void NativeInitializeAnimation() override;

	AVoidWithinCharacter* PlayerRef;

	UPROPERTY(BlueprintReadOnly)
	FVector PlayerLocation;
UPROPERTY(BlueprintReadOnly)
	float FrontR;
	UPROPERTY(BlueprintReadOnly)
	float FrontL;
	UPROPERTY(BlueprintReadOnly)
	float BackR;
	UPROPERTY(BlueprintReadOnly)
	float BackL;


	
	float Int_FrontR;
	
	float Int_FrontL;
	
	float Int_BackR;


	UPROPERTY(EditAnywhere)
	float ArmAnimInterpSpeed;
	float Int_BackL;


	
};
