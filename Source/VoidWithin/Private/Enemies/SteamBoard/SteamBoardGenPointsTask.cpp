// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/SteamBoard/SteamBoardGenPointsTask.h"

#include "AIController.h"
#include "BehaviorTree/Tasks/BTTask_FinishWithResult.h"
#include "Enemies/SteamBoard/SteamBoard.h"
#include "Kismet/KismetSystemLibrary.h"

EBTNodeResult::Type USteamBoardGenPointsTask::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	//return Super::ExecuteTask(OwnerComp, NodeMemory);

	OwnerRef = &OwnerComp;
	AAIController* Controller=Cast<AAIController>(OwnerComp.GetAIOwner());
	
	EnemyRef=Cast<ASteamBoard>(Controller->GetPawn()	);

if (EnemyRef)
{
	QueryReq=FEnvQueryRequest(SteamBoardQuery,EnemyRef);

	QueryReq.Execute(EEnvQueryRunMode::AllMatching,this,&USteamBoardGenPointsTask::QueryCallBack);
	return  EBTNodeResult::InProgress;	

}
else
{
	
	return  EBTNodeResult::Failed;
}

}

void USteamBoardGenPointsTask::QueryCallBack(TSharedPtr<FEnvQueryResult> Result)
{
	
	Result->GetAllAsLocations(EnemyRef->ReultPoints);
	if (!EnemyRef->ReultPoints.IsEmpty())
	{

		
		FinishLatentTask(*OwnerRef,EBTNodeResult::Succeeded);

	}
	else
	{
		FinishLatentTask(*OwnerRef,EBTNodeResult::Failed);
	}	
	
	
	
}
