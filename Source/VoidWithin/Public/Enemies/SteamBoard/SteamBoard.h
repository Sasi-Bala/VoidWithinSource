// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Enemies/Public/EnemyBase.h"
#include "MotionWarpingComponent.h"
#include "Enemies/CommonActorComponents/AC_EnemyHealth.h"
#include "SteamBoard.generated.h"

class UEnemyGeneralShootingManager;
class UAC_SteamBoardDashComponent;
/**
 * 
 */
UCLASS()
class VOIDWITHIN_API ASteamBoard : public AEnemyBase
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;

public:
	UPROPERTY()
	TArray<FVector> ReultPoints;

	bool ChooseRightSide;
	ASteamBoard();

	UFUNCTION(BlueprintNativeEvent)
	void EnableRotateToPlayer();

	UPROPERTY(BlueprintReadWrite)
	UMotionWarpingComponent* WrappingComponent;
	

virtual void DamageToEnemy(FDamageToEnemyInfo) override;


	UPROPERTY(EditAnywhere)
	float BoardHealth;

	void BreakTheBoard(int MaxBreakIndex);

	UPROPERTY(BlueprintReadWrite)
	USkeletalMeshComponent* BoardMesh;

	UPROPERTY(EditAnywhere)
	TArray<FName> BoardBoneNames={"Attachment_l",
	"Attachment_r","BackPlate_l","BackPlate_r","Booster","Thruster_Back","Thruster_Front"
	};


	
	
UFUNCTION(BlueprintNativeEvent)
	void ProcessDamage(UPrimitiveComponent* HitComponent, FVector ImpactLocation);
	

	UPROPERTY(BlueprintReadWrite)
	TArray<UPrimitiveComponent*> ShakeBoardHitBoxes;
	

	UPROPERTY(BlueprintReadWrite)
	UPrimitiveComponent* HeadHitBox;

	
	UPROPERTY(BlueprintReadWrite)
	bool CanPlayHitReaction=true;
	

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UAC_SteamBoardDashComponent *DashComponent;


	UPROPERTY(EditAnywhere)
	UEnemyGeneralShootingManager* ShootingManager;
	
	UPROPERTY(BlueprintReadWrite)
	bool CanFacePlayer=true;

	UFUNCTION(BlueprintNativeEvent)
	void ProcessDeath();

	void CallProcessDamage();
	
};

inline void ASteamBoard::CallProcessDamage()
{
	ProcessDamage(nullptr,FVector::Zero());
}

inline void ASteamBoard::ProcessDeath_Implementation()
{
//	EnemyHealthComponent->BP_DeadDelegate.Broadcast();
}
