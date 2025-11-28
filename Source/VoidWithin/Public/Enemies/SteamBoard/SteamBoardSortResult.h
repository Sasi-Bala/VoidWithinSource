// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "SteamBoardSortResult.generated.h"

class ASteamBoard;
/**
 * 
 */
UCLASS()
class VOIDWITHIN_API USteamBoardSortResult : public UBTTaskNode
{
	GENERATED_BODY()

public:
	ASteamBoard* EnemyRef;
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	UPROPERTY(EditAnywhere)
	bool TempSwitch=false;

};
