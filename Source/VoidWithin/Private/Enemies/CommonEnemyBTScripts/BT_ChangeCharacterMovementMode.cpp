// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/CommonEnemyBTScripts/BT_ChangeCharacterMovementMode.h"

#include "AIController.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

EBTNodeResult::Type UBT_ChangeCharacterMovementMode::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* Cont = OwnerComp.GetAIOwner();
	if (!Cont) return EBTNodeResult::Failed; // Ensure the controller is valid

	ACharacter* OwnerRef = Cast<ACharacter>(Cont->GetPawn());
	if (!OwnerRef) return EBTNodeResult::Failed; // Ensure the character owner is valid

	UCharacterMovementComponent* CharMovement = OwnerRef->GetCharacterMovement();
	if (!CharMovement) return EBTNodeResult::Failed; // Ensure the character movement component is valid

	CharMovement->SetMovementMode(ToChangeMode.GetValue());
	return Super::ExecuteTask(OwnerComp, NodeMemory);
}
