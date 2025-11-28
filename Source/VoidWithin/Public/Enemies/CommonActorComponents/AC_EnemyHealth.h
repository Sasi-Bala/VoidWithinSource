// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AC_EnemyHealth.generated.h"

DECLARE_DELEGATE(Dead);
DECLARE_DELEGATE(Hit);

DECLARE_DYNAMIC_MULTICAST_DELEGATE(F_BP_Dead);


USTRUCT(BlueprintType)
struct FHealthComponentStats
{
	GENERATED_USTRUCT_BODY()
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float CurrentHealth=20;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float MaxHealth=100;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float MaxDamage;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float DamageAccumulationTime;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float MaxSingleShotDamage;
	float TotalDamage;
};
UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class VOIDWITHIN_API UAC_EnemyHealth : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UAC_EnemyHealth();
	Dead DeadDelegate;
	Hit HitDelegate;
	UPROPERTY(BlueprintAssignable,BlueprintCallable)
	F_BP_Dead BP_DeadDelegate;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;	

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	UPROPERTY(BlueprintReadWrite)
	FHealthComponentStats HealthComponentVars;

	TArray<float> BulletDamageHistory;
	TArray<float> BulletHitTime;
	void ReduceHealth(float amount);
	UFUNCTION(BlueprintCallable)
	void InitializeVariables(FHealthComponentStats ToChangestats);

	bool IsDead=false;
	UFUNCTION(BlueprintCallable)
	FHealthComponentStats GetHealthComponentStats();
};
