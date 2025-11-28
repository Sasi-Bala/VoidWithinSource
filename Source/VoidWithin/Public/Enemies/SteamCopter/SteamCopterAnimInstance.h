// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "SteamCopterAnimInstance.generated.h"

/**
 * 
 */
UCLASS()
class VOIDWITHIN_API USteamCopterAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite)
	bool LostArm;
	UPROPERTY(BlueprintReadWrite)
	bool LostRigtArm;
	

	UPROPERTY(BlueprintReadOnly)
	float CurrentHeadAlpha=0;
	
	float TargetHeadAlpha=0;
	FTimerHandle InterpHandle;
	void StartInterp();
	void ProcessInterp();

};
