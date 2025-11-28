// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/Common_BT_Service/BT_ResetToLOS_Speed.h"

#include "AIController.h"
#include "Enemies/Public/EnemyBase.h"
#include "GameFramework/CharacterMovementComponent.h"

EBTNodeResult::Type UBT_ResetToLOS_Speed::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController *Controller=Cast<AAIController>(OwnerComp.GetAIOwner());
	AEnemyBase *EnemyRef=Cast<AEnemyBase>(Controller->GetOwner());
	EnemyRef->GetCharacterMovement()->MaxWalkSpeed=EnemyRef->LOSSpeed;
	
	return Super::ExecuteTask(OwnerComp, NodeMemory);
}
