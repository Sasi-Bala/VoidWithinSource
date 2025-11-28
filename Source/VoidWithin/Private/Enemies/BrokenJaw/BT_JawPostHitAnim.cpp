// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/BrokenJaw/BT_JawPostHitAnim.h"

#include "AIController.h"
#include "KismetAnimationLibrary.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Enemies/BrokenJaw/BrokenJaw.h"
#include "Kismet/GameplayStatics.h"

EBTNodeResult::Type UBT_JawPostHitAnim::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	Cont=Cast<AAIController>(OwnerComp.GetOwner());
	ABrokenJaw* BrokenJawRef=Cast<ABrokenJaw>(Cont->GetPawn());
	ACharacter* Player=UGameplayStatics::GetPlayerCharacter(GetWorld(),0);
	Cont->GetBlackboardComponent()->SetValueAsBool(FName("SkipTurnAnimation"),false);
	
	
	float Angle= UKismetAnimationLibrary::CalculateDirection(Player->GetActorLocation()-BrokenJawRef->GetActorLocation(),BrokenJawRef->GetActorRotation());
	if (Angle>=60&&Angle<90)
	{
		setAnimationOnBB(Turn90R);
	}
	else if (Angle>=90&&Angle<180)
	{
		setAnimationOnBB(Turn180R);
	}
	else if (Angle<=-60&&Angle>-90)
	{
		setAnimationOnBB(Turn90L);
	}
	else if (Angle<=-90&&Angle>-180)
	{
		setAnimationOnBB(Turn180L);
	}
	else
	{
		Cont->GetBlackboardComponent()->SetValueAsBool(FName("SkipTurnAnimation"),true);
	}

	return Super::ExecuteTask(OwnerComp, NodeMemory);
}

void UBT_JawPostHitAnim::setAnimationOnBB(UAnimMontage* ToChangeMontage)
{
	
Cont->GetBlackboardComponent()->SetValueAsObject(FName("TurnAnimation"),ToChangeMontage);
	
}
