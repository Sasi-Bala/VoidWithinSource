// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "RotorHipAnimInstance.generated.h"

/**
 * 
 */
UCLASS()
class VOIDWITHIN_API URotorHipAnimInstance : public UAnimInstance
{
	GENERATED_BODY()
public:
	UPROPERTY(BlueprintReadWrite)
	float RotateSpeed=20;
};
