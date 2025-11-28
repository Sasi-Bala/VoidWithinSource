// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "V2_PlayerPickUpBase.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPlayerOverlapDelegate);


UCLASS()
class VOIDWITHIN_API AV2_PlayerPickUpBase : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AV2_PlayerPickUpBase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnPlayerOverlapDelegate OnPlayerOverlap;


	// Called every frame	
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bIsPickedUp = false;


	UFUNCTION(BlueprintNativeEvent,BlueprintCallable)
	void EnablePickUp();

	UFUNCTION(BlueprintNativeEvent,BlueprintCallable)
	void DisablePickUp();

	

};
