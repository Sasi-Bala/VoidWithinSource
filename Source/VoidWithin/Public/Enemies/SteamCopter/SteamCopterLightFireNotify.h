// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "SteamCopterLightFireNotify.generated.h"
class AVoidWithinCharacter;
class AEnemyProjectileBase;
/**
 * 
 */
UCLASS()
class VOIDWITHIN_API USteamCopterLightFireNotify : public UAnimNotify
{
	GENERATED_BODY()

public:
	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
		const FAnimNotifyEventReference& EventReference) override;

	


	UPROPERTY(EditAnywhere)
	UCurveFloat* InAccuracyCurve;


	
	UPROPERTY(EditAnywhere)
	FName ProjectileSpawnLocation= "LightFireSpawnLocation";
	UPROPERTY(EditAnywhere)
	float ProjectileSpeed=1.0f;
	AVoidWithinCharacter *PlayerRef;
	USkeletalMeshComponent* MeshCompRef;
	
	UPROPERTY(EditAnywhere)
	int TotalLoopCount=1;
	UPROPERTY(EditAnywhere)
	TSubclassOf<AActor> ProjectileBP;
	UPROPERTY(EditAnywhere)
	AEnemyProjectileBase *ProjectleRef;

	FVector CalculateTargetLocation();


	UPROPERTY(EditAnywhere)
	float MaxPlayerSpeed=1500;

	UPROPERTY(EditAnywhere)
	float MaxInaccuracyRadius=200;
	
};
