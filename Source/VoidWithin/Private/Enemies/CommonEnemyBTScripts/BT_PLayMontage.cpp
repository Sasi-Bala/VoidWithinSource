// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/CommonEnemyBTScripts/BT_PLayMontage.h"

#include "AIController.h"
#include "PlayMontageCallbackProxy.h"
#include "GameFramework/Character.h"

EBTNodeResult::Type UBT_PLayMontage::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	TreeRef=&OwnerComp;
	ControllerCharacter = Cast<ACharacter>(OwnerComp.GetAIOwner()->GetPawn());
	MontageCallbackProxy=UPlayMontageCallbackProxy::CreateProxyObjectForPlayMontage(ControllerCharacter->GetMesh(),MontageToPlay);
	MontageCallbackProxy->OnCompleted.AddDynamic(this,&UBT_PLayMontage::MontageCompleted);
//	MontageCallbackProxy->OnInterrupted.AddDynamic(this,&UBT_PLayMontage::MontageCompleted);
	float Duration=ControllerCharacter->GetMesh()->GetAnimInstance()->Montage_Play(MontageToPlay);
	Duration-=FinishEarlyOffset;
	GetWorld()->GetTimerManager().SetTimer(MontageHandle,this,&UBT_PLayMontage::AnimationDonePlaying,Duration);
	return EBTNodeResult::InProgress;
}

void UBT_PLayMontage::AnimationDonePlaying()
{
	
	
	MontageHandle.Invalidate();
	if (GetWorld()->GetTimerManager().IsTimerActive(MontageHandle))
	{
		GetWorld()->GetTimerManager().ClearTimer(MontageHandle);
	}
    FinishLatentTask(*TreeRef, EBTNodeResult::Succeeded);
}

void UBT_PLayMontage::MontageCompleted(FName NotifyName)
{
	FinishLatentTask(*TreeRef,EBTNodeResult::Succeeded);
}
