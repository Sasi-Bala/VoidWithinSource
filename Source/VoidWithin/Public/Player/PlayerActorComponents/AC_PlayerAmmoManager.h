// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PlayerEnums.h"
#include "Components/ActorComponent.h"
#include "AC_PlayerAmmoManager.generated.h"

USTRUCT(BlueprintType)
struct FWeaponAmmoSaveData
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float CurretSgunAmmo;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float CurrentFiregunAmmo;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float CurrentUziAmmo;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float MaxSgunAmmo;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float MaxFiregunAmmo;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float MaxUziAmmo;
	
	
};


class AVoidWithinCharacter;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class VOIDWITHIN_API UAC_PlayerAmmoManager : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UAC_PlayerAmmoManager();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:

	void UpdatePlayerHud();
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float SgunAmmo=5;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float FiregunAmmo;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float UziAmmo;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float MaxSgunAmmo=5;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float MaxFiregunAmmo;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float MaxUziAmmo;
	
	AVoidWithinCharacter* PlayerRef;



	UFUNCTION(BlueprintCallable)
	bool AddSgunAmmo(float Amount);

	UFUNCTION(BlueprintCallable)
	bool AddFireGunAmmo(float Amount);

	UFUNCTION(BlueprintCallable)
	bool AddUziAmmo(float Amount);

	UFUNCTION(BlueprintCallable)
	void ReduceSGunAmmo(float Amount);

	UFUNCTION(BlueprintCallable)
	void ReduceFiregunAmmo(float Amount);

	UFUNCTION(BlueprintCallable)
	void ReduceUZIAmmo(float Amount);
	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};

