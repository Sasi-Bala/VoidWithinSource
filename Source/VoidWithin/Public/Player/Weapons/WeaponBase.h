// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Player/UI/PlayerHud.h"
#include "VoidWithin/VoidWithinCharacter.h"
#include "WeaponBase.generated.h"

UCLASS()
class VOIDWITHIN_API AWeaponBase : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWeaponBase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UFUNCTION()
	virtual void NFire(bool Value);
	UFUNCTION()
	virtual void SFire(bool Value);
	UFUNCTION()
	virtual void GFire();

	UFUNCTION()
	virtual void ActivateGun();

	UFUNCTION(BlueprintNativeEvent)
	void BPActivateGun();

	UFUNCTION()
	virtual void DeActivateGun();

	UFUNCTION(BlueprintNativeEvent)
	void BPDeactivateGun();
	
	virtual  void DisableGun();

	

	bool bIsGunActive=false;
	UPROPERTY()
	bool bNDown=false;
	UPROPERTY()
	bool bSDown=false;


	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	USkeletalMeshComponent* GunMesh;
	
	UFUNCTION(BlueprintNativeEvent)
	void BPE_NFire(bool Value);
	
	UFUNCTION(BlueprintNativeEvent)
	void BPE_SFire(bool Value);
	

	UPROPERTY()
	AVoidWithinCharacter* PlayerRef;
	UPROPERTY()
	UCameraComponent* PlayerCam;

	UPROPERTY()
	UPlayerAnimInstance* BasePlayerAnimInstance;

};

inline void AWeaponBase::SFire(bool Value)
{
	BPE_NFire(Value);
	PlayerRef->PlayerHudref->HUD_SFire(Value);
}

inline void AWeaponBase::NFire(bool Value)
{
	BPE_NFire(Value);
	PlayerRef->PlayerHudref->HUD_NFire(Value);
}

inline void AWeaponBase::GFire()
{
}