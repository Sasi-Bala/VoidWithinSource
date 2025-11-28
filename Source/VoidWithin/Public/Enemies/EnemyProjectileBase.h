// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WorldActors/PoolableActorBase.h"
#include "EnemyProjectileBase.generated.h"

class USphereComponent;
class UNiagaraComponent;
class UProjectileMovementComponent;

UCLASS()
class VOIDWITHIN_API AEnemyProjectileBase : public APoolableActorBase
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AEnemyProjectileBase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	UPROPERTY(EditAnywhere,BlueprintReadWrite)	
	UProjectileMovementComponent *ProjectileMovementComponent;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	USphereComponent *Root;
	UPROPERTY(VisibleAnywhere, meta = (AllowPrivateAccess = true),BlueprintReadWrite)
	UNiagaraComponent* BaseProjectileVFX;

	UPROPERTY(BlueprintReadWrite)
	AActor* SpawnOwner;

	
	virtual void Tick(float DeltaTime) override;

};
