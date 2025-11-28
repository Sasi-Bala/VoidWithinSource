// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "ChangeFaceToPlayer.generated.h"

class AEnemyBase;
/**
 * 
 */
UCLASS()
class VOIDWITHIN_API UChangeFaceToPlayer : public UBTTaskNode
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere)
	bool FaceToPlayer;
	UPROPERTY(EditAnywhere)
	bool OverRideOrientationRate;
	UPROPERTY(EditAnywhere)
	float OverRiddenRate;
	AEnemyBase* EnemyBase;
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};
