// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AC_SteamCopter_ShootingManager.generated.h"


class AVoidWithinCharacter;
class USteamCopterAnimInstance;
class ASteamCopter;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class VOIDWITHIN_API UAC_SteamCopter_ShootingManager : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UAC_SteamCopter_ShootingManager();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	ASteamCopter* EnemyRef;
	USteamCopterAnimInstance* SteamCopterAnimRef;

	AVoidWithinCharacter* PlayerRef;

	bool IsOnCoolDown;

	UPROPERTY(EditAnywhere)
	float TokenCostToShoot=2;

	float AvailableToken;

	void CheckForTokens();
	

	FName EyeSocketName=FName("EyeSocket");

	void ReturnTokenCallback();
void 	ResetCoolDownCallback();
	FTimerHandle ReturnTokenHandle;

	void Shoot();

	float HeavyAttackProbabiliy=0.3;

	void LaunchLightAttack();
	void LaunchHeavyAttack();

	UPROPERTY(EditAnywhere)
	UAnimMontage* HeavyFireMontage;


	
	UPROPERTY(EditAnywhere)
	float LightAttackTokenHoldTime=0.5f;
	UPROPERTY(EditAnywhere)
	float LightAttackCoolDownTime=1.0f;


	UPROPERTY(EditAnywhere)
	float TokenOverRideMaxTime=1;
	UPROPERTY(EditAnywhere,Category="Montages")
	UAnimMontage* BothArmLightFireMontage;

	UPROPERTY(EditAnywhere,Category="Montages")
	UAnimMontage* LeftLostLightFireMontage;

	UPROPERTY(EditAnywhere,Category="Montages")
	UAnimMontage* RightLostLightFireMontage;

	void UnsetLookAt();
	FTimerHandle UnsetLookAtHandle;

	
	UAnimMontage* ChosenMontage;
	
	UPROPERTY(EditAnywhere)
	float HeavyAttackTokenHoldTime=0.5f;
	UPROPERTY(EditAnywhere)
	float HeavyAttackCoolDownTime=1.0f;
	
	
FTimerHandle	ResetCoolDownHandle;
};
