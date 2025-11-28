// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/FlamePouch/BTS_FlamePouchCheckPlayerLOS.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"

void UBTS_FlamePouchCheckPlayerLOS::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	
	
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

TargetLoc=OwnerComp.GetAIOwner()->GetBlackboardComponent()->GetValueAsVector(TargetLocKey.SelectedKeyName);
	TargetLoc+=FVector(0,0,800);
	FVector PlayerLoc;

	
	if (	UGameplayStatics::GetPlayerCharacter(GetWorld(),0))
PlayerRef=	UGameplayStatics::GetPlayerCharacter(GetWorld(),0);

	if (PlayerRef)
		PlayerLoc=PlayerRef->GetActorLocation()+PlayerRef->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
		ETraceTypeQuery Channel=ETraceTypeQuery::TraceTypeQuery1;
	FHitResult Hit;

	TArray<AActor*> ActorsToIgnore;
	AActor* MyPawn = OwnerComp.GetAIOwner() ? OwnerComp.GetAIOwner()->GetPawn() : nullptr;
	if (MyPawn)
	{
		ActorsToIgnore.Add(MyPawn);
	}
UKismetSystemLibrary::LineTraceSingle(GetWorld(),PlayerLoc,TargetLoc,Channel,false,ActorsToIgnore,EDrawDebugTrace::None,Hit,true);
	if (Hit.IsValidBlockingHit())
{
		
	OwnerComp.GetAIOwner()->GetBlackboardComponent()->SetValueAsBool(LOSKey.SelectedKeyName,false);
		OwnerComp.GetAIOwner()->GetBlackboardComponent()->SetValueAsBool(ChosenToMoveToPlayerKey.SelectedKeyName,true);
}
	else
	{
		OwnerComp.GetAIOwner()->GetBlackboardComponent()->SetValueAsBool(LOSKey.SelectedKeyName,true);
	}
	
}
