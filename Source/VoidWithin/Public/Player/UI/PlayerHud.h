// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PlayerEnums.h"
#include "Blueprint/UserWidget.h"
#include "Components/EditableTextBox.h"
#include "Components/TextBlock.h"
#include "PlayerHud.generated.h"

class UProgressBar;
/**
 * 
 */
UCLASS()
class VOIDWITHIN_API UPlayerHud : public UUserWidget
{
	GENERATED_BODY()
public:
//	UPROPERTY(BlueprintReadWrite,meta = (BindWidget))
	//float HealthPercent;
	//UPROPERTY(BlueprintReadWrite,meta = (BindWidget))
//	UProgressBar* HealthBarRef;

	UFUNCTION(BlueprintNativeEvent)
	void ShowHitEffect();

	UFUNCTION(BlueprintNativeEvent)
	void EnemyGotHit();

	UFUNCTION(BlueprintNativeEvent)
	void StartGrappleHookCooldowm();

	UFUNCTION(BlueprintNativeEvent)
	void ForceResetGrappleHookCoolDown();

	UFUNCTION(BlueprintNativeEvent)
	void GroundSlamHitEffect() ;


	UFUNCTION(BlueprintNativeEvent)
	void EnemyDied();

	UPROPERTY(BlueprintReadWrite)
	float FireGunActualAlpha=0;

	
	UPROPERTY(BlueprintReadWrite,meta = (BindWidget))
	float SGunAmmoPercent;

	UPROPERTY(BlueprintReadWrite,meta = (BindWidget))
	float FireGunAmmoPercent;

	UPROPERTY(BlueprintReadWrite,meta = (BindWidget))
	float UziAmmoPercent;

	
	
	UFUNCTION(BlueprintNativeEvent)
	void UpdateGunAmmo();

	

	UFUNCTION(BlueprintNativeEvent)
	void UpdateSlideHud();

	UFUNCTION(BlueprintNativeEvent)
	void UpdateSlideJump();

	UFUNCTION(BlueprintNativeEvent)
	void UpdateSGunPercent(float Amount);


	UPROPERTY(BlueprintReadWrite,meta=(BindWidget))
	UTextBlock* HealthTextBoxRef;
	
	UPROPERTY(BlueprintReadWrite)
	PlayerGuns CurrentGun=PlayerGuns::None;
	UFUNCTION(BlueprintNativeEvent)
	void UpdateAimImage();

	UFUNCTION(BlueprintNativeEvent)
	void UpdateSGunAim(GunState ToChangeState);

	UFUNCTION(BlueprintNativeEvent)
	void StartFireGunUpdate();
	UFUNCTION(BlueprintNativeEvent)
	void StopFireGunUpdate();


	UPROPERTY(BlueprintReadOnly)
	float FireGunAlpha;

	UFUNCTION(BlueprintNativeEvent)
	void HUD_NFire(bool Vlaue);

	UFUNCTION(BlueprintNativeEvent)
	void HUD_SFire(bool Vlaue);

	UFUNCTION(BlueprintNativeEvent)
	void BPESGunNFire();

	UFUNCTION(BlueprintNativeEvent)
	void BPESGUnSFire();
	
	
};
