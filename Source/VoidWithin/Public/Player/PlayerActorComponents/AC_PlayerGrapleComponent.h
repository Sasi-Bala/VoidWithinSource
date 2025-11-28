// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AC_PlayerGrapleComponent.generated.h"


class UAC_PlayerWallRunComponent;
class UCameraComponent;
class AVoidWithinCharacter;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class VOIDWITHIN_API UAC_PlayerGrapleComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UAC_PlayerGrapleComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void StopGraple();
	UAC_PlayerWallRunComponent* WallRunComponent;
	
	AVoidWithinCharacter* PlayerRef;
	UCameraComponent* CamRef;

	void ResetCoolDown();
	float CoolDownTime=2;

	void ForceCoolDownReset();
	
	bool bIsOnCoolDown=false
		;
	FTimerHandle CoolDownHandle;

	UPROPERTY(EditAnywhere)
	float TraceForValidSurfaceRadius=30.f;
	UPROPERTY(EditAnywhere)
	float TraceForValidSurfaceDistance=3500.f;
	UPROPERTY(EditAnywhere)
	bool DrawDebugTraceForValidSurface=true;
	bool FistTime=false;
	
	FTimerHandle ApplyForceHandle;

	UPROPERTY(EditAnywhere)
	float StrafeForce=1500.f;
	
	void TraceForValidSurface();
	void ApplyForce();
	UPROPERTY(EditAnywhere)
	float CameraForwardForce=1250.f;
	UPROPERTY(EditAnywhere)
	float ForceToTarget=900.f;
	UPROPERTY(EditAnywhere)
	float GrapleDisconnectDistance=500.f;

	float InitialForceMultiplier=0.5;
	float CurrentForceMultiplier;
	float MaxForceMultuplier=3;
	float ForceMultiplierIncreaseRate=2;

	float InitialSpeedFactor;
	
	void BeginGraple();
	FHitResult HitResult;
	FVector ChoseHitLoc;
	bool CanTrace=true;
	bool DisableForce();

	float dot;

	UPROPERTY(EditAnywhere)
	TSubclassOf<AActor> TipLeftCableBP;
	AActor* TipLeftCable;
	AActor* TipRightCable;

	FVector ChosenLocation;

	FVector2d ScreenPoint;

	FVector LastDirectionToPlayer;

	

	float DistanceFromPlayerToChoseLoc;

	float InitalTraceForValidSurfaceDistance;
	
	bool HideHud=false;

	FVector2d ScreenPointProxy;

	float Direction;
	
	float StartDistance;

	float InitalSpeed;

	bool IsGrappleActive=false;

	void StopOtherStates();
	
	UPROPERTY(EditAnywhere)
	TSubclassOf<AActor> BP_MainHookTip;

	UPROPERTY()
	AActor* MainHookTip;

	UFUNCTION(BlueprintCallable)
	void EnableGrapple();
	UFUNCTION(BlueprintCallable)
	void DisableGrapple();



};
