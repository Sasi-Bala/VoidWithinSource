// Fill out your copyright notice in the Description page of Project Settings.



#include "Player/PlayerActorComponents/AC_PlayerGrapleComponent.h"

#include "FrameTypes.h"
#include "KismetAnimationLibrary.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMaterialLibrary.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Player/PlayerActorComponents/AC_PlayerDash.h"
#include "Player/PlayerActorComponents/AC_PlayerGrapleVisalHandler.h"
#include "Player/PlayerActorComponents/AC_PlayerMovementStateHandler.h"
#include "Player/PlayerActorComponents/AC_PlayerRailGrindComponent.h"
#include "Player/PlayerActorComponents/AC_PlayerWallRunComponent.h"
#include "Player/UI/PlayerHud.h"
#include "VoidWithin/VoidWithinCharacter.h"


// Sets default values for this component's properties
UAC_PlayerGrapleComponent::UAC_PlayerGrapleComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
	
}


// Called when the game starts
void UAC_PlayerGrapleComponent::BeginPlay()
{
	Super::BeginPlay();
	InitalTraceForValidSurfaceDistance=TraceForValidSurfaceDistance;
	// ...
	PlayerRef=Cast<AVoidWithinCharacter>(GetOwner());
	CamRef=PlayerRef->GetFollowCamera();
	WallRunComponent=PlayerRef->WallRunComponent;
	MainHookTip=GetWorld()->SpawnActor<AActor>(BP_MainHookTip,FVector::Zero(),FRotator::ZeroRotator);
	
}


void UAC_PlayerGrapleComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (IsGrappleActive)
	{
		
	if (CanTrace&&!bIsOnCoolDown)
	if (PlayerRef)
		TraceForValidSurface();
		
	}
	
	PlayerRef->OnGrappleForHud=!CanTrace;
	PlayerRef->BPE_UpdateGrappleHud(MainHookTip->GetActorLocation(),HideHud);

TraceForValidSurfaceDistance=
	UKismetMathLibrary::MapRangeClamped(PlayerRef->GetVelocity().Length(),800,
		3000,InitalTraceForValidSurfaceDistance,InitalTraceForValidSurfaceDistance*2);
	
}

void UAC_PlayerGrapleComponent::StopGraple()
{

	PlayerRef->PlayerGrapleVisalHandler->EndGrapple();
	CanTrace=true;

	
	if ((!bIsOnCoolDown)&&(PlayerRef->MovementStateHandler->CurrentState==PlayerMovementStates::Grapling))
	{
		bIsOnCoolDown=true;
		PlayerRef->PlayerHudref->StartGrappleHookCooldowm();
		GetWorld()->GetTimerManager().SetTimer(CoolDownHandle,this,&UAC_PlayerGrapleComponent::ResetCoolDown,CoolDownTime);
	}
	
	
	
	if (ApplyForceHandle.IsValid())
	{
		GetWorld()->GetTimerManager().ClearTimer(ApplyForceHandle);
		ApplyForceHandle.Invalidate();
	}
	if (PlayerRef->MovementStateHandler->CurrentState==PlayerMovementStates::Grapling)
	PlayerRef->GetCharacterMovement()->SetMovementMode(MOVE_Walking);
}

void UAC_PlayerGrapleComponent::ResetCoolDown()
{

	bIsOnCoolDown=false;
}

void UAC_PlayerGrapleComponent::ForceCoolDownReset()
{
	if (CoolDownHandle.IsValid())
		GetWorld()->GetTimerManager().ClearTimer(CoolDownHandle);
	bIsOnCoolDown=false;
}


void UAC_PlayerGrapleComponent::TraceForValidSurface()
{	
	FVector EndLoc=CamRef->GetComponentLocation()+(CamRef->GetForwardVector()*TraceForValidSurfaceDistance);
	const  TArray<TEnumAsByte<EObjectTypeQuery> >  TraceObjs={EObjectTypeQuery::ObjectTypeQuery1,EObjectTypeQuery::ObjectTypeQuery7,EObjectTypeQuery::ObjectTypeQuery12};
	
	UKismetSystemLibrary::SphereTraceSingleForObjects(GetWorld(),CamRef->GetComponentLocation()+CamRef->GetForwardVector()*20.f,EndLoc,TraceForValidSurfaceRadius,TraceObjs,false,TArray<AActor*>{PlayerRef},DrawDebugTraceForValidSurface?EDrawDebugTrace::ForOneFrame:EDrawDebugTrace::None,HitResult,true);

	if (HitResult.IsValidBlockingHit())
	{
		HideHud=false;
		ChosenLocation=HitResult.Location;
		MainHookTip->SetActorLocation(HitResult.Location);
		MainHookTip->AttachToComponent(HitResult.GetComponent(),FAttachmentTransformRules::KeepWorldTransform);
		
		ScreenPoint=UWidgetLayoutLibrary::GetMousePositionOnViewport(GetWorld());

		LastDirectionToPlayer=MainHookTip->GetActorLocation()-PlayerRef->GetActorLocation();
		DistanceFromPlayerToChoseLoc=HitResult.Distance;
		
	}
	else
	{

		
		FVector2d CurrentPosition=UWidgetLayoutLibrary::GetMousePositionOnViewport(GetWorld());
		float Distance=FVector2d::Distance(ScreenPoint,CurrentPosition);
		float PlayerDistance=(MainHookTip->GetActorLocation()-PlayerRef->GetActorLocation()).Length()-LastDirectionToPlayer.Length();
		PlayerDistance=abs(PlayerDistance);
		if (DistanceFromPlayerToChoseLoc>=(TraceForValidSurfaceDistance/2))
		{
			HideHud=true;
		}
		
		else if (Distance>=60||PlayerDistance>=TraceForValidSurfaceDistance+100)
		{
			HideHud=true;
		}
		
	}


	



	
}

void UAC_PlayerGrapleComponent::ApplyForce()
{
	
	DisableForce();

	if (CurrentForceMultiplier<MaxForceMultuplier)
	CurrentForceMultiplier+=ForceMultiplierIncreaseRate*0.01f;
	PlayerRef->GetCharacterMovement()->SetMovementMode(MOVE_Flying);
	FVector DirectionToTarget;
	DirectionToTarget=MainHookTip->GetActorLocation()-CamRef->GetComponentLocation();
	DirectionToTarget.Normalize();

	float ManipulatedForceToTarget;


	if (dot<0.1)
	{
ManipulatedForceToTarget=	UKismetMathLibrary::MapRangeClamped(dot,-0.5,0.1,ForceToTarget/4,ForceToTarget);
	}
	else
	{
		ManipulatedForceToTarget=ForceToTarget;
	}
	
	FVector FinalForce=((DirectionToTarget*ManipulatedForceToTarget)+(CamRef->GetForwardVector()*CameraForwardForce))*CurrentForceMultiplier;

	

	

	FVector DistanceToTargetVector=MainHookTip->GetActorLocation()-CamRef->GetComponentLocation();
	float DistanceToTarget = DistanceToTargetVector.Length();
	float NormalizedDistance = DistanceToTarget / StartDistance;

	
	float MappedRatio = 4.0f * NormalizedDistance * (1.0f - NormalizedDistance);

	
	float MaxVal = UKismetMathLibrary::FClamp(MappedRatio * 500.0f, 0.f, 500.f);

	float ZVel = UKismetMathLibrary::FClamp(MaxVal, 0.f, 500.f);


	FinalForce+=FVector(0,0,ZVel);

	InitialSpeedFactor=FMath::FInterpTo(InitialSpeedFactor,0,GetWorld()->GetDeltaSeconds(),2);
	FVector InitalSpeedForce=FinalForce;
	InitalSpeedForce.Normalize();
	InitalSpeedForce*=InitialSpeedFactor;
	
	FinalForce+=InitalSpeedForce;
	

	
	FinalForce+=PlayerRef->MovementVector.X*StrafeForce*PlayerRef->GetActorRightVector();

	PlayerRef->GetCharacterMovement()->Launch(FinalForce);
	FVector ForceDir=FinalForce;
	ForceDir.Normalize();

}

void UAC_PlayerGrapleComponent::BeginGraple()
{
	if (IsGrappleActive&&!bIsOnCoolDown)
	{
	if (!HideHud)
	{
		CanTrace=false;
		PlayerRef->BPE_UpdateGrappleHud(FVector::Zero(),false);
		CurrentForceMultiplier=InitialForceMultiplier;



		PlayerRef->PlayerGrapleVisalHandler->StartGrapple();
		
		
		StopOtherStates();
		InitalSpeed=PlayerRef->GetCharacterMovement()->GetLastUpdateVelocity().Length();
		InitialSpeedFactor=InitalSpeed*1;
		PlayerRef->MovementStateHandler->ChangeMovementState(PlayerMovementStates::Grapling);
		PlayerRef->GetCharacterMovement()->Launch(CamRef->GetForwardVector()*InitalSpeed);
		GetWorld()->GetTimerManager().SetTimer(ApplyForceHandle,this,&UAC_PlayerGrapleComponent::ApplyForce,0.01f,true);
		FVector DistanceToTargetVector=MainHookTip->GetActorLocation()-CamRef->GetComponentLocation();
		StartDistance=DistanceToTargetVector.Length();
	}
	}
}


bool UAC_PlayerGrapleComponent::DisableForce()
{
	
	
	
	FVector DirectionToTarget=MainHookTip->GetActorLocation()-CamRef->GetComponentLocation();
	DirectionToTarget.Normalize();
	dot=FVector::DotProduct(CamRef->GetForwardVector(),DirectionToTarget);
	FVector DistanceToTargetVector=MainHookTip->GetActorLocation()-CamRef->GetComponentLocation();
	float DistanceToTraget=DistanceToTargetVector.Length();
	if (dot<-0.5||DistanceToTraget<GrapleDisconnectDistance)
	{

		CanTrace=true;
		if ((!bIsOnCoolDown)&&(PlayerRef->MovementStateHandler->CurrentState==PlayerMovementStates::Grapling))
		{
			bIsOnCoolDown=true;
			PlayerRef->PlayerHudref->StartGrappleHookCooldowm();
			GetWorld()->GetTimerManager().SetTimer(CoolDownHandle,this,&UAC_PlayerGrapleComponent::ResetCoolDown,CoolDownTime);
		}
	
		
		if (ApplyForceHandle.IsValid())
		{
			GetWorld()->GetTimerManager().ClearTimer(ApplyForceHandle);
			ApplyForceHandle.Invalidate();
		}
		PlayerRef->GetCharacterMovement()->SetMovementMode(MOVE_Walking);


		
		

		PlayerRef->PlayerGrapleVisalHandler->EndGrapple();
		
		return true;
		
		
	}
	else
	{
		return false;
	}

}

void UAC_PlayerGrapleComponent::StopOtherStates()
{

	PlayerRef->WallRunComponent->StopWallRun();
	PlayerRef->PlayerRailGrindComponent->StopRailGrind();
	PlayerRef->PlayerDashComponent->StopDash();

	
}

void UAC_PlayerGrapleComponent::EnableGrapple()
{

	IsGrappleActive=true;
	
}

void UAC_PlayerGrapleComponent::DisableGrapple()
{

	IsGrappleActive=false;
}



