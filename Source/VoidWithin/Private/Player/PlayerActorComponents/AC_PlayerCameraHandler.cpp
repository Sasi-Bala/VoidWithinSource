// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/PlayerActorComponents/AC_PlayerCameraHandler.h"

#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Player/PlayerActorComponents/AC_PlayerMovementStateHandler.h"
#include "Player/PlayerActorComponents/AC_PlayerWallRunComponent.h"
#include "VoidWithin/VoidWithinCharacter.h"

// Sets default values for this component's properties
UAC_PlayerCameraHandler::UAC_PlayerCameraHandler()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UAC_PlayerCameraHandler::BeginPlay()
{
	Super::BeginPlay();
	PlayerRef=Cast<AVoidWithinCharacter>(GetOwner());
	PlayerMovementComponent=PlayerRef->GetCharacterMovement();
	
	
	// ...
	
}


// Called every frame
void UAC_PlayerCameraHandler::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	
	if (PlayerRef)
	{
		if (PlayerRef->MovementStateHandler->CurrentState==PlayerMovementStates::WallRunning)
		if (PlayerRef->WallRunComponent->bWallRunning)
		{
			if (PlayerRef->WallRunComponent->WallOnRightSide)
			{
				TargetRollValue=-10;
			}
			else
			{
				TargetRollValue=10;
			}
		}
	
		else
		{
			TargetRollValue=0;
		}
		else if (PlayerRef->MovementStateHandler->CurrentState==PlayerMovementStates::Sliding)
		{
			TargetRollValue=-20;
		}
		else if (PlayerRef->MovementStateHandler->CurrentState==PlayerMovementStates::Walking||PlayerRef->MovementStateHandler->CurrentState==PlayerMovementStates::Jumping||PlayerRef->MovementStateHandler->CurrentState==PlayerMovementStates::Grapling)
		{
			TargetRollValue=0;
		}



		
		float CurrentRollValue=PlayerRef->GetFollowCamera()->GetRelativeRotation().Roll;
        	CurrentRollValue=FMath::FInterpTo(CurrentRollValue,TargetRollValue,GetWorld()->GetDeltaSeconds(),InterpSpeed);
		PlayerRef->GetFollowCamera()->SetRelativeRotation(FRotator(0,0,CurrentRollValue));
	}

	// ...
}

