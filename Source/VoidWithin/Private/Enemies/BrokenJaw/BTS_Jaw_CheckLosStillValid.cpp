// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/BrokenJaw/BTS_Jaw_CheckLosStillValid.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Components/CapsuleComponent.h"
#include "Enemies/BrokenJaw/BrokenJaw.h"
#include "Kismet/GameplayStatics.h"

void UBTS_Jaw_CheckLosStillValid::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);
	OwnerComp.GetBlackboardComponent()->SetValueAsObject(FName("Target"),UGameplayStatics::GetPlayerPawn(GetWorld(),0));
	PlayerRef=Cast<AActor>(OwnerComp.GetBlackboardComponent()->GetValueAsObject(FName("Target")));
	AAIController *Cont=Cast<AAIController>(OwnerComp.GetOwner());
	BrokenJawRef=Cast<ABrokenJaw>(Cont->GetPawn());
	FVector LosLocation=Cont->GetBlackboardComponent()->GetValueAsVector(FName("VisibleLoc"))+(BrokenJawRef->GetCapsuleComponent()->GetScaledCapsuleHalfHeight()*2);
	

	FVector PlayerLoc= PlayerRef->GetActorLocation();
	ETraceTypeQuery TraceChannes={TraceTypeQuery1};
	FHitResult Hit;
	UKismetSystemLibrary::LineTraceSingle(GetWorld(),LosLocation,PlayerLoc,TraceChannes,false,TArray<AActor*>{BrokenJawRef},EDrawDebugTrace::None,Hit,true);
	if (Hit.GetActor()==PlayerRef)
	{
		
		OwnerComp.GetBlackboardComponent()->SetValueAsBool(FName("LosStillValid"),true);
		
	}
	else
	{
		
			OwnerComp.GetBlackboardComponent()->SetValueAsBool(FName("LosStillValid"),false);
			
		
	}

	
}
