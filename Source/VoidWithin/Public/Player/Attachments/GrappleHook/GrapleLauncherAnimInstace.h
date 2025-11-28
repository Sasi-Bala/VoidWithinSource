// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "GrapleLauncherAnimInstace.generated.h"

/**
 * 
 */
UCLASS()
class VOIDWITHIN_API UGrapleLauncherAnimInstace : public UAnimInstance
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	bool TurnOnGrapple;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float LeftRight;
};
