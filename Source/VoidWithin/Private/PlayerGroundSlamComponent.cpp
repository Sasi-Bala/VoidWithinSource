// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerGroundSlamComponent.h"

#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Player/PlayerActorComponents/AC_PlayerGrapleComponent.h"
#include "Player/PlayerActorComponents/AC_PlayerMovementStateHandler.h"
#include "Player/PlayerActorComponents/AC_PlayerRailGrindComponent.h"
#include "Player/PlayerActorComponents/AC_PlayerSlideComponent.h"
#include "Player/PlayerActorComponents/AC_PlayerWallRunComponent.h"
#include "VoidWithin/VoidWithinCharacter.h"

// Sets default values for this component's properties
UPlayerGroundSlamComponent::UPlayerGroundSlamComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UPlayerGroundSlamComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UPlayerGroundSlamComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UPlayerGroundSlamComponent::BeginGroundSlam()
{


	if (GroundSlamIsActive)
	{
		AVoidWithinCharacter* PlayerRef=Cast<AVoidWithinCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(),0));

	
		
	if (!bIsOnCoolDown&&PlayerRef->MovementStateHandler->CurrentState!=PlayerMovementStates::Sliding)
	{
		if (!(PlayerRef->GetCharacterMovement()->IsFalling()||PlayerRef->MovementStateHandler->CurrentState==PlayerMovementStates::WallRunning||
			PlayerRef->MovementStateHandler->CurrentState==PlayerMovementStates::Grapling))
		{
			return;
		}
		
	
		if(CoolDownResetHandle.IsValid())
		{
			GetWorld()->GetTimerManager().ClearTimer(CoolDownResetHandle);
		}
		GetWorld()->GetTimerManager().SetTimer(CoolDownResetHandle,this,&UPlayerGroundSlamComponent::ResetCoolDown,CoolDownTime);

	
UKismetSystemLibrary::PrintString(GetWorld(),FString("slamming"));
		PlayerRef->PlayerSlideComponent->StopSlide();
		PlayerRef->PlayerGrapleComponent->StopGraple();
		PlayerRef->WallRunComponent->StopWallRun();
		//PlayerRef->PlayerRailGrindComponent->StopRailGrind();
	//	PlayerRef->GetCharacterMovement()->Velocity=FVector::Zero();

		FVector FinalVelocity;
		float Vel;
		if (PlayerRef->GetVelocity().Length()>4500)
		{
			Vel=4500.f;
		}
		else
		{
			Vel=PlayerRef->GetVelocity().Length();
		}
		Vel*=2;
		PlayerRef->GetCharacterMovement()->Velocity=FVector::Zero();
		
		FinalVelocity=(Vel)*PlayerRef->GetActorForwardVector();
		FinalVelocity+=FVector(0,0,-7500);
	
		PlayerRef->LaunchCharacter(FinalVelocity,false,false);
		bIsOnCoolDown=true;
		OnGroundSlam=true;
	}

		
	}
}

void UPlayerGroundSlamComponent::ResetCoolDown()
{
	bIsOnCoolDown=false;
}

