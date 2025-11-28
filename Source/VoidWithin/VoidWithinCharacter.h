// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Logging/LogMacros.h"
#include"PlayerEnums.h"
#include"CableComponent.h"
#include "NiagaraSystem.h"
#include "VoidWithinCharacter.generated.h"


class UPlayerGroundSlamComponent;
class UAC_PlayerAmmoManager;
class UAC_PlayerHealthComponent;
class UPlayerHud;
class UAC_PlayerGrapleVisalHandler;
class AFireGun;
class APlayerBulletPoolManager;
class UAC_PlayerWeaponManager;
class UAC_PlayerSpinLauncher;
class UAC_PlayerCameraHandler;
class UAC_PlayerJumpComponent;
class UAC_PlayerMovementStateHandler;
class ARail;
class UAC_PlayerRailGrindComponent;
class UBoxComponent;
class UAC_PlayerSlideComponent;
class UAC_PlayerDash;
class UAC_PlayerWallRunComponent;
class UAC_PlayerGrapleComponent;
class UPlayerAnimInstance;
class ASGun;
class AWeaponBase;
class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;
struct FInputActionValue;


DECLARE_DELEGATE(AnimationCompleted);
DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

UCLASS(config=Game)
class AVoidWithinCharacter : public ACharacter
{
public:
	virtual void Landed(const FHitResult& Hit) override;

private:
	GENERATED_BODY()



	
	virtual void BeginPlay() override;

	/** Camera boom positioning the camera behind the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;

	/** Follow camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;
	
	/** MappingContext */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputMappingContext* DefaultMappingContext;

	/** Jump Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* JumpAction;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* MoveAction;

public:

	FVector2D MovementVector;


	
	/** Look Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* LookAction;
	UPROPERTY(EditAnywhere)
	UInputAction* NFireAction;
	UPROPERTY(EditAnywhere)
	UInputAction* SFireAction;

	UPROPERTY(EditAnywhere)
	UInputAction* GrappleAction;

	UPROPERTY(BlueprintReadWrite)
	UPlayerHud* PlayerHudref;


public:
	AVoidWithinCharacter();


	UPROPERTY(BlueprintReadWrite)
	USkeletalMeshComponent *LeftGrappleLauncher;


	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UNiagaraSystem* GroundSlamVfx;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UCurveFloat* GroundSlamDamageCurve;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float GroundSlamTraceRadius=500.f;

	UPROPERTY(BlueprintReadWrite)
	USkeletalMeshComponent *RightGrappleLauncher;
	

	UPROPERTY(EditAnywhere)
	TSubclassOf<APlayerBulletPoolManager> BPPlayerBulletPoolerManager;

	
	void ChangeGunState(GunState ToChangeGunState);

	void ChangeGun(PlayerGuns ToChangeGun);



	
	void PlayPlayerAnimation(UAnimMontage* AnimationToPlayer);
	void PlayerAnimationCallBack();

protected:

	/** Called for movement input */
	void Move(const FInputActionValue& Value);

	/** Called for looking input */
	void Look(const FInputActionValue& Value);

	void NFire(const FInputActionValue& Value);

	void SFire(const FInputActionValue& Value);




public:
	
	PlayerGuns CurrentGun=PlayerGuns::None;
	PlayerGuns PreviosGun=PlayerGuns::None;
	GunState PreviosGunState;
	GunState CurrentGunState;


	AnimationCompleted D_AnimationCompleted;
	
	UPlayerAnimInstance* PlayerAnimInstanceRef;
	

			

protected:

	virtual void NotifyControllerChanged() override;

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

public:
	/** Returns CameraBoom subobject **/
	FORCEINLINE class USpringArmComponent* GetCameraBoom() const { return CameraBoom; }
	/** Returns FollowCamera subobject **/
	FORCEINLINE class UCameraComponent* GetFollowCamera() const { return FollowCamera; }

	virtual void Tick(float DeltaSeconds) override;

public:
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UAC_PlayerGrapleComponent* PlayerGrapleComponent;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UAC_PlayerHealthComponent* PlayerHealthComponent;
	
	UPROPERTY(BlueprintReadWrite)
	bool OnGrappleForHud=false;

	UFUNCTION(BlueprintNativeEvent)
	void BPE_UpdateGrappleHud(FVector Location,bool IsVisible);


	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	TSubclassOf<UPlayerHud> BP_PlayerHUD;

	UFUNCTION()
	void ReduceAirControl();
	FTimerHandle RestoreAirControlTimerHandle;
	UFUNCTION()
	void RestoreAirControl();
	

	void BeginGrapleCaller();

	UPROPERTY(EditAnywhere)
	UAC_PlayerWallRunComponent* WallRunComponent;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	FVector2D LookAxisVector;

	UPROPERTY(EditAnywhere)
	UAC_PlayerDash* PlayerDashComponent;

	void DashCaller();

	bool CanAddControllerRotationInput=true;

	/*UPROPERTY(EditAnywhere)
	UCableComponent* LeftHipCable;
	UPROPERTY(EditAnywhere)
	UCableComponent* RightHipCable;*/


	

	UPROPERTY(EditAnywhere)
	UInputAction* DashAction;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UAC_PlayerSlideComponent* PlayerSlideComponent;

	UPROPERTY(EditAnywhere)
	UInputAction* SlideAction;
	
	UPROPERTY(EditAnywhere)
    	UInputAction* SlideAction_Shift;

	UPROPERTY(EditAnywhere)
	UInputAction* SpinGunShootAction;

	void SpinShootCaller();
	
	UFUNCTION()
	void SlideCaller(const FInputActionValue& Value);


	bool bSlideKeyDown=false;
	
	UAC_PlayerRailGrindComponent* PlayerRailGrindComponent;

	ARail* CurrentRailRef;


	UFUNCTION()
	void RailColliderOverlapCallback(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	
	UPROPERTY(EditAnywhere)
	UBoxComponent* RailCollider;

	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	UAC_PlayerMovementStateHandler* MovementStateHandler;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UAC_PlayerGrapleVisalHandler* PlayerGrapleVisalHandler;

	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	UAC_PlayerCameraHandler* CameraHandler;
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	UAC_PlayerSpinLauncher* SpinLauncher;

	UPROPERTY(EditAnywhere)
	UInputAction* GroundSlamAction;

	
	void GroundSlamCaller();
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UPlayerGroundSlamComponent* PlayerGroundSlamComponent;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UAC_PlayerWeaponManager* PlayerWeaponManager;
	
	UPROPERTY(EditAnywhere)
	UAC_PlayerJumpComponent* PlayerJumpComponent;

	
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UAC_PlayerAmmoManager* PlayerAmmoManager;

	UFUNCTION()
	void BeginJumpCaller();

	UPROPERTY(EditAnywhere)
		UInputAction* ChangeToPreviousGunAction;

	void ChangeToPreviosGunCaller();

	UFUNCTION(BlueprintNativeEvent)
	void BPE_ProcessDeath();

};

