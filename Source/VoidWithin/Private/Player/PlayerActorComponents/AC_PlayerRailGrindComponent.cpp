// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/PlayerActorComponents/AC_PlayerRailGrindComponent.h"

#include "Components/CapsuleComponent.h"
#include "Components/SplineComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Player/PlayerActorComponents/AC_PlayerDash.h"
#include "Player/PlayerActorComponents/AC_PlayerMovementStateHandler.h"
#include "VoidWithin/VoidWithinCharacter.h"
#include "WorldActors/Rail.h"

// Sets default values for this component's properties
UAC_PlayerRailGrindComponent::UAC_PlayerRailGrindComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UAC_PlayerRailGrindComponent::BeginPlay()
{
	Super::BeginPlay();
	PlayerRef=Cast<AVoidWithinCharacter>(GetOwner());
	PlayerMovementComponent=PlayerRef->GetCharacterMovement();
	// ...
	
}


// Called every frame
void UAC_PlayerRailGrindComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	

	// ...
}

void UAC_PlayerRailGrindComponent::BeginRailGrind(AActor* RailActor)
{
	if (IsRailGrindActive&&PlayerRef->GetCharacterMovement()->IsFalling())
	{
		if (PlayerRef->MovementStateHandler->CurrentState==PlayerMovementStates::Dashing)
		{
			InitalSpeed=PlayerRef->PlayerDashComponent->OldVeocity.Length();
		}
		else
		{
			InitalSpeed=PlayerMovementComponent->GetLastUpdateVelocity().Length();
		}
		
		RailRef=Cast<ARail>(RailActor);
	RailSplineRef=RailRef->RailSpline;
	TotalTimeWithDistance=RailSplineRef->GetSplineLength();
	PlayerInForwardDir=CheckPlayerStartingDirection();
		
	GetWorld()->GetTimerManager().SetTimer(RailGrindForceHandle,this,&UAC_PlayerRailGrindComponent::ApplyRailGrindForce,0.001,true);
	}
	else
	{
		StopRailGrind();
	}
}

bool UAC_PlayerRailGrindComponent::CheckPlayerStartingDirection()
{
	FVector Loc=	RailSplineRef->FindLocationClosestToWorldLocation(PlayerRef->GetActorLocation(),ESplineCoordinateSpace::World);
	float Distance=RailSplineRef->GetDistanceAlongSplineAtLocation(Loc,ESplineCoordinateSpace::World);
	float Time=RailSplineRef->GetTimeAtDistanceAlongSpline(Distance);
	FVector Tanget=RailSplineRef->GetTangentAtTime(Time,ESplineCoordinateSpace::World);
	Tanget.Normalize();
	float Dot=FVector::DotProduct(PlayerRef->GetActorForwardVector(),Tanget);
	return Dot>0? true: false;
	
}

void UAC_PlayerRailGrindComponent::StopRailGrind()
{
	GetWorld()->GetTimerManager().ClearTimer(RailGrindForceHandle);
	PlayerMovementComponent->SetMovementMode(MOVE_Walking);
	PlayerRef->CurrentRailRef=nullptr;
	
}

void UAC_PlayerRailGrindComponent::ApplyRailGrindForce()
{
	float TimeIncrement;
	TimeIncrement=UKismetMathLibrary::MapRangeClamped(PlayerMovementComponent->GetLastUpdateVelocity().Length(),0,1500,0.01,0.1);
	FVector Loc=	RailSplineRef->FindLocationClosestToWorldLocation(PlayerRef->GetActorLocation(),ESplineCoordinateSpace::World);
	float Distance=RailSplineRef->GetDistanceAlongSplineAtLocation(Loc,ESplineCoordinateSpace::World);
	float Time=RailSplineRef->GetTimeAtDistanceAlongSpline(Distance);
	FVector PlayerRailLoction=FMath::VInterpTo(PlayerRef->GetActorLocation(),FVector(PlayerRef->GetActorLocation().X,PlayerRef->GetActorLocation().Y,Loc.Z+PlayerRef->GetCapsuleComponent()->GetScaledCapsuleHalfHeight()),
	GetWorld()->GetDeltaSeconds(),2);
	PlayerRef->SetActorLocation(PlayerRailLoction);
	Time+=PlayerInForwardDir?0.01:-0.01;
	FVector Tanget=RailSplineRef->GetTangentAtTime(Time,ESplineCoordinateSpace::World);
	Tanget.Normalize();
	if (!PlayerInForwardDir)
		Tanget*=-1;
	InitalSpeed=FMath::FInterpTo(InitalSpeed,MaxRailSpeed,GetWorld()->GetDeltaSeconds(),RailInterpSpeed);
	PlayerMovementComponent->SetMovementMode(MOVE_Flying);
	

	PlayerRef->MovementStateHandler->ChangeMovementState(PlayerMovementStates::Grinding);
	PlayerMovementComponent->Launch(Tanget*InitalSpeed);
//	 PlayerRailLoction=FMath::VInterpTo(PlayerRef->GetActorLocation(),FVector(Loc.X,Loc.Y,Loc.Z+PlayerRef->GetCapsuleComponent()->GetScaledCapsuleHalfHeight()),
//	GetWorld()->GetDeltaSeconds(),2);
	PlayerRef->SetActorLocation(PlayerRailLoction);

	
	if (PlayerInForwardDir&&Time>=0.98)
		StopRailGrind();
	if (!PlayerInForwardDir&&Time<=0.02)
		StopRailGrind();

	
	
}

bool UAC_PlayerRailGrindComponent::CheckStates()
{
	if (PlayerRef->MovementStateHandler->CurrentState==PlayerMovementStates::Dashing)
		return false;
	else
	{
		return true;
	}
}

	



