// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RotorHipShootComponent.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class VOIDWITHIN_API URotorHipShootComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	URotorHipShootComponent();

public:
	// Called when the game starts
	virtual void BeginPlay() override;

	void CheckForTokens();

	bool IsOnCoolDown;
	bool IsShooting;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float TokenCostToShoot=1;

	float AvailableToken;

	void ShootAtPlayer();
	void ReturnTokenCallback();

	void ResetCoolDownCallback();

	UFUNCTION(BlueprintCallable)
	void StartLookingForToken();
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float TokenHoldTime=0.5f;

	float TokenOverRideMaxTime=0.7;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UAnimMontage* ShootMontage1;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UAnimMontage* ShootMontage2;

	
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float CoolDownTime=0.5;
public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
};
