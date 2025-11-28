// Fill out your copyright notice in the Description page of Project Settings.


#include "BTD_Bjaw_HeavyFireRandom.h"

bool UBTD_Bjaw_HeavyFireRandom::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{

	float RandomValue = FMath::RandRange(0.0f, 1.0f);
	
	return RandomValue <= Probability;

}
