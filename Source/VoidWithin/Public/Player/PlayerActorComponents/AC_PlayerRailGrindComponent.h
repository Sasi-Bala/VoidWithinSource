// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"

#include "AC_PlayerRailGrindComponent.generated.h"

class USplineComponent;
class ARail;
class UCharacterMovementComponent;
class AVoidWithinCharacter;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class VOIDWITHIN_API UAC_PlayerRailGrindComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UAC_PlayerRailGrindComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void BeginRailGrind(AActor* RailActor);

	float MaxRailSpeed=2500;

	float InitalSpeed;

	AVoidWithinCharacter* PlayerRef;
	 UCharacterMovementComponent* PlayerMovementComponent;

	FTimerHandle RailGrindForceHandle;

	ARail* RailRef;

	USplineComponent* RailSplineRef;

	float TotalTimeWithDistance;

	bool PlayerInForwardDir;

	bool CheckPlayerStartingDirection();
	
	float RailInterpSpeed=0.01;

	void StopRailGrind();
	
	void ApplyRailGrindForce();

	float RotationDotAllowance= 0;
	float MaxAngleDegrees=120;

	bool IsRailGrindActive=false;

	bool CheckStates();
		
};
