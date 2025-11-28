// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PlayerEnums.h"
#include "Components/ActorComponent.h"
#include "AC_PlayerMovementStateHandler.generated.h"


class AVoidWithinCharacter;
enum class PlayerMovementStates : uint8;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class VOIDWITHIN_API UAC_PlayerMovementStateHandler : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UAC_PlayerMovementStateHandler();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	UPROPERTY(BlueprintReadWrite)
	PlayerMovementStates CurrentState=PlayerMovementStates::Walking;
	
	PlayerMovementStates PreviousState=PlayerMovementStates::Walking;
	
	void ChangeMovementState(PlayerMovementStates ToChangeState);

	AVoidWithinCharacter* PlayerRef;
		
};
