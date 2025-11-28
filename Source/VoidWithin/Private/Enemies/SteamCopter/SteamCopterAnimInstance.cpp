// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/SteamCopter/SteamCopterAnimInstance.h"

#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"

void USteamCopterAnimInstance::StartInterp()
{

GetWorld()->GetTimerManager().SetTimer(InterpHandle,this,&USteamCopterAnimInstance::ProcessInterp,0.01f,true);
	
}

void USteamCopterAnimInstance::ProcessInterp()
{
	CurrentHeadAlpha=UKismetMathLibrary::FInterpTo(CurrentHeadAlpha,TargetHeadAlpha,GetWorld()->GetDeltaSeconds(),5.f);

	if (FMath::IsNearlyEqual(CurrentHeadAlpha,TargetHeadAlpha,0.1))
	{
		if (InterpHandle.IsValid())
		{
			GetWorld()->GetTimerManager().ClearTimer(InterpHandle);
		}
			
	}
	
}
