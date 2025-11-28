// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DamageSystem/IDamagable.h"
#include "GameFramework/Character.h"
#include "EnemyBase.generated.h"


class UAC_EnemyHealth;


UCLASS()
class VOIDWITHIN_API AEnemyBase : public ACharacter,public IIDamagable
{
	GENERATED_BODY()

public:

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UAC_EnemyHealth* EnemyHealthComponent;
	
	// Sets default values for this character's properties
	AEnemyBase();

	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:

	UPROPERTY()
	ACharacter* PlayerCharacter;
	FTimerHandle CheckVisiblityHandle;
	virtual void UpdateVisibility();
	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	UFUNCTION(BlueprintNativeEvent)
	void UpdateHud(float Alpha);

	float HealthPercent;
	
	
	
	/*UPROPERTY(BlueprintReadWrite)
	FHealthComponentVars HealthComponentVars;*/
	UFUNCTION(BlueprintCallable)
	void BPDamageToEnemy(FDamageToEnemyInfo Info);

	UFUNCTION(BlueprintCallable)
	void BPC_DamageToEnemy(FDamageToEnemyInfo Info);
	
	virtual void DamageToEnemy(FDamageToEnemyInfo) override;
	UFUNCTION()
	virtual void Dead();
	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	float UpdateVisibilityRate=0.1f;
	FVector EyeOffsetFromActorLocation=FVector::ZeroVector;


	
	UPROPERTY(BlueprintReadWrite)
	bool FacePlayer;
	UPROPERTY(BlueprintReadWrite)
	float CurrentChangeOrientationRate;
	UPROPERTY(BlueprintReadWrite)
	float OriginalOrientationRate;
	UPROPERTY(BlueprintReadWrite)
	bool AimAtPlayer;
	UPROPERTY(BlueprintReadWrite)
	float OriginalAimChangeRate;
	UPROPERTY(BlueprintReadWrite)
	float CurrentAimChangeRate;

	bool bPlayerAtFront=false;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float DelayToResetPlayerAtFront=0.2f;
	float GameTimeAtWhichPlayerSaw;
	FTimerHandle PlayerAtFrontHandle;
	bool SeeingPlayerForFirstTime=false;

	UPROPERTY(EditAnywhere)
	float LOSSpeed;

	UFUNCTION(BlueprintCallable)
	virtual	void CallJumpToTarget(FVector TargetLocation);

};

inline void AEnemyBase::BPC_DamageToEnemy(FDamageToEnemyInfo Info)
{
	DamageToEnemy(Info);
}


inline void AEnemyBase::DamageToEnemy(FDamageToEnemyInfo)
{
}

inline void AEnemyBase::Dead()
{
}
