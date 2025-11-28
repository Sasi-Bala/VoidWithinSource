// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h"
#include "Components/CapsuleComponent.h"
#include "LevelUnLoaderBox.generated.h"


UCLASS()
class VOIDWITHIN_API ALevelUnLoaderBox : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ALevelUnLoaderBox();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	UFUNCTION(BlueprintNativeEvent)
	void BPEOnCheckPointReached();


	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UBoxComponent* TriggerBox;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	int Index;
	UFUNCTION()
	void OnCheckPointReached( UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult & SweepResult);
	
	UPROPERTY()
	USceneComponent* RootSceneComponent;
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UCapsuleComponent* PlayerTransform;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	TArray<FName> LevelsToUnLoad;


};
