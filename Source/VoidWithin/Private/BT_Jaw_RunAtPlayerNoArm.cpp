// Fill out your copyright notice in the Description page of Project Settings.


#include "BT_Jaw_RunAtPlayerNoArm.h"

#include "AIController.h"
#include "Enemies/BrokenJaw/BrokenJaw.h"

EBTNodeResult::Type UBT_Jaw_RunAtPlayerNoArm::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{

	AAIController* Cont=OwnerComp.GetAIOwner();
	ABrokenJaw* JawRef=Cast<ABrokenJaw>(Cont->GetOwner());
		



	
	return Super::ExecuteTask(OwnerComp, NodeMemory);
}
