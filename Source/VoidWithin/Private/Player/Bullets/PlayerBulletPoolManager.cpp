// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/Bullets/PlayerBulletPoolManager.h"

#include "Kismet/KismetSystemLibrary.h"
#include "Player/Bullets/IPlayerPoolableBullets.h"
#include "Player/Bullets/PlayeBulletBase.h"
#include "WorldActors/ObjectPooler.h"
APlayerBulletPoolManager* APlayerBulletPoolManager::Instance=nullptr;
// Sets default values
APlayerBulletPoolManager::APlayerBulletPoolManager()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void APlayerBulletPoolManager::BeginPlay()
{
	Super::BeginPlay();
	Instance = this;
	World = GetWorld();

	for (const auto& Class : PreloadClasses)
	{
		RegisterPool(Class, PreSpawnCount);
	}
	
}

// Called every frame
void APlayerBulletPoolManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

APlayerBulletPoolManager* APlayerBulletPoolManager::GetInstance()
{
	return  Instance;
}

void APlayerBulletPoolManager::RegisterPool(TSubclassOf<AActor> ActorClass, int32 InitialSize)
{

	if (!ActorClass) return;

	UClass* RawClass = ActorClass.Get();
	FPoolList& PoolList = PoolMap.FindOrAdd(RawClass);

	for (int32 i = 0; i < InitialSize; ++i)
	{
		AActor* NewActor = World->SpawnActor<AActor>(RawClass, FVector(0, 0, -1000), FRotator::ZeroRotator);
        
		IIPlayerPoolableBullets* PoolableActor=Cast<IIPlayerPoolableBullets>(NewActor);
		if (PoolableActor)
			PoolableActor->OnDeactivateToPool();
		PoolList.Actors.Add(NewActor);
		
	}
}

AActor* APlayerBulletPoolManager::GetFromPool(TSubclassOf<AActor> ActorClass)
{
	if (!ActorClass) return nullptr;

	UClass* RawClass = ActorClass.Get();
	FPoolList& PoolList = PoolMap.FindOrAdd(RawClass);

	for (AActor* Actor : PoolList.Actors)
	{
		APlayeBulletBase* PooledActor;
		PooledActor=Cast<APlayeBulletBase>(Actor);
        
		if (PooledActor && !(PooledActor->bCurrentlyActive))
		{
			IIPlayerPoolableBullets* PoolableActor=Cast<IIPlayerPoolableBullets>(Actor);
			if (PoolableActor)
				PoolableActor->OnActivateFromPool();
			else
			{
			
			}
			return Actor;
		}
	}

	AActor* NewActor = World->SpawnActor<AActor>(RawClass, FVector(0, 0, -1000), FRotator::ZeroRotator);
   
	PoolList.Actors.Add(NewActor);
	IIPlayerPoolableBullets* PoolableActor=Cast<IIPlayerPoolableBullets>(NewActor);
	if (PoolableActor)
	{
		PoolableActor->OnActivateFromPool();
		return NewActor;

	}
	return nullptr;
}

void APlayerBulletPoolManager::ReturnToPool(AActor* Actor)
{
	IIPlayerPoolableBullets* PoolableActor=Cast<IIPlayerPoolableBullets>(Actor);
	if (PoolableActor)
		PoolableActor->OnDeactivateToPool();
	
}

