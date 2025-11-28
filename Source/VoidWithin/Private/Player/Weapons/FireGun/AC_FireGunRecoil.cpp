// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/Weapons/FireGun/AC_FireGunRecoil.h"

#include "GameFramework/SpringArmComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "VoidWithin/VoidWithinCharacter.h"

// Sets default values for this component's properties
UAC_FireGunRecoil::UAC_FireGunRecoil()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UAC_FireGunRecoil::BeginPlay()
{
	Super::BeginPlay();

	PlayerRef= Cast<AVoidWithinCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(),0));
	// ...
	
}

void UAC_FireGunRecoil::StartRecoil()
{
	Alpha=0;
	  StartingRotation= PlayerRef->GetControlRotation();

	GetWorld()->GetTimerManager().SetTimer(AlphaHandle,this
		,&UAC_FireGunRecoil::AlphaCounter,0.01f,true);
	GetWorld()->GetTimerManager().SetTimer(ApplyRecoilHandle,this
		,&UAC_FireGunRecoil::ApplyRecoil,0.01f,true);

}

void UAC_FireGunRecoil::ApplyRecoil()
{
	float YawValue= YawRecoilCurve->GetFloatValue(Alpha);
	float PitchValue=PitchRecoilCurve->GetFloatValue(Alpha);
//	FRotator ToAddValue=FRotator(PitchValue,YawValue,0);
	PlayerRef->AddControllerPitchInput(PitchValue);
	PlayerRef->AddControllerYawInput(YawValue);
}


void UAC_FireGunRecoil::AlphaCounter()
{
	Alpha+=0.01f;
}

void UAC_FireGunRecoil::StopRecoil()
{

	if (ApplyRecoilHandle.IsValid())
	{
		GetWorld()->GetTimerManager().ClearTimer(ApplyRecoilHandle);
	}
	if (AlphaHandle.IsValid())
	{
		GetWorld()->GetTimerManager().ClearTimer(AlphaHandle);
	}
	

	

	
}



// Called every frame
void UAC_FireGunRecoil::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

