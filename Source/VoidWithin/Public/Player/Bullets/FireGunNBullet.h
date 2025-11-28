// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PlayeBulletBase.h"
#include "FireGunNBullet.generated.h"

class UNiagaraSystem;

UCLASS()
class VOIDWITHIN_API AFireGunNBullet : public APlayeBulletBase
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AFireGunNBullet();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	virtual void OnActivateFromPool() override;
	virtual void OnDeactivateToPool() override;
};


