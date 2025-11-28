// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BT_ChangeAimToPlayer.generated.h"
class AEnemyBase;
/**
 * 
 */
UCLASS()
class VOIDWITHIN_API UBT_ChangeAimToPlayer : public UBTTaskNode
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere)
	bool AimToPlayer;
	UPROPERTY(EditAnywhere)
	bool bOverRideAimRate;
	UPROPERTY(EditAnywhere)
	float OverRiddenRate;
	AEnemyBase* EnemyBase;
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};
