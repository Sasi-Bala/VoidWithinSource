// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "SpawnVFXAtSocket.generated.h"

class UNiagaraSystem;
/**
 * 
 */
UCLASS()
	class VOIDWITHIN_API USpawnVFXAtSocket : public UAnimNotify
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere)
	UNiagaraSystem* VFX;
	UPROPERTY(EditAnywhere)
	FName SocketName;
	UPROPERTY(EditAnywhere)
	bool AutoDestroy=false;
	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation) override;
};
