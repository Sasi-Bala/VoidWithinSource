// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BT_JawToggleCanFire.generated.h"

class ABrokenJaw;
/**
 * 
 */
UCLASS()
class VOIDWITHIN_API UBT_JawToggleCanFire : public UBTTaskNode
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	bool bCanFire;
	
	ABrokenJaw* EnemyBase;
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};
