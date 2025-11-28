// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/PlayerActorComponents/AC_PlayerWallRunComponent.h"

#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Player/PlayerActorComponents/AC_PlayerGrapleComponent.h"
#include "Player/PlayerActorComponents/AC_PlayerJumpComponent.h"
#include "Player/PlayerActorComponents/AC_PlayerMovementStateHandler.h"
#include "VoidWithin/VoidWithinCharacter.h"

// Sets default values for this component's properties
UAC_PlayerWallRunComponent::UAC_PlayerWallRunComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts

void UAC_PlayerWallRunComponent::BeginPlay()
{
	Super::BeginPlay();
	
		PlayerRef=Cast<AVoidWithinCharacter>(GetOwner());
	GrapleComponent=PlayerRef->PlayerGrapleComponent;
	// ...
	
}

// Called every frame
void UAC_PlayerWallRunComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (IsWallRunActive)
	{
	if (CanTraceForWall)
	TraceForWall();
	}
	
}

void UAC_PlayerWallRunComponent::TraceForWall()
{
	
	if (PlayerRef->MovementVector.X!=0)
	{
	const  TArray<TEnumAsByte<EObjectTypeQuery> >  TraceObjs={EObjectTypeQuery::ObjectTypeQuery1};
	
	FVector Start=PlayerRef->GetActorLocation()+(PlayerRef->GetActorUpVector()*12)+(PlayerRef->GetActorRightVector()*9);
	FVector End=PlayerRef->GetActorLocation()+(PlayerRef->GetActorUpVector()*12)+(PlayerRef->GetActorRightVector()*-9);
	UKismetSystemLibrary::SphereTraceSingleForObjects(GetWorld(),Start,End,WallRunDetectionRadius,
		TraceObjs,false,TArray<AActor*>{GetOwner()},EDrawDebugTrace::None,HitResult,true);

	
		
	if (PlayerRef->GetCharacterMovement()->IsFalling())
	{
		
		FVector HitPosition=HitResult.Location;
		
		FVector Direction=HitResult.Location-	PlayerRef->GetActorLocation();
		Direction.Normalize();
		
		float DotSideWays=FVector::DotProduct(Direction,PlayerRef->GetActorRightVector());
		DotSideWays=abs(DotSideWays);

		if (true)
		{
			
	
		FVector WallRunDirection= FVector::CrossProduct(PlayerRef->GetActorUpVector(),HitResult.Normal);
			
		WallRunDirection.Normalize();
		float DirectionDot=FVector::DotProduct(PlayerRef->GetActorForwardVector(),WallRunDirection);
		if (DirectionDot<0)
		{
			WallRunDirection*=-1;
		}
			float Dot=FVector::DotProduct(WallRunDirection,PlayerRef->GetActorForwardVector());
		
		Dot=abs(Dot);
		if (Dot>=0.4)
		{
			GrapleComponent->StopGraple();
			FVector Sub=PlayerRef->GetActorLocation()-HitResult.Normal;
			float Len=Sub.Length();
			Len=FMath::FInterpTo(0,Len,GetWorld()->GetDeltaSeconds(),1.f);
			FVector PullDirection=FVector::CrossProduct(WallRunDirection,PlayerRef->GetActorUpVector());
			if (FVector::DotProduct(PullDirection,HitResult.Normal)>0)
			{
				PullDirection*=-1;
			}

			
			
			UKismetSystemLibrary::SphereTraceSingleForObjects(GetWorld(),PlayerRef->GetActorLocation()+(WallRunDirection*PlayerRef->GetVelocity().Length()*DetectNoWallTraceOffset),PlayerRef->GetActorLocation()+(WallRunDirection*PlayerRef->GetVelocity().Length()*DetectNoWallTraceOffset)+(PullDirection*600),20,TraceObjs,false,TArray<AActor*>{GetOwner()},EDrawDebugTrace::None,NormalHit,true);
			if (!NormalHit.bBlockingHit)
			{
				Len=-1000;
			}
			if (FirstTrace)
			{
				FirstTrace=false;
				InitialSpeed=PlayerRef->GetCharacterMovement()->GetLastUpdateVelocity().Length();
				PlayerRef->PlayerJumpComponent->CurrentJumpCount=0;
				
				if (InitialSpeed*1.5>MaxWallRunSpeed)
				{
					ChoosenMaxWallrunSpeed=MaxWallRunSpeed;
				}
				else
				{
					ChoosenMaxWallrunSpeed=InitialSpeed*1.5;
				}
			}
			if (InitialSpeed<ChoosenMaxWallrunSpeed)
			{
			InitialSpeed=FMath::Lerp(InitialSpeed,ChoosenMaxWallrunSpeed,GetWorld()->GetDeltaSeconds()*0.1f*InterpSpeed);
			}
			else
			InitialSpeed=ChoosenMaxWallrunSpeed;

			
			FVector::DotProduct(HitResult.Normal,PlayerRef->GetActorRightVector())>0?WallOnRightSide=false:WallOnRightSide=true;
			
			if (WallOnRightSide&&PlayerRef->MovementVector.X>0||(!WallOnRightSide)&&PlayerRef->MovementVector.X<0)
			{
				bWallRunning=true;
			PlayerRef->GetCharacterMovement()->SetMovementMode(MOVE_Flying);
				PlayerRef->MovementStateHandler->ChangeMovementState(PlayerMovementStates::WallRunning);
			PlayerRef->GetCharacterMovement()->Launch((WallRunDirection*InitialSpeed)+HitResult.Normal*Len*-1.f*0.5);

			}
			else
			{
				StopWallRun();
			}
			
		}
	}
		
	}
	else
    		{
    			FirstTrace=true;
    		}
	}
	else
	{
		bWallRunning=false;
	}
	
}

void UAC_PlayerWallRunComponent::StopWallRun()
{
	{
		bWallRunning=false;
	CanTraceForWall=false;
	FirstTrace=true;
	FTimerHandle EnableWallRunCallBackTimer;
	GetWorld()->GetTimerManager().SetTimer(EnableWallRunCallBackTimer,this,&UAC_PlayerWallRunComponent::EnableWallRun,0.3f);
	}
}

void UAC_PlayerWallRunComponent::EnableWallRun()
{
	CanTraceForWall=true;
}



