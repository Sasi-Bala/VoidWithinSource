// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AC_PlayerJumpComponent.generated.h"


class UAC_PlayerWallRunComponent;
class UAC_PlayerMovementStateHandler;
class AVoidWithinCharacter;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class VOIDWITHIN_API UAC_PlayerJumpComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UAC_PlayerJumpComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	AVoidWithinCharacter* PlayerRef;
	UAC_PlayerMovementStateHandler* MovementStateHandlerRef;
	UAC_PlayerWallRunComponent* WallRunComponentRef;
	void BeginJump();

	float WallRunNormalJumpVel=1200;
	float WallRunForwardJumpVelFactor=1.2;
	
	float WallRunUpJumpVel=850;

	bool LastJumpWasSlideJump=false;

	float NormalJumpVel=1200;

	float MaxSlideJumpForwadVelFactor=1;
	float MinSlideJumpForwadVelFactor=3;
	float SlideJumpUpVel=800;
	
	int MaxJumpCount=1;
	int CurrentJumpCount=0;

	void IncrementJumpCount();
	bool CanJump();
};
