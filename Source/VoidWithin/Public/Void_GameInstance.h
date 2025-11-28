// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PlayerEnums.h"
#include "Engine/GameInstance.h"
#include "Void_GameInstance.generated.h"

class UVoid_SaveGame;
USTRUCT(BlueprintType)
struct FGrant_DiffDataSet
{
	
	GENERATED_USTRUCT_BODY()
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float Toughness=1;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float FirePower=1;
	
};
/**
 * 
 */
UCLASS()
class VOIDWITHIN_API UVoid_GameInstance : public UGameInstance
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UVoid_SaveGame* SaveGameInstance;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	TMap<EGrantDifficultyOptions,FGrant_DiffDataSet> GrantDifficultyDataMap;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	EGrantDifficultyOptions CurrentDifficulty;
	
};
