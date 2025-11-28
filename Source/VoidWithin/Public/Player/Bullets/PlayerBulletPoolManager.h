// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PlayerBulletPoolManager.generated.h"

USTRUCT()
struct FPoolList
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<TObjectPtr<AActor>> Actors;
};
UCLASS()
class VOIDWITHIN_API APlayerBulletPoolManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	APlayerBulletPoolManager();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	UFUNCTION(BlueprintCallable)
	static APlayerBulletPoolManager* GetInstance();

	UFUNCTION(BlueprintCallable, Category="Pooling")
	void RegisterPool(TSubclassOf<AActor> ActorClass, int32 InitialSize);

	UFUNCTION(BlueprintCallable, Category="Pooling")
	AActor* GetFromPool(TSubclassOf<AActor> ActorClass);

	UFUNCTION(BlueprintCallable, Category="Pooling")
	void ReturnToPool(AActor* Actor);



	static APlayerBulletPoolManager* Instance;

	UPROPERTY()
	TMap<TObjectPtr<UClass>, FPoolList> PoolMap;

	UPROPERTY(EditAnywhere, Category="Pre-Spawning")
	TArray<TSubclassOf<AActor>> PreloadClasses;

	UPROPERTY(EditAnywhere, Category="Pre-Spawning")
	int32 PreSpawnCount = 10;

	UWorld* World;

};
