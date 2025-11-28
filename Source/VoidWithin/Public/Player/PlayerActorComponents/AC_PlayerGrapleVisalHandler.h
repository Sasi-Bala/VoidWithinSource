// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AC_PlayerGrapleVisalHandler.generated.h"


class UGrapleLauncherAnimInstace;
class UCableComponent;
class AVoidWithinCharacter;
class UAC_PlayerGrapleComponent;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class VOIDWITHIN_API UAC_PlayerGrapleVisalHandler : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UAC_PlayerGrapleVisalHandler();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void StartGrapple();
	void EndGrapple();

	UPROPERTY()
	UAC_PlayerGrapleComponent *PlayerGrapleComponent;
	UPROPERTY()
	AVoidWithinCharacter* PlayerRef;
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UCableComponent* LeftCable;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UCableComponent* RightCable;

	UPROPERTY(EditAnywhere)
	FName RightTipSpawnLocation="None";

	float ShootStartTime;

	void HideLaunchers();

	FTimerHandle HideLauncherHandle;

	FVector RightTipStartLoc;
	FVector LeftTipStartLoc;

	UGrapleLauncherAnimInstace * LeftLauncherAnimInstance;
	UGrapleLauncherAnimInstace* RightLauncherAnimInstance;
	
	
	AActor* LeftTipActor;

	UPROPERTY(EditAnywhere)
	TSubclassOf<AActor> BP_LeftTipActor;

	FTimerHandle ShootHandle;
	void ShootTips();

	FTimerHandle PullHandle;

	bool IsOnGrapple=false;
	
	void PullTips();
	
	AActor* RightTipActor;

	UPROPERTY(EditAnywhere)
	TSubclassOf<AActor> BP_RightTipActor;

	
		
};
