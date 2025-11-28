// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/Common_BT_Service/BTS_CheckLosEnemyBase.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"

void UBTS_CheckLosEnemyBase::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	
	
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

	if (Cast<AActor>(OwnerComp.GetAIOwner()->GetBlackboardComponent()->GetValueAsObject(TargetLocKey.SelectedKeyName)))
	{
		TargetLoc=Cast<AActor>(OwnerComp.GetAIOwner()->GetBlackboardComponent()->GetValueAsObject(TargetLocKey.SelectedKeyName))->GetActorLocation();
	}
	else
	{
	TargetLoc=OwnerComp.GetAIOwner()->GetBlackboardComponent()->GetValueAsVector(TargetLocKey.SelectedKeyName);
	}
	TargetLoc+=FVector(0,0,TargetLocZOffset);
	FVector PlayerLoc;

	
	if (	UGameplayStatics::GetPlayerCharacter(GetWorld(),0))
		PlayerCharacterRef=	UGameplayStatics::GetPlayerCharacter(GetWorld(),0);

	if (PlayerCharacterRef)
		PlayerLoc=PlayerCharacterRef->GetActorLocation()+PlayerCharacterRef->GetCapsuleComponent()->GetScaledCapsuleHalfHeight()+PlayerHeightOffsetFromEye;
	ETraceTypeQuery Channel=ETraceTypeQuery::TraceTypeQuery1;
	FHitResult Hit;

	TArray<AActor*> ActorsToIgnore;
	AActor* MyPawn = OwnerComp.GetAIOwner() ? OwnerComp.GetAIOwner()->GetPawn() : nullptr;
	if (MyPawn)
	{
		ActorsToIgnore.Add(MyPawn);
	}
	UKismetSystemLibrary::LineTraceSingle(GetWorld(),PlayerLoc,TargetLoc,Channel,false,ActorsToIgnore,DrawDebug?EDrawDebugTrace::ForDuration:EDrawDebugTrace::None,Hit,true);

	if (Hit.IsValidBlockingHit())
	{
		
		OwnerComp.GetAIOwner()->GetBlackboardComponent()->SetValueAsBool(LOSKey.SelectedKeyName,false);
	}
	else
	{
		OwnerComp.GetAIOwner()->GetBlackboardComponent()->SetValueAsBool(LOSKey.SelectedKeyName,true);
	}
	
}
