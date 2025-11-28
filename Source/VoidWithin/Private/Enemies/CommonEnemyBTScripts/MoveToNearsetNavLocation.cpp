// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/CommonEnemyBTScripts/MoveToNearsetNavLocation.h"

#include "AIController.h"
#include "NavigationSystem.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/Character.h"

EBTNodeResult::Type UMoveToNearsetNavLocation::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{	

	AAIController* Controller=Cast<AAIController>(OwnerComp.GetAIOwner());
	ACharacter *EnemyRef=Cast<ACharacter>(Controller->GetPawn());
	FVector StartLoc=EnemyRef->GetActorLocation();

	
	UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(EnemyRef->GetWorld());
	FNavLocation ProjectedLocation;
	NavSys->ProjectPointToNavigation(StartLoc,ProjectedLocation,BoxExtent,&EnemyRef->GetNavAgentPropertiesRef());

	EnemyRef->SetActorLocation(ProjectedLocation.Location+EnemyRef->GetCapsuleComponent()->GetScaledCapsuleHalfHeight());
	

	
	return Super::ExecuteTask(OwnerComp, NodeMemory);
	
}
