// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "MoveToNearsetNavLocation.generated.h"

/**
 * 
 */
UCLASS()
class VOIDWITHIN_API UMoveToNearsetNavLocation : public UBTTaskNode
{
	GENERATED_BODY()

public:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
UPROPERTY(EditAnywhere)
	FVector BoxExtent;
};
