// Fill out your copyright notice in the Description page of Project Settings.


#include "PickUpsCollectorForCheckPoints.h"

#include "Kismet/KismetSystemLibrary.h"
#include "Player/PickUps/V2_PlayerPickUpBase.h"
#include "WorldActors/CheckPoints/CheckPoint_Base.h"



void UPickUpsCollectorForCheckPoints::BeginPlay()
{
	Super::BeginPlay();

	ACheckPoint_Base* CheckPoint = Cast<ACheckPoint_Base>(GetOwner());
	
	if (CheckPoint)
	{

		const  TArray<TEnumAsByte<EObjectTypeQuery> >  TraceObjs={EObjectTypeQuery::ObjectTypeQuery12};
		TArray<FHitResult> HitResults;

		UKismetSystemLibrary::BoxTraceMultiForObjects(GetWorld(),this->GetComponentLocation(),this->GetComponentLocation(),this->GetScaledBoxExtent(),this->GetComponentRotation(),
				TraceObjs,false,TArray<AActor*>{GetOwner()},EDrawDebugTrace::ForDuration,HitResults,true);

		for (const FHitResult& Hit : HitResults)
		{
			
			AV2_PlayerPickUpBase* PickUp = Cast<AV2_PlayerPickUpBase>(Hit.GetActor());
			CheckPoint->PickUpsReference.Add(Hit.GetActor()->GetActorLocation(),PickUp);
			CheckPoint->PickUpsBehindThisCheckPoint.Add(PickUp)	;
			
		}
	
	}
}

UPickUpsCollectorForCheckPoints::UPickUpsCollectorForCheckPoints()
{
	this->SetCollisionEnabled(ECollisionEnabled::Type::NoCollision);
}
