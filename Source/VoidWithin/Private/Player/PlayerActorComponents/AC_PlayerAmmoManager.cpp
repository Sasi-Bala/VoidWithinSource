// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/PlayerActorComponents/AC_PlayerAmmoManager.h"

#include "Void_GameInstance.h"
#include "Void_SaveGame.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Player/UI/PlayerHud.h"
#include "VoidWithin/VoidWithinCharacter.h"

// Sets default values for this component's properties
UAC_PlayerAmmoManager::UAC_PlayerAmmoManager()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UAC_PlayerAmmoManager::BeginPlay()
{
	Super::BeginPlay();

	
	// Ensure PlayerRef is valid
	PlayerRef = Cast<AVoidWithinCharacter>(GetOwner());
	if (!PlayerRef)
	{
		UE_LOG(LogTemp, Error, TEXT("PlayerRef is nullptr"));
		return;
	}

	UVoid_GameInstance* GameInstance = Cast<UVoid_GameInstance>(GetWorld()->GetGameInstance());
	if (!GameInstance)
	{
		UE_LOG(LogTemp, Error, TEXT("GameInstance or SaveGameInstance is nullptr"));
		return;
	}

	
	if (!GameInstance->SaveGameInstance)
	{
		UKismetSystemLibrary::PrintString(GetWorld(), "player save is invalid");
		return;
	}
	FAll_FVoid_SaveData Data = GameInstance->SaveGameInstance->Current_All_Void_SaveData;

	MaxSgunAmmo = Data.PlayerSaveData.MaxSgunAmmo;
	MaxFiregunAmmo = Data.PlayerSaveData.MaxFiregunAmmo;
	MaxUziAmmo = Data.PlayerSaveData.MaxUziAmmo;
	
	UpdatePlayerHud();
	
}

void UAC_PlayerAmmoManager::UpdatePlayerHud()
{
	if (PlayerRef->PlayerHudref==nullptr)
	{
		FTimerHandle UpdatePlayerHudHandle;
		GetWorld()->GetTimerManager().SetTimer(UpdatePlayerHudHandle,this,&UAC_PlayerAmmoManager::UpdatePlayerHud,0.1f,false);
		
	}
	else
	{
		
	
	PlayerRef->PlayerHudref->SGunAmmoPercent=SgunAmmo/MaxSgunAmmo;
	PlayerRef->PlayerHudref->FireGunAmmoPercent=FiregunAmmo/MaxFiregunAmmo;
	PlayerRef->PlayerHudref->UziAmmoPercent=UziAmmo/MaxUziAmmo;
	}
	
}


bool UAC_PlayerAmmoManager::AddSgunAmmo(float Amount)
{
	if (SgunAmmo>=MaxSgunAmmo)
	{
		return  false;
		
	}
	if (SgunAmmo+Amount<MaxSgunAmmo)
	{
		SgunAmmo+=Amount;
	}
	else
	{
		SgunAmmo=MaxSgunAmmo;
	}
	
	PlayerRef->PlayerHudref->SGunAmmoPercent=SgunAmmo/MaxSgunAmmo;
	return true;
}

bool UAC_PlayerAmmoManager::AddFireGunAmmo(float Amount)
{
	if (FiregunAmmo>=MaxFiregunAmmo)
	{
		return  false;
	}

	if (FiregunAmmo+Amount<MaxFiregunAmmo)
	{
		FiregunAmmo+=Amount;
	}
	else
	{
		FiregunAmmo=MaxFiregunAmmo;
	}
	PlayerRef->PlayerHudref->FireGunAmmoPercent=FiregunAmmo/MaxFiregunAmmo;
	return true;
}

bool UAC_PlayerAmmoManager::AddUziAmmo(float Amount)
{
	
	if (UziAmmo>=MaxUziAmmo)
	{
		return  false;
	}
	if (UziAmmo+Amount<MaxUziAmmo)
	{
		UziAmmo+=Amount;
	}
	else
	{
		UziAmmo=MaxUziAmmo;
	}
	PlayerRef->PlayerHudref->UziAmmoPercent=UziAmmo/MaxUziAmmo;
	return true;
}

void UAC_PlayerAmmoManager::ReduceSGunAmmo(float Amount)
{
	if (SgunAmmo-Amount>=0)
		SgunAmmo-=Amount;
	else
	{
		SgunAmmo=0;
	}
	PlayerRef->PlayerHudref->SGunAmmoPercent=SgunAmmo/MaxSgunAmmo;
	
}

void UAC_PlayerAmmoManager::ReduceFiregunAmmo(float Amount)
{
	if (FiregunAmmo-Amount>=0)
		FiregunAmmo-=Amount;
	else
	{
		FiregunAmmo=0;
	}
	PlayerRef->PlayerHudref->FireGunAmmoPercent=FiregunAmmo/MaxFiregunAmmo;

}

void UAC_PlayerAmmoManager::ReduceUZIAmmo(float Amount)
{

	if (UziAmmo-Amount>=0)
		UziAmmo-=Amount;
	else
	{
		UziAmmo=0;
	}
	PlayerRef->PlayerHudref->UziAmmoPercent=UziAmmo/MaxUziAmmo;

	
}


void UAC_PlayerAmmoManager::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);


}

