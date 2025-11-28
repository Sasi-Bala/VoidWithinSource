// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/CommonEnemyBTScripts/BT_ChangeCharacterWalkSpeed.h"

#include "AIController.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

EBTNodeResult::Type UBT_ChangeCharacterWalkSpeed::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	ACharacter*	ControllerCharacter = Cast<ACharacter>(OwnerComp.GetAIOwner()->GetPawn());
	ControllerCharacter->GetCharacterMovement()->MaxWalkSpeed=ToChangeWalkSpeed;	

	return  EBTNodeResult::Succeeded;
	//return Super::ExecuteTask(OwnerComp, NodeMemory);
}
