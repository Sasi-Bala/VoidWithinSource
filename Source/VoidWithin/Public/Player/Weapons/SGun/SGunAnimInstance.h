// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include"SGun.h"
#include "SGunAnimInstance.generated.h"

/**
 * 
 */
UCLASS()
class VOIDWITHIN_API USGunAnimInstance : public UAnimInstance
{
	GENERATED_BODY()
	virtual void NativeInitializeAnimation() override;
public:
	UPROPERTY()
	ASGun* SgunRef;

	UPROPERTY(BlueprintReadOnly)
	SGunState AnimCurrentState=SGunState::NFire;


	UFUNCTION(BlueprintNativeEvent)
	void BPE_SFire(bool Value);

	UFUNCTION(BlueprintNativeEvent)
	void BPE_NFire(bool Value);
};
