// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/BrokenJaw/BT_BrokenJaw_FireAtPlayer.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Enemies/BrokenJaw/BrokenJaw.h"

EBTNodeResult::Type UBT_BrokenJaw_FireAtPlayer::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	TreeRef=&OwnerComp;
	AAIController *Cont=Cast<AAIController>(OwnerComp.GetOwner());
	BrokenJawRef=Cast<ABrokenJaw>(Cont->GetPawn());
	if (OwnerComp.GetBlackboardComponent()->GetValueAsBool(FName("bCanFire")))
	FireAtPlayerSingle();
	//return Super::ExecuteTask(OwnerComp, NodeMemory);

return 	EBTNodeResult::Succeeded;
}

void UBT_BrokenJaw_FireAtPlayer::FireAtPlayerSingle()
{
	
	if (BrokenJawRef)
	{
		if ( BrokenJawRef->GetMesh()->GetAnimInstance()){
	float SingleFireDuration= BrokenJawRef->GetMesh()->GetAnimInstance()->Montage_Play(SingleFireMontage,1);
			SingleFireDuration+=FMath::RandRange(MinDelay,MaxDelay);
		GetWorld()->GetTimerManager().SetTimer(SingleFireHandle,this,&UBT_BrokenJaw_FireAtPlayer::SingleFireCallBack,SingleFireDuration,true);
		}
	}
	
	
}

void UBT_BrokenJaw_FireAtPlayer::SingleFireCallBack()
{
	if (TreeRef->GetBlackboardComponent()->GetValueAsBool(FName("bCanFire")))
	FireAtPlayerSingle();
}
