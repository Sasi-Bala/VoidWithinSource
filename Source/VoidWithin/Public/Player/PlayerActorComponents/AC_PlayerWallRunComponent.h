// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AC_PlayerWallRunComponent.generated.h"


class UAC_PlayerGrapleComponent;
class UCameraComponent;
class AVoidWithinCharacter;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class VOIDWITHIN_API UAC_PlayerWallRunComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	AVoidWithinCharacter* PlayerRef;
	UCameraComponent* CamRef;
	// Sets default values for this component's properties
	UAC_PlayerWallRunComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void TraceForWall();
	UPROPERTY(EditAnywhere)
	float WallRunDetectionRadius= 70.f;
	FHitResult HitResult;

	UPROPERTY()
	bool CanTraceForWall=true;

	void ApplyWallRunForce();

	float DetectNoWallTraceOffset=0.1;

	UAC_PlayerGrapleComponent* GrapleComponent;
	UPROPERTY(EditAnywhere)
	float WallRunForce=1000.f;

	UPROPERTY(EditAnywhere)
	float MaxWallRunSpeed=3200.f;

	float ChoosenMaxWallrunSpeed;

	float InterpSpeed=2.5f;
	void StopWallRun();

	void EnableWallRun();
	//float MaxWallRunSpeed=500;

	bool FirstTrace=true;
	float InitialSpeed;
	bool IsWallRunActive=false;
	FHitResult NormalHit;

	bool bWallRunning=false;
	bool WallOnRightSide;
};
