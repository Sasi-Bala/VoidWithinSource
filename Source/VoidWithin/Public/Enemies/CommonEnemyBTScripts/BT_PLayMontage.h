// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BT_PLayMontage.generated.h"

class UPlayMontageCallbackProxy;
/**
 * 
 */
UCLASS()
class VOIDWITHIN_API UBT_PLayMontage : public UBTTaskNode
{
	GENERATED_BODY()

public:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
UPROPERTY(EditAnywhere)
	float FinishEarlyOffset=0;

	ACharacter* ControllerCharacter;
	FTimerHandle MontageHandle;
	void AnimationDonePlaying();
	UBehaviorTreeComponent* TreeRef;


	UPlayMontageCallbackProxy* MontageCallbackProxy;

	UFUNCTION(	)
	void MontageCompleted(FName NotifyName);
	
	UPROPERTY(EditAnywhere)
	UAnimMontage* MontageToPlay;
};
