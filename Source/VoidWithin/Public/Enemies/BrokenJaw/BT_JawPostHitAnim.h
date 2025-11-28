// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BT_JawPostHitAnim.generated.h"

/**
 * 
 */
UCLASS()
class VOIDWITHIN_API UBT_JawPostHitAnim : public UBTTaskNode
{
	GENERATED_BODY()
public:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	AAIController *Cont;
	UPROPERTY(EditAnywhere)
	UAnimMontage* Turn90R;
	UPROPERTY(EditAnywhere)
	UAnimMontage* Turn90L;
	UPROPERTY(EditAnywhere)
	UAnimMontage* Turn180R;
	UPROPERTY(EditAnywhere)
	UAnimMontage* Turn180L;
void setAnimationOnBB(UAnimMontage* ToChangeMontage);
	
};
