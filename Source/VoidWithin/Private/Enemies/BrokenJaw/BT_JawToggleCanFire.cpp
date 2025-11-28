// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/BrokenJaw/BT_JawToggleCanFire.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Enemies/BrokenJaw/BrokenJaw.h"

EBTNodeResult::Type UBT_JawToggleCanFire::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{

	EnemyBase=Cast<ABrokenJaw>(OwnerComp.GetAIOwner()->GetCharacter());
	OwnerComp.GetBlackboardComponent()->SetValueAsBool(FName("bCanFire"),bCanFire);

	
	return Super::ExecuteTask(OwnerComp, NodeMemory);
}
