// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/Weapons/TripleBlast/TripleBlast.h"

#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "Void_GameInstance.h"
#include "Camera/CameraComponent.h"
#include "DamageSystem/DamageSystemVars.h"
#include "DamageSystem/IDamagable.h"
#include "Enemies/CommonActorComponents/AC_EnemyHealth.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Player/Bullets/PlayerBulletPoolManager.h"
#include "Player/Bullets/TripleBlastBullet.h"
#include "Player/PlayerActorComponents/AC_PlayerHealthComponent.h"
#include "Player/Weapons/BaseSingleShotRecoilComponent.h"


class IIDamagable;
// Sets default values
ATripleBlast::ATripleBlast()
{
	
	PrimaryActorTick.bCanEverTick = true;

	RecoilComponentRef=CreateDefaultSubobject<UBaseSingleShotRecoilComponent>(FName("RecoilComponentRef"));
	
	/*SFireCamShakeComponent=CreateDefaultSubobject<USGunNFireRecoilComponent>(FName("SFireCamShakeComponent"));
	SFireCamShakeComponent->PitchCurve=RecoilCurvePitch;
	SFireCamShakeComponent->YawCurve=RecoilCurveYaw;*/

}

// Called when the game starts or when spawned
void ATripleBlast::BeginPlay()
{
	Super::BeginPlay();

	PlayerRef=Cast<AVoidWithinCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(),0));
	
	for (int i=1;i<=3;i++)
	{

		ProjectileVFXArray.Add(UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(),ProjectileVFX,FVector::Zero(),FRotator::ZeroRotator,FVector(1),true,false,ENCPoolMethod::ManualRelease));
	//ProjectileVFXArray[i-1]->FirstPersonPrimitiveType=EFirstPersonPrimitiveType::FirstPerson;
	}

	for (int i=1;i<=3;i++)
	{
	FVector Location=	GunMesh->GetSocketLocation(MuzzleFlashSocketNames[i-1]);
	FRotator Rotation=	GunMesh->GetSocketRotation(MuzzleFlashSocketNames[i-1]);
		
		MuzzleVFXArray.Add(UNiagaraFunctionLibrary::SpawnSystemAttached(MuzzleVFX,GunMesh->GetAttachmentRoot(),MuzzleFlashSocketNames[i-1],Location,Rotation,EAttachLocation::Type::KeepWorldPosition,false,false,ENCPoolMethod::ManualRelease));
		MuzzleVFXArray[i-1]->FirstPersonPrimitiveType=EFirstPersonPrimitiveType::FirstPerson;

	}
	

	
}

// Called every frame
void ATripleBlast::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ATripleBlast::NFire(bool Value)
{
	Super::NFire(Value);
	
	
	if (Value)
	{
		
		if (IsFiring)
			return;

		GetWorldTimerManager().SetTimer(NFireHandle,this,&ATripleBlast::NFireCont,FireDelay,true,0.0f);
		
	}
	else
	{
		if (NFireHandle.IsValid())
		GetWorldTimerManager().ClearTimer(NFireHandle);
	}
}

void ATripleBlast::NFireCont()
{
	if (!PlayerCam || !GunMesh) {
		UE_LOG(LogTemp, Warning, TEXT("PlayerCam or GunMesh is nullptr"));
		return;
	}

	if (!IsGunActivated)
		return;

	if (IsFiring) return;  // Avoid double firing

	IsFiring=true;
	GetWorld()->GetTimerManager().SetTimer(ResetHandle,this,&ATripleBlast::ResetFiring,FireDelay,false);
	
FVector StartLoc=	PlayerCam->GetComponentLocation();
	FVector EndLoc=PlayerCam->GetForwardVector()*1000+StartLoc;
FVector BulletSpawnLoc=	GunMesh->GetSocketLocation(FName("BulletSpawnLoc"));
	TArray<AActor*> ActorsToIgnore;
	FVector BulletSpawnLocation;
	const  TArray<TEnumAsByte<EObjectTypeQuery> >  ObjectTypesToTrace={EObjectTypeQuery::ObjectTypeQuery7,EObjectTypeQuery::ObjectTypeQuery1};
	RecoilComponentRef->ForceStopRecoil();
	RecoilComponentRef->StartRecoil();
	PlayerRef->GetMesh()->GetAnimInstance()->Montage_Play(PlayerShootMontage);
	GunMesh->GetAnimInstance()->Montage_Play(GunShootMontage);



	

	
	//PlayerRef->LaunchCharacter(FVector(0,0,50.f),false,true);
	//PlayerRef->LaunchCharacter(PlayerCam->GetForwardVector()*-1500.f,false,false);




	FHitResult D_HitResults;
	FVector D_StartLoc=PlayerRef->GetFollowCamera()->GetComponentLocation();
	FVector D_EndLoc=PlayerRef->GetFollowCamera()->GetForwardVector()*1100000+D_StartLoc;
	UKismetSystemLibrary::SphereTraceSingleForObjects(GetWorld(),D_StartLoc,D_EndLoc,20,ObjectTypesToTrace,false,
	ActorsToIgnore,DrawDebug?EDrawDebugTrace::None:
	EDrawDebugTrace::None,D_HitResults,true,FLinearColor::Red,FLinearColor::Green,5.f);
	for (int i=1;i<=3;i++)
	{
		float Offset;
		if (i==1)
		{
		Offset=	OffsetDistance;
			BulletSpawnLocation=GunMesh->GetSocketLocation(RightSpawnLocation);
			
		}
		if (i==2)
		{
			Offset=	OffsetDistance*-1;
			BulletSpawnLocation=GunMesh->GetSocketLocation(LeftSpawnLocation);

		}
		if (i==3)
		{
			Offset=0;
			BulletSpawnLocation=GunMesh->GetSocketLocation(CenterSpawnLocation);
		}
		
		
	

	FHitResult OutHit;
	
float Distance= (D_HitResults.IsValidBlockingHit()?D_HitResults.Distance:11000.f);
		
	
	FVector CamTargetLoc=PlayerCam->GetComponentLocation()+(PlayerCam->GetRightVector()*Offset*Distance*0.0003)+(PlayerCam->GetForwardVector()*1100000);
		
	FVector CamStartLoc=PlayerCam->GetComponentLocation()+PlayerCam->GetRightVector()*Offset;	
		UKismetSystemLibrary::SphereTraceSingleForObjects(GetWorld(),CamStartLoc,CamTargetLoc,35,ObjectTypesToTrace,false,
			ActorsToIgnore,DrawDebug?EDrawDebugTrace::None:
			EDrawDebugTrace::None,OutHit,true,FLinearColor::Red,FLinearColor::Green,5.f);

		FVector HitLocation;
		if (OutHit.IsValidBlockingHit())
		{
			HitLocation=OutHit.ImpactPoint;
		}
		else
		{
			
			HitLocation=CamTargetLoc;
			
		}


		
		/*
		UNiagaraComponent* ProjectileVFXComp=UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(),ProjectileVFX,BulletSpawnLocation,UKismetMathLibrary::FindLookAtRotation(BulletSpawnLocation,HitLocation),FVector(1),true,false,ENCPoolMethod::AutoRelease);

		ProjectileVFXComp->SetVectorParameter(FName("EndLoc"),HitLocation);
		int num=(int)((HitLocation-BulletSpawnLocation) .Length()/1000.f);
		ProjectileVFXComp->SetIntParameter(FName("SpawnAmount"),num);
		ProjectileVFXComp->Activate();*/

		MuzzleVFXArray[i-1]->Activate(true);


		
		ProjectileVFXArray[i-1]->SetWorldLocation(BulletSpawnLocation);
		ProjectileVFXArray[i-1]->SetWorldRotation(UKismetMathLibrary::FindLookAtRotation(BulletSpawnLocation,HitLocation));
		ProjectileVFXArray[i-1]->SetVectorParameter(FName("EndLoc"),HitLocation);
		//int num=(int)((HitLocation-BulletSpawnLocation) .Length()/1000.f);
		//ProjectileVFXArray[i-1]->SetIntParameter(FName("SpawnAmount"),num);
		ProjectileVFXArray[i-1]->Activate();

		

		if (OutHit.Component.IsValid())
		{
		FDamageToEnemyInfo
		DamageToEnemyInfo;

			
		float CalculatedDamage=NFireDamageCurve->GetFloatValue(PlayerRef->PlayerHealthComponent->CurrentArmour);
			
		UVoid_GameInstance* GI=Cast<UVoid_GameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
		float FirePower=	GI->GrantDifficultyDataMap[GI->CurrentDifficulty].FirePower;
			
		DamageToEnemyInfo.Amount=CalculatedDamage*FirePower;
			
		DamageToEnemyInfo.HitComponent=Cast<UPrimitiveComponent>(OutHit.Component);
		DamageToEnemyInfo.HitLocation=OutHit.Location;
		DamageToEnemyInfo.BulletType=BulletType::SGunPrimary;
		if (IIDamagable* DamagableActor = Cast<IIDamagable>(OutHit.Component->GetOwner()))
		{
			DamagableActor->DamageToEnemy(DamageToEnemyInfo);
		}

	}
	}
	
}

void ATripleBlast::ActivateGun()
{
	Super::ActivateGun();
	IsGunActivated=true;

}

void ATripleBlast::DeActivateGun()
{
	Super::DeActivateGun();
	IsGunActivated=false;
}

void ATripleBlast::DisableGun()
{
	Super::DisableGun();
	if (NFireHandle.IsValid())
	GetWorld()->GetTimerManager().ClearTimer(NFireHandle);
	if (ResetHandle.IsValid())
	GetWorld()->GetTimerManager().ClearTimer(ResetHandle);
	IsFiring=false;
	
	GunMesh->GetAnimInstance()->StopAllMontages(0.2f);
		
}

void ATripleBlast::ResetFiring()
{

	IsFiring=false;
}

