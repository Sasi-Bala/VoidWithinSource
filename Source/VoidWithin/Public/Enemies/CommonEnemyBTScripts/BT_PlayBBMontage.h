// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BT_PlayBBMontage.generated.h"

class UPlayMontageCallbackProxy;
/**
 * 
 */
UCLASS()
class VOIDWITHIN_API UBT_PlayBBMontage : public UBTTaskNode
{
	GENERATED_BODY()
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	ACharacter* ControllerCharacter;
	FTimerHandle MontageHandle;
	UFUNCTION()
	void AnimationDonePlaying(FName NotifyName);

	UFUNCTION()
	void AnimationInterupted(FName NotifyName);
	


void FinishAnimationEarly();
protected:
	

	UPlayMontageCallbackProxy* PlayMontageCallbackProxy;

	bool CompletedPlaying;

private:
	UBehaviorTreeComponent* TreeRef;
	UPROPERTY()
	UAnimMontage* AnimationToPlay;
	UPROPERTY(EditAnywhere)
	float FinishEarlyOffset;
	UPROPERTY(EditAnywhere)
	FBlackboardKeySelector MontageToPlay;

	
};

