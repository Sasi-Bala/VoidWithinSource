// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "NotifyStateSphereTraceEnemy.generated.h"

/**
 * 
 */
UCLASS()
class VOIDWITHIN_API UNotifyStateSphereTraceEnemy : public UAnimNotifyState
{
	GENERATED_BODY()
	virtual void NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime, const FAnimNotifyEventReference& EventReference) override;
public:
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypesToTrace={EObjectTypeQuery::ObjectTypeQuery1};
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float DamageAmount=0;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	bool DrawDebug=false;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float TraceRadius=30;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	FName TraceStartSocketName=FName("TraceStartSocketName");
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	FName TraceEndSocketName=FName("TraceEndSocketName");
};
