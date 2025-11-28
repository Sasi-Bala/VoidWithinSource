	// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/BrokenJaw/BT_Jaw_StopMontages.h"

#include "AIController.h"
#include "Enemies/BrokenJaw/BrokenJaw.h"

EBTNodeResult::Type UBT_Jaw_StopMontages::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController *Cont=Cast<AAIController>(OwnerComp.GetOwner());
	ABrokenJaw* BrokenJawRef=Cast<ABrokenJaw>(Cont->GetPawn());
	BrokenJawRef->GetMesh()->GetAnimInstance()->StopAllMontages(0);
	return Super::ExecuteTask(OwnerComp, NodeMemory);
}
