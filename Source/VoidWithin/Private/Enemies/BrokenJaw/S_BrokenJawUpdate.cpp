// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/BrokenJaw/S_BrokenJawUpdate.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Enemies/BrokenJaw/BrokenJawEnums.h"
#include "Kismet/GameplayStatics.h"

void US_BrokenJawUpdate::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);
	OwnerComp.GetBlackboardComponent()->SetValueAsObject(FName("Target"),UGameplayStatics::GetPlayerPawn(GetWorld(),0));
	Player=Cast<AActor>(OwnerComp.GetBlackboardComponent()->GetValueAsObject(FName("Target")));
	AAIController *Cont=Cast<AAIController>(OwnerComp.GetOwner());
	BrokenJawRef=Cast<ABrokenJaw>(Cont->GetPawn());
	
	if (BrokenJawRef)
	{
		
	
		if (Player)
		{
			Distance= FVector::DistSquared(Player->GetActorLocation(),OwnerComp.GetOwner()->GetActorLocation());
			if (Distance<BrokenJawRef->MeleeDistance)
			{
				OwnerComp.GetBlackboardComponent()->SetValueAsEnum(FName("BrokenJawRange"),0);
			}
			else
			{
				OwnerComp.GetBlackboardComponent()->SetValueAsEnum(FName("BrokenJawRange"),1);
		
			}
			const UEnum* EnumPtr = FindObject<UEnum>(ANY_PACKAGE, TEXT("BrokenJawRange"), true);
			uint8 RangeValue=OwnerComp.GetBlackboardComponent()->GetValueAsEnum(FName("BrokenJawRange"));
			int32 val=static_cast<int32>(RangeValue);
			FString EnumString = EnumPtr->GetNameStringByIndex(val);
	
			GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, EnumString);
		}
		else
		{
			GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, FString("Not valid"));
		}
	}
	else
	{
	
	//	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, name);
	}
}
