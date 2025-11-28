// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/BrokenJaw/S_BrokenJawCheckLOS.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Enemies/BrokenJaw/BrokenJaw.h"
#include "Kismet/GameplayStatics.h"

void US_BrokenJawCheckLOS::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);
	OwnerComp.GetBlackboardComponent()->SetValueAsObject(FName("Target"),UGameplayStatics::GetPlayerPawn(GetWorld(),0));
	PlayerRef=Cast<AActor>(OwnerComp.GetBlackboardComponent()->GetValueAsObject(FName("Target")));
	AAIController *Cont=Cast<AAIController>(OwnerComp.GetOwner());
	BrokenJawRef=Cast<ABrokenJaw>(Cont->GetPawn());
	FVector LosLocation=BrokenJawRef->GetMesh()->GetSocketLocation(FName("head"));
	FVector PlayerLoc= PlayerRef->GetActorLocation();
		ETraceTypeQuery TraceChannes={TraceTypeQuery1};
		FHitResult Hit;
	UKismetSystemLibrary::LineTraceSingle(GetWorld(),LosLocation,PlayerLoc,TraceChannes,false,TArray<AActor*>{BrokenJawRef},EDrawDebugTrace::None,Hit,true);
	if (Hit.GetActor()==PlayerRef)
	{
		
		OwnerComp.GetBlackboardComponent()->SetValueAsBool(FName("Los"),true);
		NoLosCount=0;
	}
	else
	{
		/*NoLosCount++;
		if (NoLosCount>NoLosMaxCount)
		{*/
		OwnerComp.GetBlackboardComponent()->SetValueAsBool(FName("Los"),false);
		/*NoLosCount=0;
		}*/
	}
}
