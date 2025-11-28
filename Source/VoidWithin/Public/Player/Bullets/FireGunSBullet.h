// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Player/Bullets/PlayeBulletBase.h"
#include "FireGunSBullet.generated.h"

/**
 * 
 */
UCLASS()
class VOIDWITHIN_API AFireGunSBullet : public APlayeBulletBase
{
	GENERATED_BODY()

public:
float ChargeAmount;
	virtual void OnActivateFromPool() override;
	virtual void OnDeactivateToPool() override;
};
