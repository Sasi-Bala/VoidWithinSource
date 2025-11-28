// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/PlayerActorComponents/AC_PlayerGrapleVisalHandler.h"

#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Player/Attachments/GrappleHook/GrapleLauncherAnimInstace.h"
#include "Player/PlayerActorComponents/AC_PlayerGrapleComponent.h"
#include "Player/PlayerActorComponents/AC_PlayerMovementStateHandler.h"
#include "VoidWithin/VoidWithinCharacter.h"

// Sets default values for this component's properties
UAC_PlayerGrapleVisalHandler::UAC_PlayerGrapleVisalHandler()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
	
}


// Called when the game starts
void UAC_PlayerGrapleVisalHandler::BeginPlay()
{
	Super::BeginPlay();

	// ...


	
	PlayerRef=Cast<AVoidWithinCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(),0));
	PlayerGrapleComponent=PlayerRef->PlayerGrapleComponent;


	LeftTipActor=GetWorld()->SpawnActor<AActor>(BP_LeftTipActor,FVector::Zero(),FRotator::ZeroRotator);
	RightTipActor=GetWorld()->SpawnActor<AActor>(BP_RightTipActor,FVector::Zero(),FRotator::ZeroRotator);
	LeftTipActor->SetActorHiddenInGame(true);
	PlayerRef->LeftGrappleLauncher->SetHiddenInGame(true);
	PlayerRef->RightGrappleLauncher->SetHiddenInGame(true);
	LeftCable->SetHiddenInGame(true);
	RightCable->SetHiddenInGame(true);
	RightTipActor->SetActorHiddenInGame(true);
	LeftTipActor->SetActorHiddenInGame(true);
	
}


// Called every frame
void UAC_PlayerGrapleVisalHandler::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (IsOnGrapple)
	{
	if (LeftLauncherAnimInstance)
	LeftLauncherAnimInstance->LeftRight=PlayerRef->MovementVector.X;
	if (RightLauncherAnimInstance)
	RightLauncherAnimInstance->LeftRight=PlayerRef->MovementVector.X;
	}
	// ...
}

void UAC_PlayerGrapleVisalHandler::StartGrapple()
{
	if (! (IsOnGrapple))
	{

		LeftTipActor->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
		RightTipActor->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
		RightTipActor->AttachToActor(PlayerGrapleComponent->MainHookTip,FAttachmentTransformRules::KeepWorldTransform);
		LeftTipActor->AttachToActor(PlayerGrapleComponent->MainHookTip,FAttachmentTransformRules::KeepWorldTransform);
		ShootStartTime=0;
		GetWorld()->GetTimerManager().ClearTimer(HideLauncherHandle);
		
		IsOnGrapple=true;
		RightLauncherAnimInstance=Cast<UGrapleLauncherAnimInstace>(PlayerRef->RightGrappleLauncher->GetAnimInstance());
		LeftLauncherAnimInstance=Cast<UGrapleLauncherAnimInstace>(PlayerRef->LeftGrappleLauncher->GetAnimInstance());
	

		RightLauncherAnimInstance->TurnOnGrapple=true;
	LeftLauncherAnimInstance->TurnOnGrapple=true;
	RightCable->SetAttachEndTo(RightTipActor,FName("None"));
	RightCable->bAttachEnd=true;
	LeftCable->SetAttachEndTo(LeftTipActor,FName("None"));
	LeftCable->bAttachEnd=true;
	
	RightTipActor->SetActorLocation(PlayerRef->RightGrappleLauncher->GetSocketLocation(RightTipSpawnLocation));
	LeftTipActor->SetActorLocation(PlayerRef->LeftGrappleLauncher->GetSocketLocation(RightTipSpawnLocation));
	
	RightTipStartLoc=PlayerRef->RightGrappleLauncher->GetSocketLocation(RightTipSpawnLocation);
	LeftTipStartLoc=PlayerRef->LeftGrappleLauncher->GetSocketLocation(RightTipSpawnLocation);

		RightTipActor->SetActorRotation(PlayerRef->GetActorRotation());
		LeftTipActor->SetActorRotation(PlayerRef->GetActorRotation());
	
	GetWorld()->GetTimerManager().SetTimer(ShootHandle,this
		,&UAC_PlayerGrapleVisalHandler::ShootTips,0.01f,true);


	
	LeftCable->SetHiddenInGame(false);
	RightCable->SetHiddenInGame(false);
		PlayerRef->LeftGrappleLauncher->SetHiddenInGame(false);
		PlayerRef->RightGrappleLauncher->SetHiddenInGame(false);
	RightTipActor->SetActorHiddenInGame(false);
	LeftTipActor->SetActorHiddenInGame(false);
	
}
}

void UAC_PlayerGrapleVisalHandler::EndGrapple()
{
	if (IsOnGrapple)
	{
		GetWorld()->GetTimerManager().SetTimer(HideLauncherHandle,this,&UAC_PlayerGrapleVisalHandler::HideLaunchers,0.3f);
		IsOnGrapple=false;
	RightLauncherAnimInstance->TurnOnGrapple=false;
	LeftLauncherAnimInstance->TurnOnGrapple=false;
	LeftTipActor->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
	RightTipActor->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
	
	LeftCable->SetHiddenInGame(true);
	RightCable->SetHiddenInGame(true);
	RightTipActor->SetActorHiddenInGame(true);
	LeftTipActor->SetActorHiddenInGame(true);
	LeftCable->bAttachEnd=false;
	RightCable->bAttachEnd=false;
	
	}
	
}

void UAC_PlayerGrapleVisalHandler::HideLaunchers()
{
	PlayerRef->LeftGrappleLauncher->SetHiddenInGame(true);
	PlayerRef->RightGrappleLauncher->SetHiddenInGame(true);
}

void UAC_PlayerGrapleVisalHandler::PullTips()
{

	
	
}

void UAC_PlayerGrapleVisalHandler::ShootTips()
{

	ShootStartTime+=0.01f;

	float Alpha=UKismetMathLibrary::MapRangeClamped(ShootStartTime,0,0.3,0,1);
	
	RightTipActor->SetActorLocation(FMath::Lerp(PlayerRef->RightGrappleLauncher->GetSocketLocation(RightTipSpawnLocation),PlayerRef->PlayerGrapleComponent->MainHookTip->GetActorLocation(),Alpha));
	LeftTipActor->SetActorLocation(FMath::Lerp(PlayerRef->LeftGrappleLauncher->GetSocketLocation(FName("TipSpawnLoc")),PlayerRef->PlayerGrapleComponent->MainHookTip->GetActorLocation(),Alpha));
	
	if (ShootStartTime>0.3)
	{
		
		GetWorld()->GetTimerManager().ClearTimer(ShootHandle);
	}
	
}

