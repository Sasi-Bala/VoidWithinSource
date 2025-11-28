// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "RotorHipsShootNotify.generated.h"

class AVoidWithinCharacter;
/**
 * 
 */
UCLASS()
class VOIDWITHIN_API URotorHipsShootNotify : public UAnimNotify
{
	GENERATED_BODY()
	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;

/*public:
	USkeletalMeshComponent* MeshCompRef;
	AVoidWithinCharacter* PlayerRef;
	void CalculateTargetLocation();
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float ProjectileSpeed;

	float TotalLoopCount;

	UPROPERTY(ed)
	FName ProjectileSpawnLocation;

	UPROPERTY(EditAnywhere)
	TSubclassOf<AActor> ProjectileBP;

	AEnemyProjectileBase *ProjectleRef;*/
};
