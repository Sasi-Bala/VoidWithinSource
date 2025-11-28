// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/CommonEnemyBTScripts/BT_StopCharacterMovement.h"

#include "AIController.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

EBTNodeResult::Type UBT_StopCharacterMovement::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{

	AAIController*	Cont=Cast<AAIController>(OwnerComp.GetOwner());
	ACharacter* CharRef=Cast<ACharacter>(Cont->GetPawn());
	CharRef->GetCharacterMovement()->StopMovementImmediately();
	CharRef->GetCharacterMovement()->StopActiveMovement();
	return Super::ExecuteTask(OwnerComp, NodeMemory);
}
