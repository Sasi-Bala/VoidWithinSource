// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CheckPoint_Base.generated.h"

class UCapsuleComponent;
class AV2_PlayerPickUpBase;

UCLASS()
class VOIDWITHIN_API ACheckPoint_Base : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ACheckPoint_Base();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	TArray<AV2_PlayerPickUpBase*> PickUpsBehindThisCheckPoint;

	UFUNCTION(BlueprintNativeEvent)
	void OnCheckPointReached();

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	int CheckPointIndex;

	
 
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TMap<FVector,AV2_PlayerPickUpBase*> PickUpsReference;

	
	
	UPROPERTY()
	USceneComponent* RootSceneComponent;
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UCapsuleComponent* PlayerTransform;

	
};
