// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "AN_SpawnProjectileAtPlayer.generated.h"

class AEnemyProjectileBase;
/**
 * 
 */
UCLASS()
class VOIDWITHIN_API UAN_SpawnProjectileAtPlayer : public UAnimNotify
{
	GENERATED_BODY()
	// virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation) override;

public:
	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
		const FAnimNotifyEventReference& EventReference) override;

private:
	UPROPERTY(EditAnywhere)
	TSubclassOf<AEnemyProjectileBase> ProjectileRef;
	AEnemyProjectileBase *SpawnedProjectileBase;
	UPROPERTY(EditAnywhere)
	FName TargetSocketName;
	UPROPERTY(EditAnywhere)
	FName SpawnSocketName="head";
	FRotator LookAtAngle;
	UPROPERTY(EditAnywhere)
	bool EnableGravity=false;
	UPROPERTY(EditAnywhere)
	float GravityScale=1;
	UPROPERTY(EditAnywhere)
	float Speed;
};
