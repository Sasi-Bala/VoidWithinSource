// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include"PlayerEnums.h"
#include "PlayerAnimInstance.generated.h"


/**
 * 
 */
UCLASS()
class VOIDWITHIN_API UPlayerAnimInstance : public UAnimInstance
{
	GENERATED_BODY()
public:
	UPROPERTY(BlueprintReadOnly)
	PlayerGuns CurrentGun;
	UPROPERTY(BlueprintReadOnly)
	GunState CurrentGunState;


	UFUNCTION(BlueprintNativeEvent)
	void Jumped();

	UPROPERTY(BlueprintReadOnly)
	float FireGunPlayRate=0;
	UPROPERTY(BlueprintReadOnly)
	bool bFireGunNFireFiring=false;
};
