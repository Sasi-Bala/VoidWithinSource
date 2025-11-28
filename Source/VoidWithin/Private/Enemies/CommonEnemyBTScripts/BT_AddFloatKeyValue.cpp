// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/CommonEnemyBTScripts/BT_AddFloatKeyValue.h"

#include "BehaviorTree/BlackboardComponent.h"

EBTNodeResult::Type UBT_AddFloatKeyValue::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	float PreviosValue=OwnerComp.GetBlackboardComponent()->GetValueAsFloat(FloatKey.SelectedKeyName);
	float AddedValue=PreviosValue+ToAddValue;
	OwnerComp.GetBlackboardComponent()->SetValueAsFloat(FloatKey.SelectedKeyName,AddedValue);
	return Super::ExecuteTask(OwnerComp, NodeMemory);
}
