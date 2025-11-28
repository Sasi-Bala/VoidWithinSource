// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "IPlayerPoolableBullets.h"
#include "GameFramework/Actor.h"
#include "PlayeBulletBase.generated.h"

class UProjectileMovementComponent;
class UBoxComponent;

UCLASS()
class VOIDWITHIN_API APlayeBulletBase : public AActor,public IIPlayerPoolableBullets
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	APlayeBulletBase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;


	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UBoxComponent* BoxComponent;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UProjectileMovementComponent* ProjectileMovementComponent;

	UFUNCTION()
	virtual void OnActivateFromPool();
	UFUNCTION()
	virtual void OnDeactivateToPool();
	
	
	UPROPERTY(BlueprintReadWrite)
	bool bCurrentlyActive=false;

	UFUNCTION(BlueprintNativeEvent)
	void BPE_ActivateFromPool();

	UFUNCTION(BlueprintNativeEvent)
	void BPE_DeactivatToPool();

	


};
