// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PlayerEnums.h"
#include "GameFramework/SaveGame.h"
#include "WorldActors/LoadUnLoad/LevelUnLoaderBox.h"
#include "Void_SaveGame.generated.h"

/**
 * 
 */


class AVS_EnemyLoader;
class ALevelLoderBox;
class AV2_PlayerPickUpBase;
class ACheckPoint_Base;

USTRUCT(BlueprintType)
struct FAll_Player_SaveData
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FTransform PlayerTransform;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	TMap<PlayerGuns,bool> IsGunUnlocked;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float MaxSgunAmmo;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float MaxFiregunAmmo;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float MaxUziAmmo;


	
};
USTRUCT(BlueprintType)
struct FMouseControls
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float MouseSensitivity=1;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	bool bInvertY=false;
};

USTRUCT(BlueprintType)
struct FAll_FVoid_SaveData
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	FAll_Player_SaveData PlayerSaveData;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	FName CurrentLevelName;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	FName CurrentTransitionLevelName;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	ACheckPoint_Base* CheckPoint_0;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	ACheckPoint_Base* CheckPoint_1;
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	ACheckPoint_Base* CheckPoint_2;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	AVS_EnemyLoader* EnemyLoader_0;
	

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	FTransform PlayerSpawnTransform;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	TMap<FVector ,bool> PlayerPickUpsStateMap_0;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	TMap<FVector ,bool> PlayerPickUpsStateMap_1;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	TMap<FVector ,bool> PlayerPickUpsStateMap_2;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	TArray<FVector> AllPickUpsTransformArray;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	FName MainMapName= "None";

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	ALevelUnLoaderBox* CurrentLevelUnLoaderBox;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	ALevelLoderBox* CurrentLevelLoderBox;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float PlayerCurrentHealth=100;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float PLayerMaxHealth=100;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	bool bCanGrapple=false;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	FName LastCompletedLevel;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	FMouseControls MouseControls;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float VolumeMultiplier=1;
	
};



UCLASS()
class VOIDWITHIN_API UVoid_SaveGame : public USaveGame
{
	GENERATED_BODY()
public:

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FAll_FVoid_SaveData Current_All_Void_SaveData;

		
	
};
