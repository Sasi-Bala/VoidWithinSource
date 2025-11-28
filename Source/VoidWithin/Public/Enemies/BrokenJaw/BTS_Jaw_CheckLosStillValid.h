// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTService.h"
#include "BTS_Jaw_CheckLosStillValid.generated.h"

class ABrokenJaw;
/**
 * 
 */
UCLASS()
class VOIDWITHIN_API UBTS_Jaw_CheckLosStillValid : public UBTService
{
	GENERATED_BODY()

protected:
	virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

	AActor* PlayerRef;
	ABrokenJaw* BrokenJawRef;
};
