// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/SteamCopter/AC_SteamCopterDashComponent.h"

#include "AIController.h"
#include "NiagaraComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "VoidWithin/VoidWithinCharacter.h"

// Sets default values for this component's properties
UAC_SteamCopterDashComponent::UAC_SteamCopterDashComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UAC_SteamCopterDashComponent::BeginPlay()
{
	Super::BeginPlay();
	LeftThruster->Deactivate();
	RightThruster->Deactivate();

	// ...
	GetWorld()->GetTimerManager().SetTimer(CounterHandle,this,&UAC_SteamCopterDashComponent::IncreaseTimeCallBack,0.01f,true);
}


// Called every frame
void UAC_SteamCopterDashComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UAC_SteamCopterDashComponent::ResumeDashCounter()
{
	IsOnCoolDown=true;
	GetWorld()->GetTimerManager().SetTimer(CounterHandle,this,&UAC_SteamCopterDashComponent::IncreaseTimeCallBack,0.01f,true);
}

void UAC_SteamCopterDashComponent::StartDash(FVector DirectionToPlayer)
{
	
	ACharacter* Owner=Cast<ACharacter>(GetOwner());
	//Owner->GetMesh()->GetAnimInstance()->Montage_Stop(0,HeavyFireMontage);
	Owner->GetMesh()->GetAnimInstance()->StopAllMontages(0);
	AAIController *Controller=Cast<AAIController>(Owner->GetController());
	if (Controller&&Controller->GetBlackboardComponent())
		Controller->GetBlackboardComponent()->SetValueAsBool(FName("IsDashing"),true);
	Owner->GetCharacterMovement()->StopMovementImmediately();
	FVector Up=GetOwner()->GetActorUpVector();
	 RotatedVector=FVector::CrossProduct(Up,DirectionToPlayer);

	if (FMath::RandBool())
	{
		RotatedVector*=-1;
		
		ChoseLeft=true;
	}
	else
	{
		ChoseLeft=false;
		
	}
	RotatedVector=FVector(RotatedVector.X,RotatedVector.Y,0);
	
	Owner->LaunchCharacter(FVector(0,0,200),true,true);
	FTimerHandle SideLaunchHandle;
	GetWorld()->GetTimerManager().SetTimer(SideLaunchHandle,this,&UAC_SteamCopterDashComponent::LaunchCharacterToSide,0.05,false);

}

void UAC_SteamCopterDashComponent::LaunchCharacterToSide()
{

	ACharacter* Owner=Cast<ACharacter>(GetOwner());
	Owner->LaunchCharacter(RotatedVector*SideLaunchSpeed,true,true);
	FTimerHandle StopDashHandle;
	GetWorld()->GetTimerManager().SetTimer(StopDashHandle,this,&UAC_SteamCopterDashComponent::StopDash,SideLaunchStopTime,false);

	
if (ChoseLeft)
{
	LeftThruster->Activate(true);
}
else
{
	RightThruster->Activate(true);
}


}

void UAC_SteamCopterDashComponent::StopDash()
{
	ACharacter* Owner=Cast<ACharacter>(GetOwner());
	Owner->GetCharacterMovement()->Velocity=FVector::Zero();
	FTimerHandle ResumeHandle;
	GetWorld()->GetTimerManager().SetTimer(ResumeHandle,this,&UAC_SteamCopterDashComponent::ResumeDashCounter,DashCoolDownTime,false);
	
	AAIController *Controller=Cast<AAIController>(Owner->GetController());
	if (Controller&&Controller->GetBlackboardComponent())
		Controller->GetBlackboardComponent()->SetValueAsBool(FName("IsDashing"),false);
	LeftThruster->Deactivate();
	RightThruster->Deactivate();

}

void UAC_SteamCopterDashComponent::IncreaseTimeCallBack()
{

	Time+=0.01f;
	

	ACharacter* Player=UGameplayStatics::GetPlayerCharacter(GetWorld(),0);
	
	FVector Direction=Player->GetActorLocation()-GetOwner()->GetActorLocation();
	Direction.Normalize();
	FVector DirectionFromPlayer=GetOwner()->GetActorLocation()-Player->GetActorLocation();
	DirectionFromPlayer.Normalize();
	float Dot=FVector::DotProduct(DirectionFromPlayer,Player->GetActorForwardVector());
	float Radians=FMath::Acos(Dot);
	 Dot=FMath::RadiansToDegrees(Radians);
	

if (Dot<AngleClamp)
{

	FVector StarLoc=Cast<ACharacter>(GetOwner())->GetMesh()->GetSocketLocation(FName("EyeSocket"));;
	FVector EndLoc=Cast<AVoidWithinCharacter>(Player)->GetFollowCamera()->GetComponentLocation();
	const  TArray<TEnumAsByte<EObjectTypeQuery> >  TraceObjs={EObjectTypeQuery::ObjectTypeQuery1};
	FHitResult HitResult;
	UKismetSystemLibrary::LineTraceSingleForObjects(GetWorld(),StarLoc,EndLoc,TraceObjs,false,TArray<AActor*>{},EDrawDebugTrace::None,HitResult,true);
	
	if (!HitResult.IsValidBlockingHit())
	{
	//Dot=FMath::Clamp(Dot,0.f,1.f);
	float MinTimeToDash=	DashTimeCurve->GetFloatValue(Dot);
	Alpha=Time/MinTimeToDash;


	AAIController* Controller=Cast<AAIController>(Cast<ACharacter>(GetOwner())->Controller);


	if (Alpha>=1)
	{
		bool Condition_1= (Cast<ACharacter>(GetOwner())->GetMesh()->GetAnimInstance()->GetCurrentActiveMontage()!=HeavyFireMontage);
		
		bool Condition_2=Controller&&Controller->GetBlackboardComponent()&&Controller->GetBlackboardComponent()->GetValueAsBool("bCanDash");
		if (Condition_2)
		{
		StartDash(Direction);
		Alpha=0;
		Time=0;
		GetWorld()->GetTimerManager().ClearTimer(CounterHandle);
		
		}
		else
		{
			ForceResetDash();
		}

	}
	}
	else
	{
		Time=0;
		Alpha=0;
	}
	
}
	else
	{
		Time=0;
		Alpha=0;
	}
	
}

void UAC_SteamCopterDashComponent::ForceResetDash()
{

	GetWorld()->GetTimerManager().ClearTimer(CounterHandle);
	Alpha=0;
	Time=0;
	FTimerHandle ResumeHandle;
	
	GetWorld()->GetTimerManager().SetTimer(ResumeHandle,this,&UAC_SteamCopterDashComponent::ResumeDashCounter,DashCoolDownTime,false);
	
}

