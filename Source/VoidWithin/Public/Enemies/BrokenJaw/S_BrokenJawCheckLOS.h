// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTService.h"
#include "S_BrokenJawCheckLOS.generated.h"

class ABrokenJaw;
/**
 * 
 */
UCLASS()
class VOIDWITHIN_API US_BrokenJawCheckLOS : public UBTService
{
	GENERATED_BODY()
	AActor* PlayerRef;
	ABrokenJaw* BrokenJawRef;
	int NoLosCount=0;
	int NoLosMaxCount=2;

protected:
	virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;
};
