// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BT_BrokenJaw_FireAtPlayer.generated.h"

class ABrokenJaw;
/**
 * 
 */
UCLASS()
class VOIDWITHIN_API UBT_BrokenJaw_FireAtPlayer : public UBTTaskNode
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere)
	UAnimMontage* SingleFireMontage;
	
public:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	ABrokenJaw* BrokenJawRef;
	void FireAtPlayerSingle();
	FTimerHandle SingleFireHandle;
	UBehaviorTreeComponent *TreeRef;
	void SingleFireCallBack();

	UPROPERTY(EditAnywhere)
	float MinDelay;
	UPROPERTY(EditAnywhere)
	float MaxDelay;
};
