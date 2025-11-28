// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PlayerEnums.h"
#include "Components/ActorComponent.h"
#include "AC_PlayerWeaponManager.generated.h"


class UPlayMontageCallbackProxy;
class APlayerBulletPoolManager;
class UPlayerAnimInstance;
class AFireGun;
class ASGun;
class AWeaponBase;
class AVoidWithinCharacter;


USTRUCT(BlueprintType)
struct FWeaponManagerInitializer
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	TMap<PlayerGuns,TSubclassOf<AWeaponBase>> BP_WeaponMap;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	TMap<PlayerGuns,FName> AttachPointMap;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	TMap<PlayerGuns,UAnimMontage*> EquipMontagesMap;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	TMap<PlayerGuns,UAnimMontage*> UnEquipMontagesMap;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	TSubclassOf<APlayerBulletPoolManager> BPPlayerBulletPoolerManager;

	
	
};
	

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class VOIDWITHIN_API UAC_PlayerWeaponManager : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UAC_PlayerWeaponManager();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	

public:	

	UFUNCTION(BlueprintCallable)
	void InitializeWeaponManager(FWeaponManagerInitializer ValuesFromBP);

	bool bNFireDown=false;
	bool bSFireDown=false;
	
	bool GunChangeInProgress=false;
	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	UPROPERTY()
	AVoidWithinCharacter * PlayerRef;
	UPROPERTY()
	UPlayerAnimInstance* PlayerAnimInstanceRef;

	//UPROPERTY(EditAnywhere,BlueprintReadWrite)
//	TSubclassOf<ASGun> SGunBP;
	
	UPROPERTY(BlueprintReadOnly)
	AWeaponBase* CurrentGunRef;
	UPROPERTY()
	AWeaponBase* PreviousGunRef;
	
	
	//UPROPERTY(EditAnywhere,BlueprintReadWrite)
	//TSubclassOf<AFireGun>	FireGunBP;
	

	AWeaponBase* SpawnGun(TSubclassOf<AWeaponBase> BPGunToSpawn);


	void NFireCaller(bool Value);
	void SFireCaller(bool Value);

	void ChangeGun(PlayerGuns ToChangeGun);

	void  ChangeGunState(GunState ToChangeState);
	
	
	PlayerGuns CurrentGun=PlayerGuns::None;
	PlayerGuns PreviosGun=PlayerGuns::None;
	GunState PreviosGunState=GunState::Primary;


	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	TMap<PlayerGuns,bool> IsGunUnlocked;
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	TMap<PlayerGuns,TSubclassOf<AWeaponBase>> BP_WeaponMap;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	TMap<PlayerGuns,FName> AttachPointMap;

	UPROPERTY()
	TMap<PlayerGuns,AWeaponBase*> SpawnnedGunsMap;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	TMap<PlayerGuns,UAnimMontage*> EquipMontagesMap;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	TMap<PlayerGuns,UAnimMontage*> UnEquipMontagesMap;

	UPROPERTY()
	UPlayMontageCallbackProxy* EquipPlayMontageCallbackProxy;

	UFUNCTION()
	void UnEquipMontageCallBack(FName Name);

	UFUNCTION()
	void EquipMontageCallBack(FName Name);


	
	PlayerGuns GlobalToChangeGun;

	
	UPROPERTY()
	UPlayMontageCallbackProxy* UnEquipPlayMontageCallbackProxy;
	
	
	void ChangeToPreviosGun();

	FTimerHandle DelayToSpawnHandle;
	void PostSpawnCallBack();


	PlayerGuns GlobalRefToChangeGun;
	
	void SpawnAllGuns();

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	TSubclassOf<APlayerBulletPoolManager> BPPlayerBulletPoolerManager;

	UPROPERTY()
	APlayerBulletPoolManager* PlayerBulletPoolManagerRef;
	
	GunState CurrentGunState=GunState::Primary;
	

};



