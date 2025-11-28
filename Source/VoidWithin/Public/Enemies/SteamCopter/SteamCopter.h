// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Enemies/Public/EnemyBase.h"
#include "SteamCopter.generated.h"

class UMotionWarpingComponent;
class UAC_SteamCopterDashComponent;
class UAC_SteamCopter_ShootingManager;

UCLASS()
class VOIDWITHIN_API ASteamCopter : public AEnemyBase
{
	GENERATED_BODY()


	
public:
	// Sets default values for this character's properties
	ASteamCopter();

protected:

	
	virtual void CallJumpToTarget(FVector TargetLocation) override;
UPROPERTY()
	UMotionWarpingComponent *WarpingComponent;
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:

	UFUNCTION(BlueprintNativeEvent)
	void BPE_ProcessDead();

	
	
	UPROPERTY(EditAnywhere,Category="Montages")
	UAnimMontage* JumpHighMontage;
	
	UPROPERTY(EditAnywhere,Category="Montages")
	UAnimMontage* JumpLowMontage;

	FTimerHandle JumpCompletedHandle;

	void JumpCompleted();
	

	UFUNCTION(BlueprintCallable)
	UAC_SteamCopterDashComponent* GetDashComponent();
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UAC_SteamCopter_ShootingManager* SteamCopter_ShootingManager;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
UAC_SteamCopterDashComponent* SteamCopterDashComponent;

	UPROPERTY(EditAnywhere)
	float WingsHealth;

virtual void DamageToEnemy(FDamageToEnemyInfo) override;

	UPROPERTY(BlueprintReadOnly)
	float LeftWingHealth;
	UPROPERTY(BlueprintReadOnly)
	float RightWingHealth;

	FDamageToEnemyInfo LastHitInfo;

	UPROPERTY(BlueprintReadWrite)
	TMap<UPrimitiveComponent*,float> DamageMap;


	UFUNCTION()
	void CriticalHit();

	UPROPERTY(BlueprintReadWrite)
	UPrimitiveComponent* LeftWingHitBox;

	UPROPERTY(BlueprintReadWrite)
	UPrimitiveComponent* RightWingHitBox;

	UFUNCTION(BlueprintNativeEvent)
	void	BPE_DestroyWing(UPrimitiveComponent* HitComponent);

	UPROPERTY(BlueprintReadOnly)
	bool LostRightWing=false;
	UPROPERTY(BlueprintReadOnly)
	bool LostLeftWing=false;
	
	UFUNCTION(BlueprintNativeEvent)
	void BPE_ProcessDamage(UPrimitiveComponent* HitComponent, FVector ImpactLocation);
	
};
