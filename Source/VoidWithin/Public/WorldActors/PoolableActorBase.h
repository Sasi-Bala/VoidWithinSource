// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include"Interfaces/IPoolableActor.h"
#include "PoolableActorBase.generated.h"

UCLASS()
class VOIDWITHIN_API APoolableActorBase : public AActor,public IIPoolableActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	APoolableActorBase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	UFUNCTION()
virtual void OnActivateFromPool() override;
	UFUNCTION()
virtual void OnDeactivateToPool() override;
	
	UPROPERTY(BlueprintReadWrite)
	bool bCurrentlyActive=false;

	UFUNCTION(BlueprintNativeEvent)
	void BPE_ActivateFromPool();

	UFUNCTION(BlueprintNativeEvent)
	void BPE_DeactivatToPool();

	

};
