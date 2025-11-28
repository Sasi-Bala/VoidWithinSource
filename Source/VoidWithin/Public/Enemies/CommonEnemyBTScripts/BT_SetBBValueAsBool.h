// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BT_SetBBValueAsBool.generated.h"

/**
 * 
 */
UCLASS()
class VOIDWITHIN_API UBT_SetBBValueAsBool : public UBTTaskNode
{
	GENERATED_BODY()

public:

	UPROPERTY(EditAnywhere)
	bool NewBoolValue;
	UPROPERTY(EditAnywhere)
	FBlackboardKeySelector BoolKey;
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};
