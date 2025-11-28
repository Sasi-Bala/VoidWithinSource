// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Enemies/Public/EnemyBase.h"
#include "ArmSawTarget.generated.h"

UCLASS()
class VOIDWITHIN_API AArmSawTarget : public AEnemyBase
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AArmSawTarget();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	virtual void DamageToEnemy(FDamageToEnemyInfo) override;

		virtual void Dead() override;

	UFUNCTION(BlueprintNativeEvent
		)
void BP_Dead();
	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
};
