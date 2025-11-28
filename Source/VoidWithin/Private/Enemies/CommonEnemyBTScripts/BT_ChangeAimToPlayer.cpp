// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/CommonEnemyBTScripts/BT_ChangeAimToPlayer.h"

#include "AIController.h"
#include "Enemies/Public/EnemyBase.h"

EBTNodeResult::Type UBT_ChangeAimToPlayer::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	EnemyBase=Cast<AEnemyBase>(OwnerComp.GetAIOwner()->GetCharacter());
	if (EnemyBase)
	{
		if (bOverRideAimRate)
		{
			EnemyBase->CurrentAimChangeRate=OverRiddenRate;
		}
		else
		{
			EnemyBase->CurrentAimChangeRate=EnemyBase->OriginalAimChangeRate;
		}
		EnemyBase->AimAtPlayer=AimToPlayer;
	}
	return Super::ExecuteTask(OwnerComp, NodeMemory);
}
