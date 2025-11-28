// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/Weapons/SGun/SGunSFireCamShakeComponent.h"

#include <string>

#include "Kismet/GameplayStatics.h"
#include "Player/Weapons/SGun/SGun.h"

// Sets default values for this component's properties
USGunSFireCamShakeComponent::USGunSFireCamShakeComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void USGunSFireCamShakeComponent::BeginPlay()
{
	Super::BeginPlay();
	GunRef=Cast<ASGun>(this->GetOwner());
	ForwardRecoilTime=GunRef->SFireForwardRecoilTime;
	YawCurve=GunRef->SFireYawShakeCurve;
	PitchCurve=GunRef->SFirePitchShakeCurve;
	PlayerRef=Cast<AVoidWithinCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(),0));
	CurveScale=GunRef->SFireRecoilCurveScale;
	// ...
	
}


// Called every frame
void USGunSFireCamShakeComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void USGunSFireCamShakeComponent::StartRecoil()
{
	CurrentAlpha=0;
	PitchValues.Empty();
	YawValues.Empty();
	if (ReverseHandle.IsValid())
		GetWorld()->GetTimerManager().ClearTimer(ReverseHandle);
	if (ForwardHandle.IsValid())
		GetWorld()->GetTimerManager().ClearTimer(ForwardHandle);
	if (StopHandle.IsValid())
		GetWorld()->GetTimerManager().ClearTimer(StopHandle);
	
	InitalControlRotation=PlayerRef->GetControlRotation();
GetWorld()->GetTimerManager().SetTimer(ForwardHandle,this,&USGunSFireCamShakeComponent::ForwardRecoilCallBack,0.01,true);

GetWorld()->GetTimerManager().SetTimer(StopHandle,this,&USGunSFireCamShakeComponent::StopRecoil,ForwardRecoilTime,false);
	
}

void USGunSFireCamShakeComponent::StopRecoil()
{
	
	if (ForwardHandle.IsValid())
		GetWorld()->GetTimerManager().ClearTimer(ForwardHandle);

	float CurrentPitchDifference=InitalControlRotation.Pitch-PlayerRef->GetControlRotation().Pitch;
	CurrentPitchDifference=	abs(CurrentPitchDifference);

	float CUrrentYawDifference=InitalControlRotation.Yaw-PlayerRef->GetControlRotation().Yaw;
	CUrrentYawDifference=abs(CUrrentYawDifference);
	if (CurrentPitchDifference<=GunRef->RecoilPitchTolleranceSFire)//||CUrrentYawDifference<=GunRef->RecoilYawTolleranceSFire)
	{
		
	}
	else
	{
		
	FinalReverseIndex=PitchValues.Num()-1;
	GetWorld()->GetTimerManager().SetTimer(ReverseHandle,this,&USGunSFireCamShakeComponent::ReverseRecoilCallBack,0.01,true);
	}
	
}

void USGunSFireCamShakeComponent::	ForwardRecoilCallBack()
{

	float ToAddPitch=PitchCurve->GetFloatValue(CurrentAlpha);
	ToAddPitch*=GetWorld()->GetDeltaSeconds()*CurveScale;
	PitchValues.Add(ToAddPitch);
	PlayerRef->AddControllerPitchInput(ToAddPitch);

	float ToAddYaw=YawCurve->GetFloatValue(CurrentAlpha);
	ToAddYaw*=GetWorld()->GetDeltaSeconds()*CurveScale;
	YawValues.Add(ToAddYaw);
	PlayerRef->AddControllerYawInput(ToAddYaw);
	
	CurrentAlpha+=0.01f;
	
	
}

void USGunSFireCamShakeComponent::ReverseRecoilCallBack()
{

if (FinalReverseIndex >= 0 && FinalReverseIndex < PitchValues.Num())
{

	float ToAddPitch=PitchValues[FinalReverseIndex];
	ToAddPitch*=-1;
	PlayerRef->AddControllerPitchInput(ToAddPitch);
	
		float ToAddYaw=YawValues[FinalReverseIndex];
	ToAddYaw*=-1;
	PlayerRef->AddControllerYawInput(ToAddYaw);
	
	FinalReverseIndex-=1;
}
else
{
	if (ReverseHandle.IsValid())
		GetWorld()->GetTimerManager().ClearTimer(ReverseHandle);
}
	
}

void USGunSFireCamShakeComponent::ForceStopRecoil()
{

if (	ForwardHandle.IsValid())
	GetWorld()->GetTimerManager().ClearTimer(ForwardHandle);

	if (	ReverseHandle.IsValid())
		GetWorld()->GetTimerManager().ClearTimer(ReverseHandle);
	if (	StopHandle.IsValid())
		GetWorld()->GetTimerManager().ClearTimer(StopHandle);
	
}



