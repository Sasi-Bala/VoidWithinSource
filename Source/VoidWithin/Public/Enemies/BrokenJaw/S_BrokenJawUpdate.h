// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTService.h"
#include "BrokenJaw.h"
#include "S_BrokenJawUpdate.generated.h"

/**
 * 
 */
UCLASS()
class VOIDWITHIN_API US_BrokenJawUpdate : public UBTService
{
	GENERATED_BODY()

private:
	AActor* Player;
	float Distance;
	ABrokenJaw* BrokenJawRef;
protected:
	virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;
};
