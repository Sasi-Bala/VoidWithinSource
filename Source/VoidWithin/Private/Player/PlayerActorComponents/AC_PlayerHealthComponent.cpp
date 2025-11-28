// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/PlayerActorComponents/AC_PlayerHealthComponent.h"

#include "Void_GameInstance.h"
#include "Components/ProgressBar.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Player/PlayerActorComponents/AC_PlayerMovementStateHandler.h"
#include "Player/UI/PlayerHud.h"
#include "VoidWithin/VoidWithinCharacter.h"


// Sets default values for this component's properties
UAC_PlayerHealthComponent::UAC_PlayerHealthComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UAC_PlayerHealthComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	PlayerRef=Cast<AVoidWithinCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(),0));
	PreviousLocation=PlayerRef->GetActorLocation();
	PreviousGameTime=UGameplayStatics::GetTimeSeconds(GetWorld());
	FTimerHandle AvgSpeedCalculatorHandle;
	GetWorld()->GetWorld()->GetTimerManager().SetTimer(AvgSpeedCalculatorHandle,this,&UAC_PlayerHealthComponent::CalculateAverageSpeed,0.5f,true);
	
}


// Called every frame
void UAC_PlayerHealthComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                              FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (UGameplayStatics::GetPlayerCharacter(GetWorld(),0))
	{
		if (CurrentArmour<100)
	CurrentArmour+=DeltaTime*ArmourVsSpeedCurve->GetFloatValue(AverageSpeed);

	if (UGameplayStatics::GetPlayerCharacter(GetWorld(),0)->GetVelocity().Length()<900)
CurrentArmour=	UKismetMathLibrary::FInterpTo(CurrentArmour,0,GetWorld()->GetDeltaSeconds(),InterpToZeroSpeed);
	}
	// ...
}

void UAC_PlayerHealthComponent::CalculateAverageVelocity()
{
}

void UAC_PlayerHealthComponent::CalculateAverageSpeed()
{

	if (PlayerRef)
	{
		
	AverageVelocity=(PlayerRef->GetActorLocation()-PreviousLocation)/(UGameplayStatics::GetTimeSeconds(GetWorld())-PreviousGameTime);
		AverageSpeed=AverageVelocity.Length();
		PreviousLocation=PlayerRef->GetActorLocation();
		PreviousGameTime=UGameplayStatics::GetTimeSeconds(GetWorld());
	
	}

	
}

void UAC_PlayerHealthComponent::ReduceHealth(FPlayerDamageInfo PlayerDamageInfoVars)
{
	float MomentumMultiplier=1;
if (PlayerRef->MovementStateHandler->CurrentState==PlayerMovementStates::Grapling)
	MomentumMultiplier=0.8;
	if (PlayerRef->MovementStateHandler->CurrentState==PlayerMovementStates::WallRunning)
		MomentumMultiplier=0.85f;
	if (PlayerRef->MovementStateHandler->CurrentState==PlayerMovementStates::Sliding)
		MomentumMultiplier=0.9f;
	if (PlayerRef->MovementStateHandler->CurrentState==PlayerMovementStates::Jumping)
		MomentumMultiplier=0.95f;
	else
	{
		MomentumMultiplier=1;
	}
	
	UVoid_GameInstance* GI=Cast<UVoid_GameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
	float Toughness=	1/GI->GrantDifficultyDataMap[GI->CurrentDifficulty].Toughness;
	float Amount=MomentumMultiplier*Toughness*PlayerDamageInfoVars.DamageAmount;

	float HealthDamage=Amount/2;
	float ArmourDamage=Amount/2;
	if (CurrentArmour-(Amount/2)<0)
	{
		HealthDamage=ArmourDamage-CurrentArmour;
		ArmourDamage=CurrentArmour;
	}
	
	if(CurrentHealth-HealthDamage>0)
	{
		
		CurrentHealth-=HealthDamage;
		

	if (PlayerRef->PlayerHudref)
	{
		PlayerRef->PlayerHudref->ShowHitEffect();
	}
		
	}
	else
	{
		CurrentHealth =0;

	PlayerRef->BPE_ProcessDeath();
	}

	if (CurrentArmour-ArmourDamage>=0)
	{
		CurrentArmour-=(ArmourDamage/2);
	}
	else
	{
		CurrentArmour=0;
	}

	
}

bool UAC_PlayerHealthComponent::AddHealth(float Amount)
{

	if (CurrentHealth<MaxHealth)
	{
		if (CurrentHealth+Amount>MaxHealth)
			CurrentHealth=MaxHealth;
		else
		{
			
		
		CurrentHealth+=Amount;
		}
		/*PlayerRef->PlayerHudref->HealthBarRef->SetPercent(CurrentHealth/MaxHealth);
		PlayerRef->PlayerHudref->HealthTextBoxRef->SetText(FText::AsNumber((CurrentHealth/MaxHealth)*100.f));*/

	
		
	return true;
		
		
	}

	return false;
}


