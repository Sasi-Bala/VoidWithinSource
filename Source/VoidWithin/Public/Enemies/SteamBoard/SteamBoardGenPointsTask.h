// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "EnvironmentQuery/EnvQueryManager.h"
#include "SteamBoardGenPointsTask.generated.h"

class ASteamBoard;
class UEnvQuery;
/**
 * 
 */
UCLASS()
class VOIDWITHIN_API USteamBoardGenPointsTask : public UBTTaskNode
{
	GENERATED_BODY()

public:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
UPROPERTY(EditAnywhere)
	UEnvQuery* SteamBoardQuery;

	FEnvQueryRequest QueryReq;
	void QueryCallBack(TSharedPtr<FEnvQueryResult> Result);

	UBehaviorTreeComponent *OwnerRef;

	ASteamBoard* EnemyRef;
	
};
