// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "EnemyGeneralShootingManager.generated.h"


class AEnemyBase;
class AVoidWithinCharacter;

USTRUCT(BlueprintType)
struct FAttackMontageStats
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float CoolDownTime;
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float ChoosingProbabiltyPercent;
	
	float ActualChoosingProbabiltypercent;
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float TokenHoldTime;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UAnimMontage* MontageToPlay;

	UPROPERTY(EditAnywhere)
	FName EyeSocketName="Eye";

	UPROPERTY(EditAnywhere)
	float TokenCostToShoot=2;
	UPROPERTY(EditAnywhere)
	FName DebugAttackName="None";
	
};


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class VOIDWITHIN_API UEnemyGeneralShootingManager : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UEnemyGeneralShootingManager();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	TArray<FAttackMontageStats> LightAttackMontages;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	TArray<FAttackMontageStats> HeavyAttackMontages;

	UPROPERTY(EditAnywhere)
	float HeavyAttackProbabilty=0;

	UPROPERTY(EditAnywhere)
	float TickRate=100.f;

	UPROPERTY(EditAnywhere)
	bool CanShoot=false;

UPROPERTY()
FTimerHandle TickHandle;
	
	void CheckForTokens();

	AVoidWithinCharacter* PlayerRef;


	bool IsOnCoolDown=false;

	AEnemyBase* EnemyRef;





	UPROPERTY(EditAnywhere)
	FName BlackBoardCanShootKeyName="CanShoot";
	
	void SortAndCalculateProbability(TArray<FAttackMontageStats> &AttackMontage);


	float TokenCostToShoot;

	void ChooseAttachk();

		bool CanChooseAttack=true;


	FAttackMontageStats ChosenAttack;
	
	void Shoot();
	float AvailableToken;

	UPROPERTY(EditAnywhere)
	float TokenOverRideMaxTime=1.f;


	void ReturnBackTokenToPool();

	void  ResetCoolDown();
	
};
