// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TokenManager.generated.h"

UCLASS()
class VOIDWITHIN_API ATokenManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ATokenManager();

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float AvailableBaseTokenCount;
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;


	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
public:	
	static ATokenManager* Instance;

	bool GetBaseToken(float Cost);
	


};
