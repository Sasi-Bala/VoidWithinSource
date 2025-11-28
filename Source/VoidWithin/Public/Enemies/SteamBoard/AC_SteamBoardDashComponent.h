// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AC_SteamBoardDashComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FDashEnded);

class AAIController;
class ASteamBoard;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class VOIDWITHIN_API UAC_SteamBoardDashComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UAC_SteamBoardDashComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	


public:
	ASteamBoard* EnemyRef;
	UPROPERTY(BlueprintAssignable)
	FDashEnded DashEndedDele;

	UPROPERTY(BlueprintAssignable)
	FDashEnded DashStarted;
	
	UPROPERTY(EditAnywhere)
	float DistanceToDash=1500.0f;


	UPROPERTY(EditAnywhere)
	float DashDistance=1500.f;
	
	float SQ_DistanceToDash;
	FTimerHandle TickHandle;

	void CheckDistance();

	UPROPERTY(EditAnywhere)
	UAnimMontage* DashMontage;

	void ResetDash();

	void MontageEnded();
	

	void DashEnded();
	AAIController* Controller;
	bool bCanDash=true;

	UPROPERTY(EditAnywhere)
	float DashEndTime=1.0f;

	
	UPROPERTY(EditAnywhere)
	float DashCoolDownTime=1.f;

	
	UPROPERTY(EditAnywhere)
	float TickRate=0.1f;


	
public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
