// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AC_PlayerSpinLauncher.generated.h"


class UPlayMontageCallbackProxy;
class ASpinTip;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class VOIDWITHIN_API UAC_PlayerSpinLauncher : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UAC_PlayerSpinLauncher();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UPROPERTY(BlueprintReadWrite)
	USkeletalMeshComponent* SpinnerGunMesh;
UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UAnimMontage*ShootMontage;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	TSubclassOf<ASpinTip> SpinTip;
	bool bSpinLaucherActive=false;
	void LaunchSpinner();
	UPROPERTY(BlueprintReadOnly)
	ASpinTip *SpinTipRef;
	FName SpinnerSocketName="SpinnerSocket";

	
		
};
