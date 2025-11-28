// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/PlayerActorComponents/AC_PlayerDash.h"

#include "GameFramework/CharacterMovementComponent.h"
#include "Player/PlayerActorComponents/AC_PlayerGrapleComponent.h"
#include "Player/PlayerActorComponents/AC_PlayerMovementStateHandler.h"
#include "Player/PlayerActorComponents/AC_PlayerRailGrindComponent.h"
#include "Player/PlayerActorComponents/AC_PlayerWallRunComponent.h"
#include "VoidWithin/VoidWithinCharacter.h"

// Sets default values for this component's properties
UAC_PlayerDash::UAC_PlayerDash()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UAC_PlayerDash::BeginPlay()
{
	Super::BeginPlay();
	PlayerRef=Cast<AVoidWithinCharacter>(GetOwner());
	
		PlayerMovementComponent=PlayerRef->GetCharacterMovement();
	
	AvailableDashCount=MaxDashCount;
	MaxDashTime=PerDashTimeCost*MaxDashCount;
	CurrentDashTime=PerDashTimeCost*MaxDashCount;
	// ...
	
}


// Called every frame

void UAC_PlayerDash::StopOtherStates()
{
	PlayerRef->PlayerGrapleComponent->StopGraple();
	PlayerRef->WallRunComponent->StopWallRun();
	PlayerRef->PlayerRailGrindComponent->StopRailGrind();
	
}

void UAC_PlayerDash::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UAC_PlayerDash::EngageDash()
{
	if (IsDashActive)
	{
	if (CheckStates())
	{
	if (CurrentDashTime>=PerDashTimeCost)
	{
		OldVeocity=PlayerMovementComponent->GetLastUpdateVelocity();
		GEngine->AddOnScreenDebugMessage(3,10.f,FColor::Black,FString(TEXT("CALLED")));
		CurrentDashTime-=PerDashTimeCost;
		AvailableDashCount-=1;
		PlayerRef->MovementStateHandler->ChangeMovementState(PlayerMovementStates::Dashing);
		StopOtherStates();

		FVector2d Velocity=PlayerRef->MovementVector;
		Velocity.Normalize();
		
		FVector InputDirection=FVector(Velocity.X,Velocity.Y,0);
		FVector XDirection=InputDirection.X*PlayerRef->GetActorRightVector();
		FVector YDirection=InputDirection.Y*PlayerRef->GetActorForwardVector();
		FVector LaunchDirection= XDirection+YDirection;
		LaunchDirection.Normalize();
		if ( Velocity==FVector2d::ZeroVector)
		{
			LaunchDirection=PlayerRef->GetActorForwardVector();
		}
		PlayerMovementComponent->Launch(FVector(0,0,20));

		
		PlayerMovementComponent->Launch(LaunchDirection*12000);
		FString vel=PlayerMovementComponent->GetLastUpdateVelocity().ToString();
		FTimerHandle PostDashHandle;
		GetWorld()->GetTimerManager().SetTimer(PostDashHandle,this,&UAC_PlayerDash::StopDash,0.09);
		if (DashRegenHandle.IsValid())
		{
			GetWorld()->GetTimerManager().UnPauseTimer(DashRegenHandle);
		}
		else GetWorld()->GetTimerManager().SetTimer(DashRegenHandle,this,&UAC_PlayerDash::RegenDash,DashRegenTickRate,true);
		
	}
	}
	}
}

bool UAC_PlayerDash::CheckStates()
{

	PlayerMovementStates CurrentState=PlayerRef->MovementStateHandler->CurrentState;

	if (CurrentState==PlayerMovementStates::Sliding)
	{
		return false;
	}
	else
	{
		return true;
	}
	
}

void UAC_PlayerDash::RegenDash()
{MaxDashTime=PerDashTimeCost*MaxDashCount;
	if (CurrentDashTime<=MaxDashTime)
	{
		CurrentDashTime+=DashRegenTickRate;
	}
	
	else
	{
		GetWorld()->GetTimerManager().PauseTimer(DashRegenHandle);
	}
	if ((CurrentDashTime>(AvailableDashCount+1)*PerDashTimeCost)&&(AvailableDashCount<MaxDashCount))
	{
			
		AvailableDashCount+=1;
		
	}
}

void UAC_PlayerDash::StopDash()
{
	PlayerMovementComponent->StopMovementImmediately();
	PlayerMovementComponent->Velocity=OldVeocity;
	
}

