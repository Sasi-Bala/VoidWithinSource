// Fill out your copyright notice in the Description page of Project Settings.


#include "BT_LogPlayerObjToKey.h"

#include "BehaviorTree/BlackboardComponent.h"
#include "Kismet/GameplayStatics.h"

EBTNodeResult::Type UBT_LogPlayerObjToKey::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{

	OwnerComp.GetBlackboardComponent()->SetValueAsObject(PlayerObject.SelectedKeyName,UGameplayStatics::GetPlayerPawn(GetWorld(),0));

	return Super::ExecuteTask(OwnerComp, NodeMemory);

	
}
