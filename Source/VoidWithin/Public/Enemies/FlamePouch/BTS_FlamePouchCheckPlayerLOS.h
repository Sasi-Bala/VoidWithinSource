// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTService.h"
#include "BTS_FlamePouchCheckPlayerLOS.generated.h"

/**
 * 
 */
UCLASS()
class VOIDWITHIN_API UBTS_FlamePouchCheckPlayerLOS : public UBTService
{
	GENERATED_BODY()

protected:
	virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

	ACharacter* PlayerRef;
	FVector TargetLoc;
	UPROPERTY(EditAnywhere)
	FBlackboardKeySelector TargetLocKey;
	UPROPERTY(EditAnywhere)
	FBlackboardKeySelector LOSKey;

	UPROPERTY(EditAnywhere)
	FBlackboardKeySelector ChosenToMoveToPlayerKey;
	
};
