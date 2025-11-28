// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/BrokenJaw/BT_Jaw_New_ResetSpecial.h"

#include "BehaviorTree/BlackboardComponent.h"

EBTNodeResult::Type UBT_Jaw_New_ResetSpecial::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{

	OwnerComp.GetBlackboardComponent()->SetValueAsBool(FName("OnSpecial"),false);
	return Super::ExecuteTask(OwnerComp, NodeMemory);
}
