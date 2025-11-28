// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/CommonActorComponents/AC_EnemyHealth.h"

#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Player/UI/PlayerHud.h"
#include "VoidWithin/VoidWithinCharacter.h"

// Sets default values for this component's properties
UAC_EnemyHealth::UAC_EnemyHealth()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
	
	// ...
}


// Called when the game starts
void UAC_EnemyHealth::BeginPlay()
{
	
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UAC_EnemyHealth::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}


void UAC_EnemyHealth::ReduceHealth(float amount)
{
	HealthComponentVars.CurrentHealth-=amount;


	if (Cast<AVoidWithinCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(),0)))
	{
		AVoidWithinCharacter* PlayerRef=(Cast<AVoidWithinCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(),0)));
		if (PlayerRef->PlayerHudref)
		PlayerRef->PlayerHudref->EnemyGotHit();
	}
	
	if (HealthComponentVars.CurrentHealth<=0&&DeadDelegate.IsBound())
	{
		
		DeadDelegate.Execute();
		if (!IsDead)
		{
			IsDead=true;
			AVoidWithinCharacter* PlayerRef=(Cast<AVoidWithinCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(),0)));

			if (PlayerRef->PlayerHudref)
            {
              PlayerRef-> PlayerHudref->EnemyDied();
            }
		BP_DeadDelegate.Broadcast();
		}
		
	}
	else if (amount>=HealthComponentVars.MaxSingleShotDamage)
	{
		if (HitDelegate.IsBound())
		{
			HitDelegate.Execute();
			BulletDamageHistory.Empty();
			BulletHitTime.Empty();
			HealthComponentVars.TotalDamage=0;
		}
	}
	else
	{
		
	
		float CurrentTime = GetWorld()->GetTimeSeconds();
		BulletDamageHistory.Add(amount);
		BulletHitTime.Add(CurrentTime);
		float CalculatedDamage=0;
		for (int32 i = 0; i < BulletDamageHistory.Num(); i++)
		{
			// Only accumulate damage within the damage window
			if (CurrentTime - BulletHitTime[i] <= HealthComponentVars.DamageAccumulationTime)
			{
				CalculatedDamage+= BulletDamageHistory[i];
			}
		}
		HealthComponentVars.TotalDamage =CalculatedDamage;
		if (HealthComponentVars.TotalDamage>=HealthComponentVars.MaxDamage)
		{
			if (HitDelegate.IsBound())
			{
				HitDelegate.Execute();
				BulletDamageHistory.Empty();
				BulletHitTime.Empty();
				HealthComponentVars.TotalDamage=0;
			}
			else
			{
			
			}
		}

	}
	
}

void UAC_EnemyHealth::InitializeVariables(FHealthComponentStats ToChangestats)
{
	HealthComponentVars=ToChangestats;
}

FHealthComponentStats UAC_EnemyHealth::GetHealthComponentStats()
{
	return HealthComponentVars;
}
