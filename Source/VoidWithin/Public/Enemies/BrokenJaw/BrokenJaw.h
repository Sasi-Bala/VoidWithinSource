// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BrokenJawEnums.h"
#include "Enemies/Public/EnemyBase.h"
#include "DamageSystem/IDamagable.h"
#include "BrokenJaw.generated.h"

class UBrokenJawAnimInstance;
class UBlackboardComponent;
class AAIController;
class USecondTestComp;
class UAC_EnemyHealth;
class UNiagaraSystem;
/**
 * 
 */




UENUM(BlueprintType)
enum class JawDamagablePartsList:uint8
{
	None,
	Chest_L,
	Chest_R,
	Abs,
	Leg_L,
	Leg_R
};

USTRUCT(BlueprintType)
struct FJawHitDataset
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UAnimMontage* AnimationToPlay=nullptr;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	bool CanSpawnNS=false;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UStaticMeshComponent* SpawnMeshComponent=nullptr;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UNiagaraSystem* NSBlood=nullptr;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UNiagaraSystem* NSGore=nullptr;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	JawDamagablePartsList DamagePartName=JawDamagablePartsList::None;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	bool HasDamageMesh=false;

	
	
};

UCLASS()
class VOIDWITHIN_API ABrokenJaw : public AEnemyBase
{
public:

	ABrokenJaw();

	

private:
	GENERATED_BODY()

	virtual void BeginPlay() override;
	
	
public:
	
	///UPROPERTY(EditAnywhere,BlueprintReadWrite)
	void SetRanges();
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	float MeleeDistance;
	UPROPERTY(BlueprintReadWrite)
	TMap<UPrimitiveComponent*,JawDamagablePartsList> DamagableParts;
	UPROPERTY(EditAnywhere)
	TMap<JawDamagablePartsList,float> PartsHealth;
	UPROPERTY(BlueprintReadWrite)
	USkeletalMeshComponent* GibLeft;
	UPROPERTY(BlueprintReadWrite)
	USkeletalMeshComponent* GibRight;
	UPROPERTY(BlueprintReadWrite)
	UStaticMeshComponent* GibSpawnChestL;
	UPROPERTY(EditAnywhere)
	UNiagaraSystem* NS_GibParts;
	UPROPERTY(EditAnywhere)
	UNiagaraSystem* NS_GibBlood;

	UPROPERTY(BlueprintReadWrite)
	TMap<UPrimitiveComponent*,int> DamageMultiplier;

	UFUNCTION(BlueprintNativeEvent)
		void ProcessDamage(UPrimitiveComponent* HitComponent,FVector HitLocation,FVector HitNormal );
	
	UPROPERTY(EditAnywhere)
	float NonSqMeleeDistance=5;

	FDamageToEnemyInfo LastHitInfo;

	virtual void Tick(float DeltaSeconds) override;
	
	virtual void DamageToEnemy(FDamageToEnemyInfo DamageInfo) override;

	UFUNCTION(BlueprintNativeEvent)
	void TookDamage(JawDamagablePartsList Part);


	UPROPERTY()
	UBrokenJawAnimInstance* JawAnimInstance;

	UPROPERTY(BlueprintReadWrite)
	UPrimitiveComponent* LeftShoulder;
	UPROPERTY(BlueprintReadWrite)
	UPrimitiveComponent* RightShoulder;

	UPROPERTY(EditAnywhere)
	float LeftShoulderHealth=10;
	UPROPERTY(EditAnywhere)
	float RightShoulderHealth=10;
	UPROPERTY()
	bool LeftActive=true;
	UPROPERTY()
	bool RightActive=true;

	
	virtual void Dead() override;

	UFUNCTION()
	  void CriticalHit();
	
AAIController* JawCont;
	UBlackboardComponent* JawBoard;

	
	/*UFUNCTION()
	void ApplyDamage(JawDamagablePartsList DamagedPart);*/
		
};

inline void ABrokenJaw::ProcessDamage_Implementation(UPrimitiveComponent* HitComponent, FVector HitLocation,
	FVector HitNormal)
{
}

