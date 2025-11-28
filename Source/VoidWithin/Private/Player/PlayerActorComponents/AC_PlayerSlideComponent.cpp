// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/PlayerActorComponents/AC_PlayerSlideComponent.h"

#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Player/PlayerActorComponents/AC_PlayerMovementStateHandler.h"
#include "Player/UI/PlayerHud.h"
#include "VoidWithin/VoidWithinCharacter.h"

// Sets default values for this component's properties
UAC_PlayerSlideComponent::UAC_PlayerSlideComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UAC_PlayerSlideComponent::BeginPlay()
{
	Super::BeginPlay();
	PlayerRef=Cast<AVoidWithinCharacter>(GetOwner());
	
}

void UAC_PlayerSlideComponent::BeginSlide()
{
	if (IsSlideActive&&CanSlide)
	{
	InitalSpeed=PlayerRef->GetCharacterMovement()->GetLastUpdateVelocity().Length();
	 OriginalCapsuleHalfHeight=PlayerRef->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
	if (IsOnGroundForSlide&&(PlayerRef->GetCharacterMovement()->GetLastUpdateVelocity().Length()!=0))
	{
		float Dot=FVector::DotProduct(PlayerRef->GetActorUpVector(),HitResult.Normal);
		float SlopFactor;
		float UpSlopeFactor;
		
		SlopFactor=UKismetMathLibrary::MapRangeClamped(Dot,0,1,SlopeSpeedMultiplier,1);
		UpSlopeFactor=UKismetMathLibrary::MapRangeClamped(Dot,0,1,UpSlopePenalty,0);
		
		if (HitResult.ImpactPoint.Z-ForwardHit.ImpactPoint.Z<0)
		{
		SlopFactor=1;
		}
		else
		{
			UpSlopeFactor=0;
		}
		
		InitalSpeed=PlayerRef->GetCharacterMovement()->GetLastUpdateVelocity().Length();

		
		float SpeedMultiplier=UKismetMathLibrary::MapRangeClamped(PlayerRef->GetCharacterMovement()->GetLastUpdateVelocity().Length(),
			MinSlideSpeedCap,MaxSlideSpeedCap,MaxSpeedMultiplier,MinSpeedMulitplier);
		
		StartSlideSpeed=SpeedMultiplier*InitalSpeed*SlopFactor;
		StartSlideSpeed-=UpSlopeFactor;
		FTimerHandle InvalidateLastSlideHandle;
		SlideCountDown=0;

		PlayerRef->MovementStateHandler->ChangeMovementState(PlayerMovementStates::Sliding);
		
		if (PlayerRef->MovementVector.X==0&&PlayerRef->MovementVector.Y<0)
		{
			SlideDirection=-1*PlayerRef->GetActorForwardVector();
		}
		else if (PlayerRef->MovementVector.X==0&&PlayerRef->MovementVector.Y>0)
		{
			SlideDirection=PlayerRef->GetActorForwardVector();

		}
		
		else if (PlayerRef->MovementVector.X>0&&PlayerRef->MovementVector.Y>0)
		{
			SlideDirection=PlayerRef->GetActorRightVector()+PlayerRef->GetActorForwardVector();
		}
		else if (PlayerRef->MovementVector.X<0&&PlayerRef->MovementVector.Y>0)
		{
			SlideDirection=-1*PlayerRef->GetActorRightVector()+PlayerRef->GetActorForwardVector();
		}
		else if (PlayerRef->MovementVector.X>0&&PlayerRef->MovementVector.Y<0)
		{
			SlideDirection=PlayerRef->GetActorRightVector()+(-1*PlayerRef->GetActorForwardVector());
		}
		else if (PlayerRef->MovementVector.X<0&&PlayerRef->MovementVector.Y<0)
		{
			SlideDirection=(-1*PlayerRef->GetActorRightVector())+(-1*PlayerRef->GetActorForwardVector());
		}
		else if (PlayerRef->MovementVector.X>0&&PlayerRef->MovementVector.Y==0)
		{
			SlideDirection=PlayerRef->GetActorRightVector();
		}
		else if (PlayerRef->MovementVector.X<0&&PlayerRef->MovementVector.Y==0)
		{
			SlideDirection=-1*PlayerRef->GetActorRightVector();
		}
	
		
		
		
		
		//SlideDirection=PlayerRef->GetActorForwardVector();
		DownTraceOffsetWhileSliding=120;
		PlayerRef->PlayerHudref->UpdateSlideHud();
		GetWorld()->GetTimerManager().SetTimer(LastSlideHandle,this,&UAC_PlayerSlideComponent::ApplyLastSlideForce,0.005,true);
		GetWorld()->GetTimerManager().SetTimer(CapsuleHeightTimerHandle,this,&UAC_PlayerSlideComponent::HandleCapsuleHeight,0.005,true);

		GetWorld()->GetTimerManager().SetTimer(InvalidateLastSlideHandle,this,&UAC_PlayerSlideComponent::StopSlide,TotalSlideTime,false);
		
	}


	}
}






void UAC_PlayerSlideComponent::StopSlide()
{
	DownTraceOffsetWhileSliding=0;
	GetWorld()->GetTimerManager().ClearTimer(LastSlideHandle);
	if (LastSlideHandle.IsValid())
	LastSlideHandle.Invalidate();
	CanSlide=true;
	if (PlayerRef->MovementStateHandler->CurrentState==PlayerMovementStates::Sliding)
	{
		PlayerRef->MovementStateHandler->CurrentState=PlayerMovementStates::Walking;
	}
	
	PlayerRef->GetCapsuleComponent()->SetCapsuleHalfHeight(OriginalCapsuleHalfHeight);
}

void UAC_PlayerSlideComponent::ApplyLastSlideForce()
{
	
	StartSlideSpeed=FMath::FInterpTo(StartSlideSpeed,EndSlideSpeed,GetWorld()->GetDeltaSeconds(),SpeedDecreaseRate);
	CanSlide=false;
	PlayerRef->GetCharacterMovement()->Launch(SlideDirection*StartSlideSpeed);

	float PlayerZLoc;
	
	if (HitResult.IsValidBlockingHit())
	{
	PlayerZLoc=	CurrentCapsuleHalfHeight+HitResult.ImpactPoint.Z;
	}
	else
	{

		PlayerZLoc=FMath::FInterpTo(PlayerRef->GetActorLocation().Z,
			CurrentCapsuleHalfHeight+HitResult.TraceEnd.Z,GetWorld()->GetDeltaSeconds(),2.f);
	}
	PlayerRef->SetActorLocation(FVector(PlayerRef->GetActorLocation().X,PlayerRef->GetActorLocation().Y,PlayerZLoc),true);
	

}


void UAC_PlayerSlideComponent::HandleCapsuleHeight()
{
SlideCountDown+=0.005;

	float Alpha=UKismetMathLibrary::MapRangeClamped(SlideCountDown,0,TotalSlideTime,0,1);
	
	float CapsuleHeightMultiplier= (CapsuleHeightCurve)->GetFloatValue(Alpha);
	CurrentCapsuleHalfHeight= (CapsuleHeightCurve)->GetFloatValue(Alpha);
	PlayerRef->GetCapsuleComponent()->SetCapsuleHalfHeight(OriginalCapsuleHalfHeight*CapsuleHeightMultiplier);
	if (Alpha>=1)
	{
		GetWorld()->GetTimerManager().ClearTimer(CapsuleHeightTimerHandle);
		if (CapsuleHeightTimerHandle.IsValid())
			CapsuleHeightTimerHandle.Invalidate();
	}
	
}

void UAC_PlayerSlideComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	TArray<TEnumAsByte<EObjectTypeQuery>> TraceObjs={ObjectTypeQuery1};
	UKismetSystemLibrary::LineTraceSingleForObjects(GetWorld(),PlayerRef->GetActorLocation(),
		PlayerRef->GetActorLocation()+(-1*PlayerRef->GetActorUpVector()*((PlayerRef->GetCapsuleComponent()->GetScaledCapsuleHalfHeight()*1.5)+DownTraceOffsetWhileSliding)),
		TraceObjs,false,TArray<AActor*>{PlayerRef},
		EDrawDebugTrace::None,HitResult,true);
	
	

	HitResult.IsValidBlockingHit()?PlayerGroundLoction=HitResult.ImpactPoint:PlayerGroundLoction=HitResult.TraceEnd;
	
	
	if (HitResult.bBlockingHit)
	{
		IsOnGroundForSlide=true;
		
	UKismetSystemLibrary::LineTraceSingleForObjects(GetWorld(),PlayerRef->GetActorLocation()+(PlayerRef->GetActorForwardVector()*250),
		(PlayerRef->GetActorLocation()+(PlayerRef->GetActorForwardVector()*250))+PlayerRef->GetActorUpVector()*-500,TraceObjs,
		false,TArray<AActor*>{PlayerRef},EDrawDebugTrace::None,ForwardHit,true);
		ForwardHit.IsValidBlockingHit()?ForwardImpactPoint=ForwardHit.ImpactPoint:ForwardImpactPoint=ForwardHit.TraceEnd;
	}
	else
	{
		IsOnGroundForSlide=false;
	}
	
}


