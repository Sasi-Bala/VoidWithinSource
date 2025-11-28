// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/Weapons/SGun/SGun.h"


#include "Camera/CameraComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"
#include "Void_GameInstance.h"
#include "Animation/AnimInstance.h"
#include "DamageSystem/IDamagable.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Player/PlayerAnimInstance.h"
#include "Player/Bullets/PlayerBulletPoolManager.h"
#include "Player/PlayerActorComponents/AC_PlayerWeaponManager.h"
#include "Player/Bullets/SGunSBullet.h"
#include "Player/PlayerActorComponents/AC_PlayerAmmoManager.h"
#include "Player/PlayerActorComponents/AC_PlayerHealthComponent.h"
#include "Player/PlayerActorComponents/AC_PlayerMovementStateHandler.h"	
#include "Player/UI/PlayerHud.h"

#include "Player/Weapons/SGun/SGunAnimInstance.h"
#include "Player/Weapons/SGun/SGunNFireRecoilComponent.h"
#include "Player/Weapons/SGun/SGunSFireCamShakeComponent.h"

class UVoid_GameInstance;

void ASGun::BeginPlay()
{
	Super::BeginPlay();
	SGunAnimInstance=Cast<USGunAnimInstance>(GunMesh->GetAnimInstance());
	NFireSpawnTrails();
	APlayerBulletPoolManager::GetInstance()->RegisterPool(BP_SBullet,1);
	LeftPistonVFX->SetHiddenInGame(true);
	RightPistonVFX->SetHiddenInGame(true);
	AVoidWithinCharacter* CharRef=Cast<AVoidWithinCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(),0));
	PlayerAmmoManagerRef=CharRef->PlayerAmmoManager;
}

void ASGun::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}




void ASGun::NFireSpawnTrails()
{
	if (GetWorld())
	MuzzleFlashNiagaraComponent=UNiagaraFunctionLibrary::SpawnSystemAttached(MuzzleFlashNiagaraSystem,GunMesh,FName("FlashLoc"),FVector(0),FRotator(0),EAttachLocation::SnapToTarget,false,false);
	if (GetWorld())
	SFireFlashComponent=UNiagaraFunctionLibrary::SpawnSystemAttached(SFireFlash,GunMesh,FName("SFireFlashLoc"),FVector(0),FRotator(0),EAttachLocation::SnapToTarget,false,false);
SFireFlashComponent->SetFirstPersonPrimitiveType(EFirstPersonPrimitiveType::FirstPerson);
	for (int i=0;i<NfirePelletCount;i++)
	{
		if (GetWorld())
		BulletPartile.Add(UNiagaraFunctionLibrary::SpawnSystemAtLocation(this,BulletNiagaraSystem,GetActorLocation(),GetActorRotation(),FVector(1),false,false));
	}
}
void ASGun::NFire(bool Value)
{
	
	Super::NFire(Value);
	SGunAnimInstance->BPE_NFire(Value);
	bNFireDown=Value;
	bNDown=Value;
	NClick=true;
	if (Value)

	{

			GetWorld()->GetTimerManager().SetTimer(NFireRepeatHandle,this,&ASGun::NFireRepeatCallBack,0.01f,true);

	}
	else
	{
		if (NFireRepeatHandle.IsValid())
		{
			
			GetWorld()->GetTimerManager().ClearTimer(NFireRepeatHandle);
		}
	}
	
	
}
void ASGun::SFire(bool Value)
{
	
	Super::SFire(Value);

	SGunAnimInstance->BPE_SFire(Value);
	bSDown=Value;
	
	NClick=false;

	if (!Value)
	{
		if (NFireRepeatHandle.IsValid())
		{
			
			GetWorld()->GetTimerManager().ClearTimer(NFireRepeatHandle);
		}
	}	
	
	GFire();
}

void ASGun::GFire()
{
	Super::GFire();
	
	if (bSDown)
	{
		
		if (!NClick&&!bSReady&&!bSwitchingToSFire)
		{
			ReadyUpSMode();
		}
		if (NClick&&!bSfired&&bSReady&&!bSwitchingToSFire)
		{
			if ((PlayerAmmoManagerRef->SgunAmmo-SFireAmmoCost)>=0)
			{
				PlayerAmmoManagerRef->ReduceSGunAmmo(SFireAmmoCost);
				StartSFire();
			}
		}
	}
	if (!bSDown)
	{
		
		if (!bNfired&&bNDown&&!bSReady&&!bSwitchingToSFire)
		{
			
			StartNFire();
		}
		
		if (!NClick)
		{
			
			ReleaseSMode();
		}
		
	}
	
}

ASGun::ASGun()
{
	LeftPistonVFX=CreateDefaultSubobject<UNiagaraComponent>(FName("LeftPistonVFX"));
	LeftPistonVFX->SetFirstPersonPrimitiveType(EFirstPersonPrimitiveType::FirstPerson);
	LeftPistonVFX->SetupAttachment(GunMesh,FName("Piston_Back_L"));
	RightPistonVFX=CreateDefaultSubobject<UNiagaraComponent>(FName("RightPistonVFX"));
	RightPistonVFX->SetFirstPersonPrimitiveType(EFirstPersonPrimitiveType::FirstPerson);
	RightPistonVFX->SetupAttachment(GunMesh,FName("Piston_Back_R"));
	SFireCamShakeComponent=CreateDefaultSubobject<USGunSFireCamShakeComponent>(FName("SFireCamShakeCompoent"));
	UsGunNFireRecoilComponent=CreateDefaultSubobject<USGunNFireRecoilComponent>(FName("UsGunNFireRecoilComponent"));
}

void ASGun::StartNFire()
{
	if ((PlayerAmmoManagerRef->SgunAmmo-NFireAmmoCost)>=0)
	{
		BPE_SGun_NFire();
		PlayerAmmoManagerRef->ReduceSGunAmmo(NFireAmmoCost);
		
	NFireCamShakeRef=	UGameplayStatics::GetPlayerCameraManager(GetWorld(),0)->StartCameraShake(NFireCamShake);
	bNfired=true;
	UsGunNFireRecoilComponent->StartRecoil();
	GunMesh->GetAnimInstance()->Montage_Play(SGunNFireMontage_Gun);	
	GetWorld()->GetTimerManager().SetTimer(NfireResetHandle,this,&ASGun::ResetNfire,NFireRate,false);
	FVector ConeForwardDirection=PlayerCam->GetForwardVector();
	const  TArray<TEnumAsByte<EObjectTypeQuery> >  TraceObjs={EObjectTypeQuery::ObjectTypeQuery7};
	if (PlayerRef->MovementStateHandler->CurrentState==PlayerMovementStates::Sliding)
	{
		PlayerRef->PlayPlayerAnimation(PlayerNFireSlideMontage);
	}
	else
	{
	PlayerRef->PlayPlayerAnimation(PlayerNFireMontage);
	}
	for(int i=0;i<NfirePelletCount;i++)
	{


		
		FVector RandomConeVector= UKismetMathLibrary::RandomUnitVectorInConeInDegrees(ConeForwardDirection,BulletSpreadConeHalfAngle);
		FVector TraceEndLoc=(RandomConeVector*TraceDistance)+PlayerCam->GetComponentLocation();
		FVector TipLoc=GetTipLoc();
		FVector TraceStartLoc=	PlayerCam->GetComponentLocation();
		FHitResult Hit;
		UKismetSystemLibrary::SphereTraceSingleForObjects(this,TraceStartLoc,TraceEndLoc,24,TraceObjs,false,TArray<AActor*>{this},ShowNFireTrace?EDrawDebugTrace::ForDuration:EDrawDebugTrace::None,Hit,true);
		//UKismetSystemLibrary::LineTraceSingleForObjects(this,TraceStartLoc,TraceEndLoc,TraceObjs,false,TArray<AActor*>{this},ShowNFireTrace?EDrawDebugTrace::ForDuration:EDrawDebugTrace::None,Hit,true);


		
		PlayerRef->PlayerHudref->BPESGunNFire();

		if (Hit.IsValidBlockingHit())
		{
			FDamageToEnemyInfo DamageToEnemyInfo;

			
			float CalculatedDamage=NFireDamageCurve->GetFloatValue(PlayerRef->PlayerHealthComponent->CurrentArmour);
			
			UVoid_GameInstance* GI=Cast<UVoid_GameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
			float FirePower=	GI->GrantDifficultyDataMap[GI->CurrentDifficulty].FirePower;
			
			DamageToEnemyInfo.Amount=CalculatedDamage*FirePower;
			
			DamageToEnemyInfo.HitComponent=Cast<UPrimitiveComponent>(Hit.Component);
			DamageToEnemyInfo.HitLocation=Hit.Location;
			DamageToEnemyInfo.BulletType=BulletType::SGunPrimary;
			IIDamagable* DamagableActor = Cast<IIDamagable>(Hit.Component->GetOwner());
			if (DamagableActor)
			{
				DamagableActor->DamageToEnemy(DamageToEnemyInfo);
			}
		}
		
		MuzzleFlashNiagaraComponent->Activate();
		MuzzleFlashNiagaraComponent->FirstPersonPrimitiveType=EFirstPersonPrimitiveType::FirstPerson;
		MuzzleFlashNiagaraComponent->ResetSystem();
		if (BulletPartile[i])
		{
			
			BulletPartile[i]->SetWorldLocation(PlayerRef->GetActorLocation());
			BulletPartile[i]->SetVariableVec3("Beam Start",TipLoc);
			BulletPartile[i]->SetVariableVec3("Beam End",TraceEndLoc);	
			FVector ConeAxis=(TraceEndLoc-TraceStartLoc);
			ConeAxis.Normalize();
			BulletPartile[i]->SetVariableVec3("Cone Axis",ConeAxis);
			//	BulletPartile[i]->SetVariableVec3("Position Offset",TraceStartLoc);
			BulletPartile[i]->Activate();
			BulletPartile[i]->ResetSystem();
		}


		UNiagaraComponent* Trail=	UNiagaraFunctionLibrary::SpawnSystemAttached(TrailVFX,GunMesh,FName("BeamStartLoc"),FVector(0),FRotator::ZeroRotator,EAttachLocation::SnapToTarget,false,false,ENCPoolMethod::AutoRelease);
		Trail->SetVariableVec3("Start",GunMesh->GetSocketLocation("BeamStartLoc"));
		Trail->SetVariableVec3("End",TraceEndLoc);
		Trail->FirstPersonPrimitiveType=EFirstPersonPrimitiveType::FirstPerson;
		Trail->Activate();
		
	}
	}
	else
	{
		
		if (NFireRepeatHandle.IsValid())
		{
			
			GetWorld()->GetTimerManager().ClearTimer(NFireRepeatHandle);
		}
		
	}
	
}

void ASGun::ResetNfire()
{
	bNfired=false;
}

FVector ASGun::GetTipLoc()
{
	
return GunMesh->GetSocketLocation("BulletSpawnLoc");
	
}


void ASGun::ReadyUpSMode()
{
	
	PlayerRef->PlayerHudref->UpdateSGunAim(GunState::Secondary);
	RightPistonVFX->SetHiddenInGame(false);
	LeftPistonVFX->SetHiddenInGame(false);
	
	if (GunMesh->GetAnimInstance())
	{
	bSwitchingToSFire=true;
	float ReadyDuration=GunMesh->GetAnimInstance()->Montage_Play(SModeReadyUpMont,1);
		SModeRelaseHandle.Invalidate();
		GetWorldTimerManager().SetTimer(SModeReadyUpHandle,this,&ASGun::SetAnimState,0.1f,false);
		
		float Duration;
		if (PlayerRef->MovementStateHandler->CurrentState==PlayerMovementStates::Sliding)
		{
			 Duration=PlayerRef->GetMesh()->GetAnimInstance()->Montage_Play(Player_Slide_ToSModeAnimMontage);
		}
		else
		{
			
			Duration=PlayerRef->GetMesh()->GetAnimInstance()->Montage_Play(ToSFirePlayerAnimation);
		}
			GetWorld()->GetTimerManager().SetTimer(PlayerSModeReadyUpHandle,this,&ASGun::CompletedReadyUpSMode,Duration-(Duration*0.5),false);
		
		CurrentState=SGunState::SFire;

		

	}
	
}

void ASGun::CompletedReadyUpSMode()
{
	PlayerRef->PlayerHudref->UpdateSGunPercent(100);
	PlayerRef->PlayerAnimInstanceRef->CurrentGunState=GunState::Secondary;
		bSwitchingToSFire=false;
	bSReady=true;
	if (bNFireDown)
	{
		NFire(true);
	}
	

	
	
}

void ASGun::ReleaseSMode()
{
	UGameplayStatics::GetPlayerCameraManager(GetWorld(),0)->StopCameraShake(CamShakeSfireRef);
	PlayerRef->PlayerHudref->UpdateSGunAim(GunState::Primary);
		if (SFireCamShakeHandle.IsValid())
			GetWorld()->GetTimerManager().ClearTimer(SFireCamShakeHandle);
	if ((PlayerRef->PlayerAnimInstanceRef->CurrentGunState==GunState::Secondary)||bSwitchingToSFire==true)
	if (GunMesh->GetAnimInstance())
	{

		CamShakeAlpha=0;
		float ReadyDuration=GunMesh->GetAnimInstance()->Montage_Play(SModeRealaseMont,1);
		float Duration;

		if (PlayerRef->MovementStateHandler->CurrentState==PlayerMovementStates::Sliding)
		{
			Duration=PlayerRef->GetMesh()->GetAnimInstance()->Montage_Play(Player_Slide_ToNModeAnimMontage);
		}
		else
		{

			Duration=PlayerRef->GetMesh()->GetAnimInstance()->Montage_Play(PlayerToNModeAnimation);
		}


		
		GetWorld()->GetTimerManager().SetTimer(PlayerRelaseSModeHandle,this,&ASGun::CompletedReleaseSMode,Duration-(Duration*0.5),false);
		SModeReadyUpHandle.Invalidate();
		GetWorldTimerManager().SetTimer(SModeRelaseHandle,this,&ASGun::SetAnimState,0.1f,false);
		CurrentState=SGunState::NFire;
		RightPistonVFX->SetHiddenInGame(true);
		LeftPistonVFX->SetHiddenInGame(true);
		
		
		
	}
}

void ASGun::CompletedReleaseSMode()
{
	PlayerRef->PlayerAnimInstanceRef->CurrentGunState=GunState::Primary;
	{
	bSReady=false;
		SFireCamShakeComponent->ForceStopRecoil();
		if (bNFireDown)
		{
			NFire(true);
		}
}
}

void ASGun::SetAnimState()
{
	SGunAnimInstance->AnimCurrentState=CurrentState;
}

void ASGun::StartSFire()
{
	

	
	CamShakeSfireRef=	UGameplayStatics::GetPlayerCameraManager(GetWorld(),0)->StartCameraShake(SFireCamShake);
	
	bSfired=true;
	GunMesh->GetAnimInstance()->Montage_Play(W_SfireMontage);
	
	SFireCamShakeComponent->StartRecoil();
	
	GetWorld()->GetTimerManager().SetTimer(SfireResetHandle,this,&ASGun::ResetSfire,SFireRate,false);
	FVector CamFwdVector=PlayerCam->GetForwardVector();
	const  TArray<TEnumAsByte<EObjectTypeQuery> >  TraceObjs={EObjectTypeQuery::ObjectTypeQuery7};
	
		FVector TraceEndLoc=(CamFwdVector*TraceDistance)+PlayerCam->GetComponentLocation();
		FVector TraceStartLoc=PlayerCam->GetComponentLocation();
		FHitResult Hit;
	//	UKismetSystemLibrary::SphereTraceSingleForObjects(this,TraceStartLoc,TraceEndLoc,SFireTraceRadius,TraceObjs,false,TArray<AActor*>{this},ShowNFireTrace?EDrawDebugTrace::ForDuration:EDrawDebugTrace::None,Hit,true);
		SFireFlashComponent->Activate();
		SFireFlashComponent->ResetSystem();

	if (PlayerRef->MovementStateHandler->CurrentState==PlayerMovementStates::Sliding)
	{
		PlayerRef->PlayPlayerAnimation(PlayerSFireSlideMontage);
	}
	else
	{
		PlayerRef->GetMesh()->GetAnimInstance()->Montage_Play(PlayerSFireMontage);
	}
	
	SBulletRef=Cast<ASGunSBullet>(	APlayerBulletPoolManager::GetInstance()->GetFromPool(BP_SBullet));
	FVector StartingPoint=GunMesh->GetSocketLocation(SFireBulletSPawnSocket);
	SBulletRef->SetActorLocation(StartingPoint);

	FVector EndingPoint=(PlayerCam->GetForwardVector()*SFireMaxTraceRange)+StartingPoint;

	PlayerRef->PlayerHudref->BPESGUnSFire();
	
	UKismetSystemLibrary::LineTraceSingleForObjects(GetWorld(),StartingPoint,EndingPoint,TraceObjs,false,TArray<AActor*>{},EDrawDebugTrace::None,Hit,true);
	FVector HitPoint;
	FVector ProjectilePath=EndingPoint-StartingPoint;
	ProjectilePath.Normalize();
	Hit.IsValidBlockingHit()?HitPoint=Hit.ImpactPoint:HitPoint=(ProjectilePath*100)+StartingPoint;
	FRotator AimAngle=UKismetMathLibrary::FindLookAtRotation(StartingPoint,HitPoint);
	SBulletRef->SetActorRotation(AimAngle);
	FVector BulletDirection=HitPoint-StartingPoint;
	BulletDirection.Normalize();

	float TotalSpeed=PlayerRef->GetVelocity().Length()+SFireBulletSpeed;
	SBulletRef->ProjectileMovementComponent->Velocity=TotalSpeed*BulletDirection;
	SBulletRef->ProjectileMovementComponent->MaxSpeed=TotalSpeed;



}

void ASGun::ResetSfire()
{
	UGameplayStatics::GetPlayerCameraManager(GetWorld(),0)->StopCameraShake(CamShakeSfireRef);
		if (bSfired)
		{
			
		}
	bSfired=false;
		
}

void ASGun::UpdateHudFillNFire()
{

	
if (!bSReady)
{
	const  TArray<TEnumAsByte<EObjectTypeQuery> >  TraceObjs={EObjectTypeQuery::ObjectTypeQuery7,EObjectTypeQuery::ObjectTypeQuery1};

		FVector TraceEndLoc=(PlayerCam->GetForwardVector()*TraceDistance)+PlayerCam->GetComponentLocation();
		FVector TipLoc=GetTipLoc();
		FVector TraceStartLoc=	PlayerCam->GetComponentLocation();
		FHitResult Hit;

	//	UKismetSystemLibrary::SphereTraceSingleForObjects(this,TraceStartLoc,TraceEndLoc,24,TraceObjs,false,TArray<AActor*>{this},ShowNFireTrace?EDrawDebugTrace::ForDuration:EDrawDebugTrace::None,Hit,true);
		
	float Amount=NFireDamageCurve->GetFloatValue( Hit.IsValidBlockingHit()?Hit.Distance:(Hit.TraceEnd-Hit.TraceStart).Length());
	

	PlayerRef->PlayerHudref->UpdateSGunPercent(Amount);
		
}
	
}


void ASGun::BPActivateGun_Implementation()
{
	Super::BPActivateGun_Implementation();
}

void ASGun::BPDeactivateGun_Implementation()
{
	Super::BPDeactivateGun_Implementation();
}

void ASGun::ActivateGun()
{
	Super::ActivateGun();
	GetWorld()->GetTimerManager().SetTimer(UpdateHudFillHandle,this,&ASGun::UpdateHudFillNFire,0.01,true);
	
	
}

void ASGun::DeActivateGun()
{
	Super::DeActivateGun();
	RightPistonVFX->SetHiddenInGame(true);
	LeftPistonVFX->SetHiddenInGame(true);
	SGunAnimInstance->AnimCurrentState=SGunState::NFire;
	
	if (UpdateHudFillHandle.IsValid())
		GetWorld()->GetTimerManager().ClearTimer(UpdateHudFillHandle);
	
}




void ASGun::NFireRepeatCallBack()
{
	GFire();
}


void ASGun::SFireCamShakeCallBack()
{
	CamShakeAlpha+=0.01;
	PlayerRef->AddControllerPitchInput(SFirePitchShakeCurve->GetFloatValue(CamShakeAlpha));
	PlayerRef->AddControllerYawInput(SFireYawShakeCurve->GetFloatValue(CamShakeAlpha));

	
}

void ASGun::DisableGun()
{
	
	Super::DisableGun();

	UGameplayStatics::GetPlayerCameraManager(GetWorld(),0)->StopCameraShake(CamShakeSfireRef);

	 bNfired=false;
	
	 bSfired=false;
	bSDown=false;
	bNDown=false;
	 bSReady=false;
	
	 bSwitchingToSFire=false;
	
	if (NFireRepeatHandle.IsValid())
		GetWorld()->GetTimerManager().ClearTimer(NFireRepeatHandle);
	if (SModeReadyUpHandle.IsValid())
		GetWorld()->GetTimerManager().ClearTimer(SModeReadyUpHandle);
	if (SModeRelaseHandle.IsValid())
		GetWorld()->GetTimerManager().ClearTimer(SModeRelaseHandle);
	if (PlayerSModeReadyUpHandle.IsValid())
		GetWorld()->GetTimerManager().ClearTimer(PlayerSModeReadyUpHandle);
	if (PlayerRelaseSModeHandle.IsValid())
		GetWorld()->GetTimerManager().ClearTimer(PlayerRelaseSModeHandle);
	if (SFireCamShakeHandle.IsValid())
		GetWorld()->GetTimerManager().ClearTimer(SFireCamShakeHandle);
	CamShakeAlpha=0;
	
}
