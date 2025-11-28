// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/PlayerActorComponents/AC_PlayerMovementStateHandler.h"

#include "Kismet/KismetSystemLibrary.h"
#include "Player/PlayerActorComponents/AC_PlayerDash.h"
#include "Player/PlayerActorComponents/AC_PlayerGrapleComponent.h"
#include "Player/PlayerActorComponents/AC_PlayerRailGrindComponent.h"
#include "Player/PlayerActorComponents/AC_PlayerSlideComponent.h"
#include "Player/PlayerActorComponents/AC_PlayerWallRunComponent.h"
#include "VoidWithin/VoidWithinCharacter.h"

// Sets default values for this component's properties
UAC_PlayerMovementStateHandler::UAC_PlayerMovementStateHandler()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UAC_PlayerMovementStateHandler::BeginPlay()
{
	Super::BeginPlay();

	PlayerRef=Cast<AVoidWithinCharacter>(GetOwner());
	PlayerRef->WallRunComponent->IsWallRunActive=true;
	PlayerRef->PlayerDashComponent->IsDashActive=true;
	PlayerRef->PlayerGrapleComponent->IsGrappleActive=true;
	PlayerRef->PlayerRailGrindComponent->IsRailGrindActive=true;
	PlayerRef->PlayerSlideComponent->IsSlideActive=true;
	// ...
	
}


// Called every frame
void UAC_PlayerMovementStateHandler::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	// ...
}

void UAC_PlayerMovementStateHandler::ChangeMovementState(PlayerMovementStates ToChangeState)
{
	
	PreviousState=CurrentState;
	CurrentState=ToChangeState;	
	
}

