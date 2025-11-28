// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SpinTip.generated.h"

class USphereComponent;
class UProjectileMovementComponent;

UCLASS()
class VOIDWITHIN_API ASpinTip : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ASpinTip();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UStaticMeshComponent* TipMesh;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	USphereComponent* SphereComponent;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UProjectileMovementComponent* ProjectileMovementComponent;

};
