// Copyright Epic Games, Inc. All Rights Reserved.

#include "VoidWithinCharacter.h"
#include "Engine/LocalPlayer.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "PlayerGroundSlamComponent.h"
#include "Void_GameInstance.h"
#include "Void_SaveGame.h"
#include "Components/BoxComponent.h"
#include "Enemies/Public/EnemyBase.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Player/PlayerAnimInstance.h"
#include "Player/PlayerActorComponents/AC_PlayerCameraHandler.h"
#include "Player/PlayerActorComponents/AC_PlayerDash.h"
#include "Player/PlayerActorComponents/AC_PlayerGrapleComponent.h"
#include "Player/PlayerActorComponents/AC_PlayerJumpComponent.h"
#include "Player/PlayerActorComponents/AC_PlayerMovementStateHandler.h"
#include "Player/PlayerActorComponents/AC_PlayerRailGrindComponent.h"
#include "Player/PlayerActorComponents/AC_PlayerSlideComponent.h"
#include "Player/PlayerActorComponents/AC_PlayerSpinLauncher.h"
#include "Player/PlayerActorComponents/AC_PlayerWallRunComponent.h"
#include "Player/PlayerActorComponents/AC_PlayerWeaponManager.h"
#include "Player/Bullets/PlayerBulletPoolManager.h"
#include "Player/PlayerActorComponents/AC_PlayerAmmoManager.h"
#include "Player/PlayerActorComponents/AC_PlayerGrapleVisalHandler.h"
#include "Player/PlayerActorComponents/AC_PlayerHealthComponent.h"
#include "Player/Weapons/FireGun/FireGun.h"
#include "Player/Weapons/SGun/SGun.h"
#include "WorldActors/Rail.h"

DEFINE_LOG_CATEGORY(LogTemplateCharacter);

//////////////////////////////////////////////////////////////////////////
// AVoidWithinCharacter


void AVoidWithinCharacter::Landed(const FHitResult& Hit)
{
	Super::Landed(Hit);
	GetCharacterMovement()->GravityScale=1.75;
	if (PlayerGrapleComponent)
	PlayerGrapleComponent->ForceCoolDownReset();
	if (PlayerHudref)
	PlayerHudref->ForceResetGrappleHookCoolDown();
	if (PlayerGroundSlamComponent)
	PlayerGroundSlamComponent->bIsOnCoolDown=false;

	if (	PlayerGroundSlamComponent->OnGroundSlam)
	{

		PlayerGroundSlamComponent->OnGroundSlam=false;
		FRotator Orientation = FRotationMatrix::MakeFromZ(Hit.ImpactNormal).Rotator();

		//FRotator Orientation=		UKismetMathLibrary::MakeRotationFromAxes(GetActorForwardVector(),GetActorRightVector(),Hit.ImpactNormal);
		if (GroundSlamVfx)
	UNiagaraComponent* SlamRef=	UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(),GroundSlamVfx,
            GetActorLocation()-(GetCapsuleComponent()->GetScaledCapsuleHalfHeight()*FVector(0,0,1)),Orientation, FVector(1.f),true,true,ENCPoolMethod::AutoRelease);

	
		TArray<TEnumAsByte<EObjectTypeQuery>> traceobj= {ObjectTypeQuery7};

		TArray<FHitResult> GroundSlamHitResults;
		UKismetSystemLibrary::SphereTraceMultiForObjects(GetWorld(),GetActorLocation(),GetActorLocation(),GroundSlamTraceRadius,traceobj,false,TArray<AActor*>{this},EDrawDebugTrace::None,GroundSlamHitResults,true);

		TArray<AActor*> ActorsToIgnore;
		
		ActorsToIgnore.Empty();
		
		for (FHitResult Result : GroundSlamHitResults)
	{
		FDamageToEnemyInfo DamageToEnemyInfo;

			
		float CalculatedDamage=GroundSlamDamageCurve->GetFloatValue(this->PlayerHealthComponent->CurrentArmour);
			
		UVoid_GameInstance* GI=Cast<UVoid_GameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
			
		float FirePower=	GI->GrantDifficultyDataMap[GI->CurrentDifficulty].FirePower;
			
		DamageToEnemyInfo.Amount=CalculatedDamage*FirePower;
			DamageToEnemyInfo.BulletType=BulletType::GroundSlam;

		DamageToEnemyInfo.HitComponent=Cast<UPrimitiveComponent>(Result.Component);
		DamageToEnemyInfo.HitLocation=Result.Location;
		DamageToEnemyInfo.BulletType=BulletType::SGunPrimary;
			if (!Result.Component.IsValid())
				return;
			
		if (IIDamagable* DamagableActor = Cast<IIDamagable>(Result.Component->GetOwner()))
		{
			if (!Result.Component->GetOwner())
				return; 
			if (Result.Component->GetOwner()->Implements<UIDamagable>())
			if (!ActorsToIgnore.Contains(Result.Component->GetOwner()))
			{
				DamagableActor->DamageToEnemy(DamageToEnemyInfo);
				if (PlayerHudref)
				this->PlayerHudref->GroundSlamHitEffect();
				if (Result.GetActor())
				ActorsToIgnore.Add(Result.Component->GetOwner());
			}
		}
	}



		//SlamRef->SetCustomTimeDilation(1.2);
	}
	
	
	
	if (bSlideKeyDown&&(MovementStateHandler->CurrentState==PlayerMovementStates::Jumping||MovementStateHandler->CurrentState==PlayerMovementStates::Grapling))
		PlayerSlideComponent->BeginSlide();
	else
	{
		
	
	if (MovementStateHandler->CurrentState!=PlayerMovementStates::Sliding)
	if (!(Cast<ARail>(Hit.GetActor())))
	{
	MovementStateHandler->ChangeMovementState(PlayerMovementStates::Walking);
		PlayerJumpComponent->CurrentJumpCount=0;
		
	
	}
	}
}

void AVoidWithinCharacter::BeginPlay()
{
	Super::BeginPlay();
	PlayerHudref=CreateWidget<UPlayerHud>(GetWorld(),BP_PlayerHUD,FName("PlayerHUD"));
	PlayerHudref->AddToViewport();
	GetWorld()->SpawnActor<APlayerBulletPoolManager>(BPPlayerBulletPoolerManager,FVector::ZeroVector,FRotator::ZeroRotator);
	
	RailCollider->OnComponentBeginOverlap.AddDynamic(this,&AVoidWithinCharacter::RailColliderOverlapCallback);
	PlayerAnimInstanceRef =Cast<UPlayerAnimInstance>(GetMesh()->GetAnimInstance());

	PlayerHudref->CurrentGun=PlayerWeaponManager->CurrentGun;
	
}

AVoidWithinCharacter::AVoidWithinCharacter()
{
	MovementStateHandler=CreateDefaultSubobject<UAC_PlayerMovementStateHandler>(FName("PlayerMovementStateHandler"));
	PlayerGrapleVisalHandler=CreateDefaultSubobject<UAC_PlayerGrapleVisalHandler>(FName("PlayerGrapleVisualHandlerComp"));
	PlayerGrapleComponent=CreateDefaultSubobject<UAC_PlayerGrapleComponent>(FName("PlayerGrapleComonent"));
	WallRunComponent=CreateDefaultSubobject<UAC_PlayerWallRunComponent>(FName("PlayerWallRunComponent"));
	PlayerDashComponent=CreateDefaultSubobject<UAC_PlayerDash>(FName("PlayerDash"));
	PlayerSlideComponent=CreateDefaultSubobject<UAC_PlayerSlideComponent>(FName("PlayerSlide"));
	PlayerRailGrindComponent=CreateDefaultSubobject<UAC_PlayerRailGrindComponent>(FName("PlayerRailGrindComponent"));
	PlayerJumpComponent=CreateDefaultSubobject<UAC_PlayerJumpComponent>(FName("PlayerJumpComponent"));
	CameraHandler=CreateDefaultSubobject<UAC_PlayerCameraHandler>(FName("CameraHandlerComponent"));
SpinLauncher=CreateDefaultSubobject<UAC_PlayerSpinLauncher>(FName("SpinLauncher"));
	RailCollider=CreateDefaultSubobject<UBoxComponent>(FName("RailCollider"));
	RailCollider->SetupAttachment(GetCapsuleComponent());

	PlayerWeaponManager=CreateDefaultSubobject<UAC_PlayerWeaponManager>(FName("PlayerWeaponManager"));

	PlayerHealthComponent=CreateDefaultSubobject<UAC_PlayerHealthComponent>(FName("PlayerHealthComp"));

	PlayerAmmoManager=CreateDefaultSubobject<UAC_PlayerAmmoManager>(FName("PlayerAmmoManager"));
	PlayerGroundSlamComponent=CreateDefaultSubobject<UPlayerGroundSlamComponent>(FName("PlayerGroundSlam"));
	

	/*
	LeftHipCable=CreateDefaultSubobject<UCableComponent>("LeftHipCable");
	LeftHipCable->SetupAttachment(GetMesh(),FName("None"));
	RightHipCable=CreateDefaultSubobject<UCableComponent>("RightHipCable");
	RightHipCable->SetupAttachment(GetMesh(),FName("None"));
	*/

	
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
		
	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true; // Character moves in the direction of input...	
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f); // ...at this rotation rate

	// Note: For faster iteration times these variables, and many more, can be tweaked in the Character Blueprint
	// instead of recompiling to adjust them
	GetCharacterMovement()->JumpZVelocity = 700.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

	// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f; // The camera follows at this distance behind the character	
	CameraBoom->bUsePawnControlRotation = true; // Rotate the arm based on the controller
	CameraBoom->SetupAttachment(GetMesh(),TEXT("CamSocket"));

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName); // Attach the camera to the end of the boom and let the boom adjust to match the controller orientation
	FollowCamera->bUsePawnControlRotation = false; // Camera does not rotate relative to arm

	// Note: The skeletal mesh and anim blueprint references on the Mesh component (inherited from Character) 
	// are set in the derived blueprint asset named ThirdPersonCharacter (to avoid direct content references in C++)
}

//////////////////////////////////////////////////////////////////////////
// Input

void AVoidWithinCharacter::NotifyControllerChanged()
{
	Super::NotifyControllerChanged();

	// Add Input Mapping Context
	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}
}

void AVoidWithinCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		
		// Jumping
		EnhancedInputComponent->BindAction(SpinGunShootAction,ETriggerEvent::Started,this,&AVoidWithinCharacter::SpinShootCaller);
		
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &AVoidWithinCharacter::BeginJumpCaller);
	//	EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AVoidWithinCharacter::Move);
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Completed, this, &AVoidWithinCharacter::Move);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AVoidWithinCharacter::Look);
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Completed, this, &AVoidWithinCharacter::Look);

		EnhancedInputComponent->BindAction(NFireAction,ETriggerEvent::Triggered,this,&AVoidWithinCharacter::NFire);

		
		EnhancedInputComponent->BindAction(SFireAction,ETriggerEvent::Triggered,this,&AVoidWithinCharacter::SFire);
		
		EnhancedInputComponent->BindAction(GrappleAction,ETriggerEvent::Triggered,this,&AVoidWithinCharacter::BeginGrapleCaller);

		EnhancedInputComponent->BindAction(DashAction,ETriggerEvent::Triggered,this,&AVoidWithinCharacter::DashCaller);
		EnhancedInputComponent->BindAction(SlideAction,ETriggerEvent::Triggered,this,&AVoidWithinCharacter::SlideCaller);
		EnhancedInputComponent->BindAction(SlideAction_Shift,ETriggerEvent::Triggered,this,&AVoidWithinCharacter::SlideCaller);

		EnhancedInputComponent->BindAction(ChangeToPreviousGunAction,ETriggerEvent::Triggered,this,&AVoidWithinCharacter::ChangeToPreviosGunCaller);

		EnhancedInputComponent->BindAction(GroundSlamAction,ETriggerEvent::Started,this,&AVoidWithinCharacter::GroundSlamCaller);
		
		
	}
	else
	{
		UE_LOG(LogTemplateCharacter, Error, TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

void AVoidWithinCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	
	
	//AddControllerYawInput(LookAxisVector.X);
}


void AVoidWithinCharacter::BPE_UpdateGrappleHud_Implementation(FVector Location, bool IsVisible)
{
}

void AVoidWithinCharacter::ReduceAirControl()
{
	GetCharacterMovement()->AirControl=0;
	if (RestoreAirControlTimerHandle.IsValid())
	{
		GetWorld()->GetTimerManager().ClearTimer(RestoreAirControlTimerHandle);
	}
	GetWorld()->GetTimerManager().SetTimer(RestoreAirControlTimerHandle,this,&AVoidWithinCharacter::RestoreAirControl,0.35f,false);
}

void AVoidWithinCharacter::RestoreAirControl()
{
	GetCharacterMovement()->AirControl=0.35f;
}

void AVoidWithinCharacter::BeginGrapleCaller()
{
	PlayerGrapleComponent->BeginGraple();
	PlayerGroundSlamComponent->OnGroundSlam=false;
}

void AVoidWithinCharacter::DashCaller()
{
	PlayerDashComponent->EngageDash();
}

void AVoidWithinCharacter::SpinShootCaller()
{
	SpinLauncher->LaunchSpinner();
}

void AVoidWithinCharacter::SlideCaller(const FInputActionValue& Value)
{
	bSlideKeyDown=Value.Get<bool>();
	if (bSlideKeyDown)
	PlayerSlideComponent->BeginSlide();
	PlayerGroundSlamComponent->OnGroundSlam=false;
	
}

void AVoidWithinCharacter::RailColliderOverlapCallback(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	
	
	if (Cast<ARail>(OtherActor))
{
		if (Cast<ARail>(OtherActor)!=CurrentRailRef)
		{
			
			{
				//PlayerRailGrindComponent->StopRailGrind();
				CurrentRailRef=Cast<ARail>(OtherActor);
				PlayerRailGrindComponent->BeginRailGrind(CurrentRailRef);
			}
		}

}
	
}

void AVoidWithinCharacter::GroundSlamCaller()
{

	PlayerGroundSlamComponent->BeginGroundSlam();
}

void AVoidWithinCharacter::BeginJumpCaller()
{
	PlayerJumpComponent->BeginJump();
	PlayerGroundSlamComponent->OnGroundSlam=false;
}

void AVoidWithinCharacter::ChangeToPreviosGunCaller()
{
	PlayerWeaponManager->ChangeToPreviosGun();
}

void AVoidWithinCharacter::BPE_ProcessDeath_Implementation()
{
}


void AVoidWithinCharacter::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
		MovementVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		// find out which way is forward
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// get forward vector
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	
		// get right vector 
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		// add movement 
		AddMovementInput(ForwardDirection, MovementVector.Y);
		AddMovementInput(RightDirection, MovementVector.X);
		
	}
	if (MovementStateHandler->CurrentState==PlayerMovementStates::Walking&&(!GetCharacterMovement()->IsFalling()))
	{
		if (MovementVector==FVector2d::ZeroVector)
		{
			GetCharacterMovement()->Velocity=FVector::ZeroVector;
		}
	}
}

void AVoidWithinCharacter::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	UVoid_GameInstance* GI=Cast<UVoid_GameInstance>(GetGameInstance());
	 LookAxisVector = Value.Get<FVector2D>();
	FVector2d FinalVector=LookAxisVector;

	if (GI)
	if (GI->SaveGameInstance)
	{
		LookAxisVector*=GI->SaveGameInstance->Current_All_Void_SaveData.MouseControls.MouseSensitivity;

	bool InvertY=GI->SaveGameInstance->Current_All_Void_SaveData.MouseControls.bInvertY;
	
	if (InvertY)
    {
        FinalVector.X=LookAxisVector.X;
		FinalVector.Y=-LookAxisVector.Y;
    }
	else
	{
		FinalVector=LookAxisVector;
	}
	}

	if (Controller != nullptr)
	{
		//if (CanAddControllerRotationInput)
		AddControllerYawInput(FinalVector.X);
		AddControllerPitchInput(FinalVector.Y);
	}
}

void AVoidWithinCharacter::NFire(const FInputActionValue& Value)
{
	if (PlayerWeaponManager)
PlayerWeaponManager->NFireCaller(Value.Get<bool>());	


}

void AVoidWithinCharacter::SFire(const FInputActionValue& Value)
{
	if (PlayerWeaponManager)
		PlayerWeaponManager->SFireCaller(Value.Get<bool>());	
	
}

void AVoidWithinCharacter::ChangeGunState(GunState ToChangeState)
{

	PlayerAnimInstanceRef->CurrentGunState=ToChangeState;
	PreviosGunState=CurrentGunState;
	CurrentGunState=ToChangeState;
}

void AVoidWithinCharacter::ChangeGun(PlayerGuns ToChangeGun)
{
	PlayerAnimInstanceRef->CurrentGun=ToChangeGun;
	PreviosGun=CurrentGun;
	CurrentGun=ToChangeGun;
	
}
void AVoidWithinCharacter::PlayPlayerAnimation(UAnimMontage* AnimationToPlayer)
{
	FTimerHandle CallbackHandle;
	float duration=	GetMesh()->GetAnimInstance()->Montage_Play(AnimationToPlayer,1);
	GetWorld()->GetTimerManager().SetTimer(CallbackHandle,this,&AVoidWithinCharacter::PlayerAnimationCallBack,duration,false);

}

void AVoidWithinCharacter::PlayerAnimationCallBack()
{
	if (D_AnimationCompleted.IsBound())
	D_AnimationCompleted.Execute();
}
