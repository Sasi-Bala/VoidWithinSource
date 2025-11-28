// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTService.h"
#include "BTS_CheckLosEnemyBase.generated.h"

class AVoidWithinCharacter;
/**
 * 
 */
UCLASS()
class VOIDWITHIN_API UBTS_CheckLosEnemyBase : public UBTService
{
	GENERATED_BODY()
protected:
	virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

	AVoidWithinCharacter* PlayerRef;
	ACharacter* PlayerCharacterRef;
	FVector TargetLoc;

	UPROPERTY(EditAnywhere)
	float PlayerHeightOffsetFromEye=0;
	
	//UPROPERTY(EditAnywhere)
	//FName EyeSocketName="Eye";

	UPROPERTY(EditAnywhere)
	bool DrawDebug=false;

	UPROPERTY(EditAnywhere)
	float TargetLocZOffset=800;
	
	UPROPERTY(EditAnywhere)
	FBlackboardKeySelector TargetLocKey;
	
	UPROPERTY(EditAnywhere)
	FBlackboardKeySelector LOSKey;
	
};
