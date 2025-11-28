// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/CommonEnemyBTScripts/ChangeFaceToPlayer.h"

#include "AIController.h"
#include "Enemies/Public/EnemyBase.h"

EBTNodeResult::Type UChangeFaceToPlayer::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	EnemyBase=Cast<AEnemyBase>(OwnerComp.GetAIOwner()->GetCharacter());
	if (EnemyBase)
	{
		if (OverRideOrientationRate)
		{
			EnemyBase->CurrentAimChangeRate=OverRideOrientationRate;
		}
		else
		{
			EnemyBase->CurrentAimChangeRate=EnemyBase->OriginalOrientationRate;
		}
		EnemyBase->FacePlayer=FaceToPlayer;

		
	}
	return Super::ExecuteTask(OwnerComp, NodeMemory);
}
