// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/Weapons/WeaponBase.h"
#include "Kismet/GameplayStatics.h"
#include "Player/PlayerAnimInstance.h"

// Sets default values
AWeaponBase::AWeaponBase()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	GunMesh=CreateDefaultSubobject<USkeletalMeshComponent>("GunMeshComponent");


}

// Called when the game starts or when spawned
void AWeaponBase::BeginPlay()
{
	Super::BeginPlay();
	PlayerRef=Cast<AVoidWithinCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(),0));
	PlayerCam=PlayerRef->GetFollowCamera();
	GunMesh->SetFirstPersonPrimitiveType(EFirstPersonPrimitiveType::FirstPerson);
//	BasePlayerAnimInstance=Cast<UPlayerAnimInstance>(PlayerRef->GetMesh()->GetAnimInstance());
}

// Called every frame
void AWeaponBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AWeaponBase::ActivateGun()
{
		BPActivateGun();
}

void AWeaponBase::BPActivateGun_Implementation()
{
	
}

void AWeaponBase::DeActivateGun()
{
	BPDeactivateGun();
}

void AWeaponBase::DisableGun()
{
}

void AWeaponBase::BPE_SFire_Implementation(bool Value)
{
}

void AWeaponBase::BPE_NFire_Implementation(bool Value)
{
}

void AWeaponBase::BPDeactivateGun_Implementation()
{
	
}



