// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/SteamBoard/SteamBoardSortResult.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Enemies/SteamBoard/SteamBoard.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"

EBTNodeResult::Type USteamBoardSortResult::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* Controller=Cast<AAIController>(OwnerComp.GetAIOwner());
	EnemyRef=Cast<ASteamBoard>(Controller->GetPawn());
	

	if (EnemyRef)
	{
		ACharacter* PlayerRef=UGameplayStatics::GetPlayerCharacter(GetWorld(),0);
	FVector ToSortDirection=(PlayerRef->GetActorLocation()-EnemyRef->GetActorLocation()).Cross(FVector::UpVector);
		ToSortDirection.Normalize();
		
		
	if (EnemyRef->ChooseRightSide)
	{
	EnemyRef->ChooseRightSide=false;
		ToSortDirection*=-1;

	}
	else
	{
		EnemyRef->ChooseRightSide=true;
	}
		
		ToSortDirection+=EnemyRef->GetActorForwardVector();
		ToSortDirection.Normalize();
		
	TArray<FVector> Results=EnemyRef->ReultPoints;

		
	FVector EnemyLocation=EnemyRef->GetActorLocation();
		
	Results.Sort([&ToSortDirection,&EnemyLocation](const FVector &PointA,const FVector &PointB)
	{

	return	FVector::DotProduct(ToSortDirection,(PointA-EnemyLocation).GetUnsafeNormal())
	>
		FVector::DotProduct(ToSortDirection,(PointB-EnemyLocation).GetUnsafeNormal());

	});
		
		Cast<AAIController>(OwnerComp.GetAIOwner())->GetBlackboardComponent()->SetValueAsVector(FName("MoveToLoc"),Results[0]);

	
	return Super::ExecuteTask(OwnerComp, NodeMemory);
	}
	else
	{
		return  EBTNodeResult::Failed;
	}
}
