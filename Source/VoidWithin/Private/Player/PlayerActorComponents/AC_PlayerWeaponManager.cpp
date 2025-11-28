// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/PlayerActorComponents/AC_PlayerWeaponManager.h"

#include "PlayMontageCallbackProxy.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Player/PlayerAnimInstance.h"
#include "Player/Bullets/PlayerBulletPoolManager.h"
#include "Player/UI/PlayerHud.h"
#include "Player/Weapons/WeaponBase.h"
#include "Player/Weapons/FireGun/FireGun.h"
#include "Player/Weapons/SGun/SGun.h"
#include "Player/Weapons/TripleBlast/TripleBlast.h"
#include "VoidWithin/VoidWithinCharacter.h"



// Sets default values for this component's properties
UAC_PlayerWeaponManager::UAC_PlayerWeaponManager()
{
	
	PrimaryComponentTick.bCanEverTick = true;

}

	

void UAC_PlayerWeaponManager::UnEquipMontageCallBack(FName Name)
{
		
	
	
	PlayerAnimInstanceRef->CurrentGunState=GunState::Primary;
	
	UAnimMontage* EquipMontage=EquipMontagesMap.FindChecked(GlobalToChangeGun);
	PlayerRef->GetMesh()->GetAnimInstance()->Montage_Play(EquipMontage);
	EquipPlayMontageCallbackProxy=UPlayMontageCallbackProxy::CreateProxyObjectForPlayMontage(PlayerRef->GetMesh(),EquipMontage);
	EquipPlayMontageCallbackProxy->OnNotifyBegin.AddDynamic(this,&UAC_PlayerWeaponManager::EquipMontageCallBack);
	
	PreviosGun=CurrentGun;
	CurrentGun=GlobalToChangeGun;
	PreviousGunRef=CurrentGunRef;
	PreviousGunRef->DeActivateGun();
	PreviousGunRef->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
	PreviousGunRef->SetActorLocation(FVector::ZeroVector);
	CurrentGunRef=SpawnnedGunsMap.FindChecked(GlobalToChangeGun);
	CurrentGunRef->AttachToComponent(PlayerRef->GetMesh(),FAttachmentTransformRules::SnapToTargetNotIncludingScale,AttachPointMap.FindChecked(GlobalToChangeGun));
	CurrentGunRef->ActivateGun();

}

void UAC_PlayerWeaponManager::EquipMontageCallBack(FName Name)
{
	PlayerRef->PlayerHudref->CurrentGun=GlobalRefToChangeGun;
	PlayerRef->PlayerHudref->UpdateAimImage();
	PlayerRef->PlayerHudref->UpdateGunAmmo();
	
			if (Name==FName("ChangeState"))
			{
				PlayerAnimInstanceRef->CurrentGun=GlobalToChangeGun;
				GunChangeInProgress=false;
			}
	if (Name==FName("ActivateGun"))
	{
		if (bSFireDown)
		{
			CurrentGunRef->SFire(true);
		}
		if (bNFireDown)
		{
			CurrentGunRef->NFire(true);
		}
		CurrentGunRef->bIsGunActive=true;
	}

			
		
	
}

void UAC_PlayerWeaponManager::ChangeToPreviosGun()
{
	
	ChangeGun(PreviosGun);
}

void UAC_PlayerWeaponManager::PostSpawnCallBack()
{
	PreviousGunRef=SpawnnedGunsMap.FindChecked(PlayerGuns::SGun);
	PreviousGunRef->DeActivateGun();
	CurrentGunRef=SpawnnedGunsMap.FindChecked(PlayerGuns::FireGun);
	
	CurrentGunRef->ActivateGun();

	PlayerAnimInstanceRef->CurrentGun=PlayerGuns::FireGun;	
	PlayerAnimInstanceRef->CurrentGunState=GunState::Primary;

	
	FName AttachPointName = AttachPointMap[PlayerGuns::FireGun];

	CurrentGunRef->AttachToComponent(PlayerRef->GetMesh(),FAttachmentTransformRules::SnapToTargetNotIncludingScale,AttachPointName);

	
}

void UAC_PlayerWeaponManager::SpawnAllGuns()
{
	
	
	if (TSubclassOf<AWeaponBase>* FireGunClass = BP_WeaponMap.Find(PlayerGuns::FireGun))
	{
		SpawnnedGunsMap.Add(PlayerGuns::FireGun, SpawnGun(*FireGunClass));
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("FireGun BP not found in BP_WeaponMap!"));
	}

	if (TSubclassOf<AWeaponBase>* SGunClass = BP_WeaponMap.Find(PlayerGuns::SGun))
	{
		SpawnnedGunsMap.Add(PlayerGuns::SGun, SpawnGun(*SGunClass));
	}
	
	if (TSubclassOf<AWeaponBase>* ATripleBlastClass = BP_WeaponMap.Find(PlayerGuns::TripleBlaster))
	{
		SpawnnedGunsMap.Add(PlayerGuns::TripleBlaster, SpawnGun(*ATripleBlastClass));
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("SGun BP not found in BP_WeaponMap!"));
	}
	

	
	
}

void UAC_PlayerWeaponManager::BeginPlay()
{
	Super::BeginPlay();
	
	PlayerBulletPoolManagerRef=GetWorld()->SpawnActor<APlayerBulletPoolManager>(BPPlayerBulletPoolerManager,FVector::ZeroVector,FRotator::ZeroRotator);
	
	PlayerRef=Cast<AVoidWithinCharacter>(this->GetOwner());
	if (PlayerRef)
		PlayerAnimInstanceRef=Cast<UPlayerAnimInstance>(PlayerRef->GetMesh()->GetAnimInstance());
	SpawnAllGuns();
	
	
	PreviousGunRef=SpawnnedGunsMap.FindChecked(PlayerGuns::SGun);
	if (PreviousGunRef)
	PreviousGunRef->DeActivateGun();
	CurrentGunRef=SpawnnedGunsMap.FindChecked(PlayerGuns::TripleBlaster);
	if (CurrentGunRef)
	{
	CurrentGunRef->ActivateGun();

	PlayerAnimInstanceRef->CurrentGun=PlayerGuns::TripleBlaster;
	PlayerAnimInstanceRef->CurrentGunState=GunState::Primary;

	
	FName AttachPointName = AttachPointMap[PlayerGuns::TripleBlaster];

	CurrentGunRef->AttachToComponent(PlayerRef->GetMesh(),FAttachmentTransformRules::SnapToTargetNotIncludingScale,AttachPointName);
		
		CurrentGun=PlayerGuns::TripleBlaster;
		PreviosGun=PlayerGuns::SGun;
		
		if (PlayerRef->PlayerHudref)
		PlayerRef->PlayerHudref->CurrentGun=CurrentGun;
		
	
	}
	
}

void UAC_PlayerWeaponManager::InitializeWeaponManager(FWeaponManagerInitializer ValuesFromBP)
{

	
	AttachPointMap=ValuesFromBP.AttachPointMap;
	EquipMontagesMap	=ValuesFromBP.EquipMontagesMap;
	BP_WeaponMap	=ValuesFromBP.BP_WeaponMap;
	UnEquipMontagesMap	=ValuesFromBP.UnEquipMontagesMap;
	BPPlayerBulletPoolerManager=	ValuesFromBP.BPPlayerBulletPoolerManager;


	
}


void UAC_PlayerWeaponManager::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	
}

AWeaponBase*  UAC_PlayerWeaponManager::SpawnGun(TSubclassOf<AWeaponBase> BPGunToSpawn)
{
	
	AWeaponBase *SpawnedGun;
	
	FActorSpawnParameters SpawnParams;
	SpawnParams.Instigator=PlayerRef;
	SpawnedGun=GetWorld()->SpawnActor<AWeaponBase>(BPGunToSpawn,FVector::ZeroVector,FRotator::ZeroRotator,SpawnParams);
	return SpawnedGun;
}

void UAC_PlayerWeaponManager::NFireCaller(bool Value)
{
	bNFireDown=Value;
	if (!GunChangeInProgress)
	if (CurrentGunRef)
		CurrentGunRef->NFire(Value);
	
}

void UAC_PlayerWeaponManager::SFireCaller(bool Value)
{

	bSFireDown=Value;
	if (!GunChangeInProgress)
	if (CurrentGunRef)
		CurrentGunRef->SFire(Value);
	
}


void UAC_PlayerWeaponManager::ChangeGun(PlayerGuns ToChangeGun)
{

	if (*(IsGunUnlocked.Find(ToChangeGun)))
	{
		
	if (!GunChangeInProgress)
	{

	if (CurrentGun==PlayerGuns::SGun)
	{
		if (CurrentGunRef->bSDown)
		PlayerRef->PlayerHudref->UpdateSGunAim(GunState::Primary);
	}
		

	GlobalRefToChangeGun=ToChangeGun;
		
		CurrentGunRef->bIsGunActive=false;
		GunChangeInProgress=true;
	CurrentGunRef->DisableGun();
	GlobalToChangeGun=ToChangeGun;
	UAnimMontage * UnEquipMontage= UnEquipMontagesMap.FindChecked(CurrentGun);
	PlayerRef->GetMesh()->GetAnimInstance()->Montage_Play(UnEquipMontage);
	UnEquipPlayMontageCallbackProxy=UPlayMontageCallbackProxy::CreateProxyObjectForPlayMontage(PlayerRef->GetMesh(),UnEquipMontage);
	UnEquipPlayMontageCallbackProxy->OnNotifyBegin.AddDynamic(this,&UAC_PlayerWeaponManager::UnEquipMontageCallBack);
	}
		
	}
	
}

void UAC_PlayerWeaponManager::ChangeGunState(GunState ToChangeState)
{
	PlayerAnimInstanceRef->CurrentGunState=ToChangeState;
	PreviosGunState=CurrentGunState;
	CurrentGunState=ToChangeState;
	
}

