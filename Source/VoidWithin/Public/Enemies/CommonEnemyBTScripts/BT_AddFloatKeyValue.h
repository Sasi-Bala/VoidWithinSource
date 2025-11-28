// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BT_AddFloatKeyValue.generated.h"

/**
 * 
 */
UCLASS()
class VOIDWITHIN_API UBT_AddFloatKeyValue : public UBTTaskNode
{
	GENERATED_BODY()

public:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

private:
	UPROPERTY(EditAnywhere)
	FBlackboardKeySelector FloatKey;
	UPROPERTY(EditAnywhere)
	float ToAddValue;
	
	
};
