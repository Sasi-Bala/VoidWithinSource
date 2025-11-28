// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AC_SteamCopterDashComponent.generated.h"


class UNiagaraComponent;
class UNiagaraSystem;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class VOIDWITHIN_API UAC_SteamCopterDashComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UAC_SteamCopterDashComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	bool CanDash=true;


UPROPERTY(EditAnywhere)
	UCurveFloat* DashTimeCurve;
	FVector RotatedVector;
	UPROPERTY(EditAnywhere)
	float SideLaunchStopTime=0.3f;
	UPROPERTY(EditAnywhere)
	float SideLaunchSpeed=3500.f;

	void ResumeDashCounter();

	UPROPERTY(BlueprintReadWrite)
	UNiagaraComponent* LeftThruster;
	UPROPERTY(BlueprintReadWrite)
	UNiagaraComponent* RightThruster;

	bool ChoseLeft=false;

	bool IsOnCoolDown=false;

	UPROPERTY(EditAnywhere)
	float DashCoolDownTime=0.5f;

	UPROPERTY(EditAnywhere)
		float AngleClamp=90.f;

	UPROPERTY(EditAnywhere)
	UAnimMontage* HeavyFireMontage;
	
	void StartDash(FVector DirectionToPlayer);
	
	void LaunchCharacterToSide();
	
	void StopDash();
	
	FTimerHandle CounterHandle;

	float Alpha=0;
	float Time=0;
	void IncreaseTimeCallBack();

	void ForceResetDash();

	
		
};
