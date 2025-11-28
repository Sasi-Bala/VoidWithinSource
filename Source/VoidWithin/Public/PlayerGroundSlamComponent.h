// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PlayerGroundSlamComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class VOIDWITHIN_API UPlayerGroundSlamComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UPlayerGroundSlamComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	bool GroundSlamIsActive=true;

	void BeginGroundSlam();

	bool OnGroundSlam=false;

	bool bIsOnCoolDown=false;
	FTimerHandle CoolDownResetHandle;
	void ResetCoolDown();
	UPROPERTY(EditAnywhere)
	float CoolDownTime=1.f;
		
};
