// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/SteamBoard/AC_SteamBoardDashComponent.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Enemies/SteamBoard/SteamBoard.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"

// Sets default values for this component's properties
UAC_SteamBoardDashComponent::UAC_SteamBoardDashComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UAC_SteamBoardDashComponent::BeginPlay()
{
	Super::BeginPlay();
	 EnemyRef=Cast<ASteamBoard>(GetOwner());
	SQ_DistanceToDash=DistanceToDash*DistanceToDash;
	// ...
	GetWorld()->GetTimerManager().SetTimer(TickHandle,this,&UAC_SteamBoardDashComponent::CheckDistance,TickRate,true);
	
}


void UAC_SteamBoardDashComponent::CheckDistance()
{
		if (bCanDash)
		{
			
			FVector PlayerLoc=UGameplayStatics::GetPlayerPawn(GetWorld(),0)->GetActorLocation();
			FVector EnemyLoc=GetOwner()->GetActorLocation();
			 Controller=Cast<AAIController>(EnemyRef->GetController());
			
			float Distance=	FVector::DistSquared(PlayerLoc,EnemyLoc);
			if (!Controller)
			{
				return;
			}
			if (!Controller->GetBlackboardComponent())
			{
				return;
			}
			if ((Distance<=SQ_DistanceToDash)&&(!Controller->GetBlackboardComponent()->GetValueAsBool(FName("BIsDashing"))))
			{
				if (DashStarted.IsBound())
				{
					DashStarted.Broadcast();
				}

				EnemyRef->GetCharacterMovement()->StopMovementImmediately();
				FVector TargetLoc=PlayerLoc-EnemyLoc;
				TargetLoc.Normalize();
				TargetLoc=(TargetLoc*DashDistance)+EnemyRef->GetActorLocation();
			//	EnemyRef->WrappingComponent->AddOrUpdateWarpTargetFromLocation(FName("Target"),TargetLoc);
				
				bCanDash=false;
				Controller->GetBlackboardComponent()->SetValueAsBool(FName("BIsDashing"),true);
				EnemyRef->CanPlayHitReaction=false;
				
				EnemyRef->CanFacePlayer=false;
				EnemyRef->GetMesh()->GetAnimInstance()->StopAllMontages(0);
		float Duration=	EnemyRef->GetMesh()->GetAnimInstance()->Montage_Play(DashMontage);

				FTimerHandle CoolDownHandle;
				GetWorld()->GetTimerManager().SetTimer(CoolDownHandle,this,&UAC_SteamBoardDashComponent::ResetDash,DashCoolDownTime);
					FTimerHandle MontageEndHandle;
				FTimerHandle DashEndedHandle;
				GetWorld()->GetTimerManager().SetTimer(DashEndedHandle,this,&UAC_SteamBoardDashComponent::DashEnded,DashEndTime);

				GetWorld()->GetTimerManager().SetTimer(MontageEndHandle,this,&UAC_SteamBoardDashComponent::MontageEnded,Duration);

				
			}


			
		}

	
}

void UAC_SteamBoardDashComponent::ResetDash()
{

	bCanDash=true;
}

void UAC_SteamBoardDashComponent::MontageEnded()
{

	if (DashEndedDele.IsBound())
	{
		DashEndedDele.Broadcast();
	}
	
}

void UAC_SteamBoardDashComponent::DashEnded()
{
	Controller->GetBlackboardComponent()->SetValueAsBool(FName("BIsDashing"),false);
	
	//EnemyRef->EnableRotateToPlayer();
}

// Called every frame
void UAC_SteamBoardDashComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

