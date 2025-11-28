// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AC_PlayerHealthComponent.generated.h"

class AVoidWithinCharacter;

USTRUCT(BlueprintType)
struct FPlayerDamageInfo
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UPrimitiveComponent* HitComponent;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	FVector HitNormal;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	FVector HitLocation;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float DamageAmount;
	
	
};
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class VOIDWITHIN_API UAC_PlayerHealthComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UAC_PlayerHealthComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;

	FVector AverageVelocity;
	void CalculateAverageVelocity();
	

	float AverageSpeed=0;
	void CalculateAverageSpeed();
	FVector PreviousLocation;
	float PreviousGameTime;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float MaxHealth;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float CurrentHealth;

	UPROPERTY(EditAnywhere)
	float InterpToZeroSpeed=1;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float CurrentArmour=0;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float MaxArmour=100.f;

	UPROPERTY(EditAnywhere)
	UCurveFloat* ArmourVsSpeedCurve;
	
	
	UFUNCTION(BlueprintCallable)
	void ReduceHealth(FPlayerDamageInfo PlayerDamageInfoVars);

	UFUNCTION(BlueprintCallable)
	bool AddHealth(float Amount);

	
	
	UPROPERTY()
	AVoidWithinCharacter* PlayerRef;

	
	
	
	
};
