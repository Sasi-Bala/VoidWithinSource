// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/PlayerActorComponents/AC_PlayerJumpComponent.h"

#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Player/PlayerAnimInstance.h"
#include "Player/PlayerActorComponents/AC_PlayerGrapleComponent.h"
#include "Player/PlayerActorComponents/AC_PlayerHealthComponent.h"
#include "Player/PlayerActorComponents/AC_PlayerMovementStateHandler.h"
#include "Player/PlayerActorComponents/AC_PlayerRailGrindComponent.h"
#include "Player/PlayerActorComponents/AC_PlayerSlideComponent.h"
#include "Player/PlayerActorComponents/AC_PlayerWallRunComponent.h"
#include "Player/UI/PlayerHud.h"
#include "VoidWithin/VoidWithinCharacter.h"

// Sets default values for this component's properties
UAC_PlayerJumpComponent::UAC_PlayerJumpComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UAC_PlayerJumpComponent::BeginPlay()
{
	Super::BeginPlay();
	PlayerRef=Cast<AVoidWithinCharacter>(GetOwner());
	MovementStateHandlerRef=PlayerRef->MovementStateHandler;
	WallRunComponentRef=PlayerRef->WallRunComponent;
	// ...
	
}


// Called every frame
void UAC_PlayerJumpComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UAC_PlayerJumpComponent::BeginJump()
{
	if (CanJump())
	{

		FVector PlayerVel=PlayerRef->GetVelocity();
		PlayerRef->GetCharacterMovement()->Velocity=FVector(PlayerVel.X,PlayerVel.Y,0);
	Cast<UPlayerAnimInstance>(PlayerRef->GetMesh()->GetAnimInstance())->Jumped();


		
		LastJumpWasSlideJump=false;
		IncrementJumpCount();
	if (MovementStateHandlerRef->CurrentState==PlayerMovementStates::Sliding)
	{

	FVector GroundNormal=	PlayerRef->PlayerSlideComponent->HitResult.ImpactNormal;

		float dot=FVector::DotProduct(GroundNormal,PlayerRef->GetActorUpVector());
		float Dir=FVector::DotProduct(PlayerRef->GetActorForwardVector(),GroundNormal);

		if (Dir<0)
		{
			UKismetSystemLibrary::PrintString(GetWorld(),FString::Printf(TEXT("UpSlope")));
		}
		if (Dir>0)
		{
			UKismetSystemLibrary::PrintString(GetWorld(),FString(TEXT("DownSlope")));
		}
		float ExtraZVel=UKismetMathLibrary::MapRangeClamped(Dir,0,-1,0,4500);
		
		UKismetSystemLibrary::PrintString(GetWorld(),FString::Printf(TEXT("Dot Product Slide Jump: %f"),ExtraZVel));

		FVector GroundZ=GroundNormal*ExtraZVel;
		LastJumpWasSlideJump=true;
		PlayerRef->PlayerHudref->UpdateSlideJump();
		float InitialSpeed=PlayerRef->GetCharacterMovement()->GetLastUpdateVelocity().Length();
		PlayerRef->PlayerSlideComponent->StopSlide();
		//PlayerRef->GetCharacterMovement()->Launch((PlayerRef->GetActorForwardVector()*InitialSpeed*5));
		
		float FinalFwdVel=UKismetMathLibrary::MapRangeClamped(PlayerRef->GetCharacterMovement()->Velocity.Length(),800,2500,MinSlideJumpForwadVelFactor,MaxSlideJumpForwadVelFactor);
		
		
		FVector ForwardDir=FVector::CrossProduct(PlayerRef->GetActorRightVector(),PlayerRef->PlayerSlideComponent->HitResult.ImpactNormal);
		ForwardDir=FVector(PlayerRef->PlayerSlideComponent->SlideDirection.X,PlayerRef->PlayerSlideComponent->SlideDirection.Y,ForwardDir.Z);
			FVector LaunchVel=(PlayerRef->PlayerSlideComponent->HitResult.ImpactNormal*SlideJumpUpVel)+(ForwardDir*FinalFwdVel*InitialSpeed);
	//	PlayerRef->GetCharacterMovement()->Launch((PlayerRef->GetActorUpVector()*SlideJumpUpVel)+(PlayerRef->PlayerSlideComponent->SlideDirection*FinalFwdVel*InitialSpeed));
	PlayerRef->GetCharacterMovement()->Launch(LaunchVel);
		MovementStateHandlerRef->ChangeMovementState(PlayerMovementStates::Jumping);
		if ((PlayerRef->PlayerHealthComponent->CurrentArmour/PlayerRef->PlayerHealthComponent->CurrentArmour)<=0.5)
		PlayerRef->PlayerHealthComponent->CurrentArmour+=5;

		
		
		
	}
		
	

	else if (MovementStateHandlerRef->CurrentState==PlayerMovementStates::WallRunning)
	{
		float InitialSpeed=PlayerRef->GetCharacterMovement()->GetLastUpdateVelocity().Length();
		float WallRunCurveFactor;
		WallRunComponentRef->StopWallRun();
		FVector WallNormal=WallRunComponentRef->HitResult.Normal;
		FVector WallForwardNormal=WallRunComponentRef->NormalHit.Normal;
		WallForwardNormal.Normalize();
		WallNormal.Normalize();
		if (FVector::DotProduct(WallForwardNormal,WallNormal)<1)
		{
			WallRunCurveFactor=2;
		}
		else
		{
			WallRunCurveFactor=1;
		}
		float UpVelFactor=UKismetMathLibrary::MapRangeClamped(PlayerRef->GetVelocity().Length(),800,3500,1,2);
		PlayerRef->GetCharacterMovement()->Launch(((WallNormal*1200)*WallRunCurveFactor)+(WallRunForwardJumpVelFactor	*PlayerRef->GetActorForwardVector()*InitialSpeed)+(PlayerRef->GetActorUpVector()*WallRunUpJumpVel*UpVelFactor));
		MovementStateHandlerRef->ChangeMovementState(PlayerMovementStates::Jumping);

		
	}
	else if (MovementStateHandlerRef->CurrentState==PlayerMovementStates::Grapling)
	{
		FVector OldVelocity=PlayerRef->GetVelocity();
		OldVelocity=FVector(OldVelocity.X,OldVelocity.Y,0);
		PlayerRef->PlayerGrapleComponent->StopGraple();
		PlayerRef->GetCharacterMovement()->Launch(((NormalJumpVel/2)*PlayerRef->GetActorUpVector())+(OldVelocity*1.5));
		MovementStateHandlerRef->ChangeMovementState(PlayerMovementStates::Jumping);

	}
	else if (MovementStateHandlerRef->CurrentState==PlayerMovementStates::Grinding)
		{
			PlayerRef->PlayerRailGrindComponent->StopRailGrind();
			PlayerRef->GetCharacterMovement()->Launch((NormalJumpVel*PlayerRef->GetActorUpVector())+PlayerRef->GetCharacterMovement()->Velocity*1.5);
			MovementStateHandlerRef->ChangeMovementState(PlayerMovementStates::Jumping);
		}
		
	else
	{
		FVector ForwardVel=FVector::Zero();
		if (LastJumpWasSlideJump)
		{
			ForwardVel=PlayerRef->GetVelocity().Length()*PlayerRef->GetActorForwardVector();
		}
		
		PlayerRef->GetCharacterMovement()->Launch((NormalJumpVel*PlayerRef->GetActorUpVector())+ForwardVel);
		MovementStateHandlerRef->ChangeMovementState(PlayerMovementStates::Jumping);

	}
	}
	
}

void UAC_PlayerJumpComponent::IncrementJumpCount()
{
	CurrentJumpCount+=1;
}

bool UAC_PlayerJumpComponent::CanJump()
{
if (CurrentJumpCount>MaxJumpCount||MovementStateHandlerRef->CurrentState==PlayerMovementStates::Dashing)
{
	return false;
}
else
{
	return true;
}
	
}


