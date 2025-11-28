// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VS_EnemyLoader.generated.h"

class UBoxComponent;

UCLASS()
class VOIDWITHIN_API AVS_EnemyLoader : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AVS_EnemyLoader();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	int Index;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	USceneComponent* RootSceneComponent;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UBoxComponent* BoxComponent;

};
