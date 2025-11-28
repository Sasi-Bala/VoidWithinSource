// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTDecorator.h"
#include "BTD_Bjaw_HeavyFireRandom.generated.h"

/**
 * 
 */
UCLASS()
class VOIDWITHIN_API UBTD_Bjaw_HeavyFireRandom : public UBTDecorator
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere)
	float Probability = 0.5f;
protected:
	virtual bool CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const override;
};
