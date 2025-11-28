// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/Weapons/SGun/SGunAnimInstance.h"

void USGunAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();
	SgunRef=Cast<ASGun>(GetOwningActor());
}

void USGunAnimInstance::BPE_SFire_Implementation(bool Value)
{
}

void USGunAnimInstance::BPE_NFire_Implementation(bool Value)
{
}
