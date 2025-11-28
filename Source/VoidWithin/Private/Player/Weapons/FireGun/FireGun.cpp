// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/Weapons/FireGun/FireGun.h"

#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "Camera/CameraComponent.h"
#include "Enemies/CommonActorComponents/AC_EnemyHealth.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Player/PlayerAnimInstance.h"
#include "Player/Bullets/FireGunNBullet.h"
#include "Player/Bullets/FireGunSBullet.h"
#include"Player/Bullets/PlayeBulletBase.h"
#include "Player/Bullets/PlayerBulletPoolManager.h"
#include "Player/Weapons/FireGun/AC_FireGunRecoil.h"
#include"Player/Bullets/FireGunNBullet.h"
#include "Player/PlayerActorComponents/AC_PlayerAmmoManager.h"
#include "Player/UI/PlayerHud.h"

AFireGun::AFireGun()
{

	FireGunRecoil=CreateDefaultSubobject<UAC_FireGunRecoil>(FName("recoilComponent"));
}

void AFireGun::NFire(bool Value)
{
	Super::NFire(Value);
	 
	
	if ((Value)&&(PlayerRef->PlayerAmmoManager->FiregunAmmo>0))
	{
		if (!NFireStarted)
		{
		NFireStarted=true;
			FireGunRecoil->StartRecoil();
			NFireCamShakeRef=UGameplayStatics::GetPlayerCameraManager(GetWorld(),0)->StartCameraShake(NFireCamShake);
		NFireCamShakeRef->ShakeScale=NFireCamShakeAmplitudeCurve->GetFloatValue(Alpha);
			
		ShootNFire();
			GetWorld()->GetTimerManager().SetTimer(AlphaHandle,this,&AFireGun::IncreaseAlpha,AlphaCallRate,true);
			PowerSignValue=1;
			
	}
	}
	if (!Value)
	{
	
		BasePlayerAnimInstance->FireGunPlayRate=0;
		UGameplayStatics::GetPlayerCameraManager(GetWorld(),0)->StopCameraShake(NFireCamShakeRef);
		PowerSignValue=-1;
		FireGunRecoil->StopRecoil();
		NFireStarted=false;
		Alpha=0;
		if (AlphaHandle.IsValid())
		{
			GetWorldTimerManager().ClearTimer(AlphaHandle);
			
		}
		if (BulletDelayHandle.IsValid())
			GetWorldTimerManager().ClearTimer(BulletDelayHandle);
		 
	}
}

void AFireGun::SFire(bool Value)
{
	Super::SFire(Value);

	if (Value&&(CurrentPowerValue>=MinChargeValueForSFire))
	{
		if (AlphaHandle.IsValid())
			GetWorld()->GetTimerManager().ClearTimer(AlphaHandle);
		Alpha=0;
		NFireCamShakeRef->ShakeScale=0;
		BasePlayerAnimInstance->bFireGunNFireFiring=false;
		BasePlayerAnimInstance->FireGunPlayRate=0;
		BasePlayerAnimInstance->Montage_Play(FireGunSFireMontage);
		if (GetWorld())
		UNiagaraFunctionLibrary::SpawnSystemAttached(SFireFlash,GunMesh,SFireFlashLocation,FVector::ZeroVector,FRotator::ZeroRotator,EAttachLocation::Type::SnapToTarget,false,true,ENCPoolMethod::AutoRelease);

		
		SBulletRef=Cast<AFireGunSBullet>(APlayerBulletPoolManager::GetInstance()->GetFromPool(BPSBullet));

	FVector StartingPoint=PlayerCam->GetComponentLocation();//GunMesh->GetSocketLocation(SBulletSpawnLocation);
		
	if (SBulletRef)
	{
		SBulletRef->SetActorLocation(StartingPoint);

		FVector EndingPoint=(PlayerCam->GetForwardVector()*MaxTraceRange)+StartingPoint;
		const  TArray<TEnumAsByte<EObjectTypeQuery> >  TraceObjs={EObjectTypeQuery::ObjectTypeQuery7};
		FHitResult Hit;
		UKismetSystemLibrary::LineTraceSingleForObjects(GetWorld(),StartingPoint,EndingPoint,TraceObjs,false,TArray<AActor*>{},EDrawDebugTrace::None,Hit,true);
		FVector HitPoint;
		FVector ProjectilePath=EndingPoint-StartingPoint;
		ProjectilePath.Normalize();
		Hit.IsValidBlockingHit()?HitPoint=Hit.ImpactPoint:HitPoint=(ProjectilePath*100)+StartingPoint;
		FRotator AimAngle=UKismetMathLibrary::FindLookAtRotation(StartingPoint,HitPoint);
		SBulletRef->SetActorRotation(AimAngle);
		FVector BulletDirection=HitPoint-StartingPoint;
		BulletDirection.Normalize();

		//	FVector TotalVelocity=(PlayerRef->GetVelocity())+(BulletDirection*NFireBulletSpeed);
		float TotalSpeed=PlayerRef->GetVelocity().Length()+SFireBulletSpeed;
		SBulletRef->ProjectileMovementComponent->Velocity=TotalSpeed*BulletDirection;
		SBulletRef->ProjectileMovementComponent->MaxSpeed=TotalSpeed;

		SBulletRef->ChargeAmount=CurrentPowerValue;
		CurrentPowerValue=0;
		PowerAlpha=0;
		if (BulletDelayHandle.IsValid())
		{
			GetWorld()->GetTimerManager().ClearTimer(BulletDelayHandle);
			
			
		}
		if (NFireHandle.IsValid())
			GetWorld()->GetTimerManager().ClearTimer(NFireHandle);
		if (AlphaHandle.IsValid())
			GetWorld()->GetTimerManager().ClearTimer(AlphaHandle);
		
		FireGunRecoil->StopRecoil();
		
		BarrelDynamicMaterial->SetScalarParameterValue(FName("Charge"),0);
		PlayerRef->PlayerHudref->FireGunAlpha=0;
		PlayerRef->PlayerHudref->FireGunActualAlpha=0;
		
		GetWorld()->GetTimerManager().SetTimer(ReEnableNFireHandle,this,&AFireGun::SFireCallBack,DelayAfterSFire,false);
		bCanIncreaseCharge=false;
	}
	}
	
}

void AFireGun::DisableGun()
{
	Super::DisableGun();
	
	UGameplayStatics::GetPlayerCameraManager(GetWorld(),0)->StopCameraShake(NFireCamShakeRef);
	
	if (NFireHandle.IsValid())
		GetWorld()->GetTimerManager().ClearTimer(NFireHandle);
	if (AlphaHandle.IsValid())
		GetWorld()->GetTimerManager().ClearTimer(AlphaHandle);
	if (BulletDelayHandle.IsValid())
		GetWorld()->GetTimerManager().ClearTimer(BulletDelayHandle);
	FireGunRecoil->StopRecoil();
	NFireStarted=false;

	PowerSignValue=-1;
	FireGunRecoil->StopRecoil();
	NFireStarted=false;
	Alpha=0;
	if (AlphaHandle.IsValid())
	{
		GetWorldTimerManager().ClearTimer(AlphaHandle);
			
	}
	if (BulletDelayHandle.IsValid())
		GetWorldTimerManager().ClearTimer(BulletDelayHandle);
	BasePlayerAnimInstance->FireGunPlayRate=0;
	
}

void AFireGun::IncreaseAlpha()
{

	Alpha+=AlphaCallRate;

}

void AFireGun::BeginPlay()
{
	Super::BeginPlay();
	
	
	GetWorld()->GetTimerManager().SetTimer(PowerAlphaHandle,this,&AFireGun::IncreasePowerAlphaCallBack,0.01,true);
	ChargeMaterial=GunMesh->GetMaterial(1);
	BarrelDynamicMaterial=UMaterialInstanceDynamic::Create(ChargeMaterial,this);
	GunMesh->SetMaterial(1,BarrelDynamicMaterial);
	APlayerBulletPoolManager::GetInstance()->RegisterPool(BPSBullet,1);
	APlayerBulletPoolManager::GetInstance()->RegisterPool(BPFireGunBUllet,10);
	
}

void AFireGun::IncreasePowerAlphaCallBack()
{
	
if (bCanIncreaseCharge)
{
	BarrelDynamicMaterial->SetScalarParameterValue(FName("Charge"),CurrentPowerValue/MaxPowerValue);
	PlayerRef->PlayerHudref->FireGunAlpha=CurrentPowerValue/MaxPowerValue;
	PlayerRef->PlayerHudref->FireGunActualAlpha=CurrentPowerValue/MaxPowerValue;
	if (CurrentPowerValue<=0&&PowerSignValue<0)
	{
		return;
	}
	if (CurrentPowerValue>=MaxPowerValue&&PowerSignValue>0)
	{
		return;
	}

	{
		
	float Multiplier=0;
	if (PowerSignValue>0)
	{
		Multiplier=PowerIncreaseRateMultiplier;
	}
	else
	{
		Multiplier=PowerDecreaseRateMultiplier;
	}

		
	PowerAlpha+=(0.01*PowerSignValue*Multiplier);

		
		
	CurrentPowerValue=PowerCurve->GetFloatValue(PowerAlpha);

	}
	
}
}


void AFireGun::SFireCallBack()
{

	if (NFireStarted)
	{
		ShootNFire();
	}
}

void AFireGun::DeActivateGun()
{
	
	Super::DeActivateGun();
if (PlayerRef->PlayerHudref)
	PlayerRef->PlayerHudref->StopFireGunUpdate();
}

void AFireGun::BPDeactivateGun_Implementation()
{
	Super::BPDeactivateGun_Implementation();
}

void AFireGun::BPActivateGun_Implementation()
{
	Super::BPActivateGun_Implementation();
}

void AFireGun::ActivateGun()
{
	Super::ActivateGun();
	if (PlayerRef->PlayerHudref)
	PlayerRef->PlayerHudref->StartFireGunUpdate();
}

void AFireGun::ShootNFire()
{
	if (PlayerRef->PlayerAmmoManager->FiregunAmmo>0)
	{
		
		PlayerRef->PlayerAmmoManager->ReduceFiregunAmmo(1);
	if (PlayerRef->PlayerHudref)
		PlayerRef->PlayerHudref->StartFireGunUpdate();
	
	if (!AlphaHandle.IsValid())
	GetWorld()->GetTimerManager().SetTimer(AlphaHandle,this,&AFireGun::IncreaseAlpha,AlphaCallRate,true);
	BasePlayerAnimInstance->FireGunPlayRate=Alpha;
	BasePlayerAnimInstance->bFireGunNFireFiring=true;
	NFireCamShakeRef->ShakeScale=NFireCamShakeAmplitudeCurve->GetFloatValue(Alpha);
	bCanIncreaseCharge=true;
	UNiagaraComponent* FlashRef=nullptr;
	
FlashRef=UNiagaraFunctionLibrary::SpawnSystemAttached(NFireFlash,GunMesh,NFireFlashSocket,FVector::ZeroVector,FRotator::ZeroRotator,EAttachLocation::Type::SnapToTarget,false,true,ENCPoolMethod::AutoRelease);

	FlashRef->SetFirstPersonPrimitiveType(EFirstPersonPrimitiveType::FirstPerson);
	
	
	 KeyIndex=Alpha/TimeToRechMaxBulletsPerSecond;
	float CurrentBulletsPerScond=BulletsPerSecondCurve->GetFloatValue(KeyIndex);
	DelayBetweenShots=1/CurrentBulletsPerScond;
	float HalfAngle=SpreadCurve->GetFloatValue(KeyIndex);
	FVector ConeForwardDirection= PlayerCam->GetForwardVector();
	FireGunBulletRef=Cast<AFireGunNBullet>(APlayerBulletPoolManager::GetInstance()->GetFromPool(BPFireGunBUllet));
	 FVector StartingPoint=GunMesh->GetSocketLocation(LaunchSocket);
	if (FireGunBulletRef)
	{
	 FireGunBulletRef->SetActorLocation(StartingPoint);

	 FVector RandomConeVector= UKismetMathLibrary::RandomUnitVectorInConeInDegrees(ConeForwardDirection,HalfAngle);

	FVector EndingPoint=(RandomConeVector*MaxTraceRange)+StartingPoint;
	const  TArray<TEnumAsByte<EObjectTypeQuery> >  TraceObjs={EObjectTypeQuery::ObjectTypeQuery7};
	FHitResult Hit;
	UKismetSystemLibrary::LineTraceSingleForObjects(GetWorld(),StartingPoint,EndingPoint,TraceObjs,false,TArray<AActor*>{},EDrawDebugTrace::None,Hit,true);
	FVector HitPoint;
		FVector ProjectilePath=EndingPoint-StartingPoint;
		ProjectilePath.Normalize();
	Hit.IsValidBlockingHit()?HitPoint=Hit.ImpactPoint:HitPoint=(ProjectilePath*100)+StartingPoint;
	FRotator AimAngle=UKismetMathLibrary::FindLookAtRotation(StartingPoint,HitPoint);
	FireGunBulletRef->SetActorRotation(AimAngle);
	FVector BulletDirection=HitPoint-StartingPoint;
	BulletDirection.Normalize();

	//	FVector TotalVelocity=(PlayerRef->GetVelocity())+(BulletDirection*NFireBulletSpeed);
		float TotalSpeed=PlayerRef->GetVelocity().Length()+NFireBulletSpeed;
	FireGunBulletRef->ProjectileMovementComponent->Velocity=TotalSpeed*BulletDirection;
	FireGunBulletRef->ProjectileMovementComponent->MaxSpeed=TotalSpeed;

	
	

		
	if (NFireStarted)
	{
		GetWorld()->GetTimerManager().SetTimer(BulletDelayHandle,this,&AFireGun::ShootNFire,DelayBetweenShots,false);
	}
		
	}
	
	}
	else
	{
		BasePlayerAnimInstance->FireGunPlayRate=0;
		UGameplayStatics::GetPlayerCameraManager(GetWorld(),0)->StopCameraShake(NFireCamShakeRef);
		PowerSignValue=-1;
		FireGunRecoil->StopRecoil();
		NFireStarted=false;
		Alpha=0;
		if (AlphaHandle.IsValid())
		{
			GetWorldTimerManager().ClearTimer(AlphaHandle);
			
		}
		if (BulletDelayHandle.IsValid())
			GetWorldTimerManager().ClearTimer(BulletDelayHandle);
	}
}
