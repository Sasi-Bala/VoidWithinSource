// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/PlayerActorComponents/AC_PlayerSpinLauncher.h"

#include "PlayMontageCallbackProxy.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Player/Bullets/SpinTip.h"

// Sets default values for this component's properties
UAC_PlayerSpinLauncher::UAC_PlayerSpinLauncher()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UAC_PlayerSpinLauncher::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UAC_PlayerSpinLauncher::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UAC_PlayerSpinLauncher::LaunchSpinner()
{
	
	//if (bSpinLaucherActive)
	if (true)
	{
		FActorSpawnParameters SpawnParams;
		SpinTipRef=GetWorld()->SpawnActor<ASpinTip>(SpinTip,FVector::ZeroVector,FRotator::ZeroRotator,SpawnParams);
		SpinTipRef->AttachToComponent(SpinnerGunMesh,FAttachmentTransformRules::SnapToTargetNotIncludingScale,SpinnerSocketName);
		SpinnerGunMesh->GetAnimInstance()->Montage_Play(ShootMontage);
		
	}
}



