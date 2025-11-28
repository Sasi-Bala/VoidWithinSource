// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/CommonEnemyBTScripts/BT_SetFloatKeyValue.h"

#include "BehaviorTree/BlackboardComponent.h"

EBTNodeResult::Type UBT_SetFloatKeyValue::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
OwnerComp.GetBlackboardComponent()->SetValueAsFloat(FloatKey.SelectedKeyName,ToChangeValue);
	
	return Super::ExecuteTask(OwnerComp, NodeMemory);
}
