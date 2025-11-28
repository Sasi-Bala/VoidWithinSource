// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/CommonEnemyBTScripts/BT_SetBBValueAsBool.h"

#include "BehaviorTree/BlackboardComponent.h"

EBTNodeResult::Type UBT_SetBBValueAsBool::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
		OwnerComp.GetBlackboardComponent()->SetValueAsBool(FName(BoolKey.SelectedKeyName),NewBoolValue);

	
	return EBTNodeResult::Succeeded;
	
}
