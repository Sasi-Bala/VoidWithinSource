// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AC_PlayerDash.generated.h"


class UCharacterMovementComponent;
class AVoidWithinCharacter;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class VOIDWITHIN_API UAC_PlayerDash : public UActorComponent
{
	GENERATED_BODY()
public:	
	// Sets default values for this component's properties
	UAC_PlayerDash();

public:	
	// Called when the game starts
	virtual void BeginPlay() override;
	
	UPROPERTY()
	bool CanDash;
	UPROPERTY(EditAnywhere)
	int MaxDashCount=3;
	UPROPERTY(BlueprintReadOnly)
	int AvailableDashCount=1;
	
	UPROPERTY()
	float MaxDashTime;
	UPROPERTY(BlueprintReadOnly)
	float CurrentDashTime;
	UPROPERTY(EditAnywhere)
	float PerDashTimeCost=0.5f;
	UPROPERTY()
	float DashRegenTickRate=0.01f;
	UPROPERTY()
	FTimerHandle DashRegenHandle;
	
	UPROPERTY()
	AVoidWithinCharacter* PlayerRef;
	UPROPERTY()
	UCharacterMovementComponent* PlayerMovementComponent;

	bool CheckStates();
	

	
	UFUNCTION()
	void RegenDash();

	UFUNCTION()
	void StopDash();
	FVector OldVeocity;

	void StopOtherStates();
	
	
public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	UFUNCTION()
	void EngageDash();

	bool IsDashActive=false;
};
