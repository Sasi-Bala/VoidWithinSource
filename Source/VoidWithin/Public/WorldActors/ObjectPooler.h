#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ObjectPooler.generated.h"

USTRUCT()
struct FPlayerBulletPoolList
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<TObjectPtr<AActor>> Actors;
};
	
UCLASS()
class VOIDWITHIN_API AObjectPooler : public AActor
{
	GENERATED_BODY()

public:
	AObjectPooler();

	UFUNCTION(BlueprintCallable)
	static AObjectPooler* GetInstance();

	UFUNCTION(BlueprintCallable, Category="Pooling")
	void RegisterPool(TSubclassOf<AActor> ActorClass, int32 InitialSize);

	UFUNCTION(BlueprintCallable, Category="Pooling")
	AActor* GetFromPool(TSubclassOf<AActor> ActorClass);

	UFUNCTION(BlueprintCallable, Category="Pooling")
	void ReturnToPool(AActor* Actor);

protected:
	virtual void BeginPlay() override;

private:
	static AObjectPooler* Instance;

	UPROPERTY()
	TMap<TObjectPtr<UClass>, FPlayerBulletPoolList> PoolMap;

	UPROPERTY(EditAnywhere, Category="Pre-Spawning")
	TArray<TSubclassOf<AActor>> PreloadClasses;

	UPROPERTY(EditAnywhere, Category="Pre-Spawning")
	int32 PreSpawnCount = 10;

	UWorld* World;
};
