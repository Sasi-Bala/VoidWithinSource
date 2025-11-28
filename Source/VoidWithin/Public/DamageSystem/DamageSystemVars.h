#pragma once

#include "CoreMinimal.h"
#include"DamageSystemVars.generated.h"


UENUM(BlueprintType)
enum class HitType:uint8
{
	Melee,
	Projectile,
	Explosion,
	Environment
};


UENUM(BlueprintType)
enum class DamageResponseOverride:uint8
{
	None,
	Additive,
	FullBody,
	Stagger
};

UENUM(BlueprintType)
enum class BulletType:uint8
{
	None,
	SGunPrimary,
	SGunSecondary,
	FireGunPrimary,
	FireGunSecondary,
	GroundSlam
};

USTRUCT(BlueprintType)
struct FDamageToEnemyInfo
{
	
GENERATED_USTRUCT_BODY()
	UPROPERTY(BlueprintReadWrite)
	float Amount=0;
	UPROPERTY(BlueprintReadWrite)
	HitType DamageType=HitType::Melee;
	UPROPERTY(BlueprintReadWrite)
	DamageResponseOverride DamageResponseOverride=DamageResponseOverride::None;
	UPROPERTY(BlueprintReadWrite)
	BulletType BulletType=BulletType::None;
	UPROPERTY(BlueprintReadWrite)
	bool CanbeBlocked=true;
	UPROPERTY(BlueprintReadWrite)
	bool ShouldDamageInvinsible=false;
	UPROPERTY(BlueprintReadWrite)
	FVector HitLocation=FVector(0,0,0);
	UPROPERTY(BlueprintReadWrite)
	FVector HitNormal=FVector(0,0,0);
	UPROPERTY(BlueprintReadWrite)
	UPrimitiveComponent* HitComponent=nullptr;
};


