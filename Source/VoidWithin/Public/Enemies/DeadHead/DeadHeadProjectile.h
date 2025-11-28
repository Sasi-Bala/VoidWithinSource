// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Enemies/EnemyProjectileBase.h"
#include "Enemies/Public/EnemyBase.h"
#include "DeadHeadProjectile.generated.h"

/**
 * 
 */
UCLASS()
class VOIDWITHIN_API ADeadHeadProjectile : public AEnemyProjectileBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float BaseDamage=10;

UPROPERTY(BlueprintReadWrite)
	float NormalizedAlpha=1;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	AEnemyBase* OwningEnemy=nullptr;
};
