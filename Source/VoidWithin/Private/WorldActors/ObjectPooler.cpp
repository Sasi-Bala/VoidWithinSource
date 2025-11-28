

#include "WorldActors/ObjectPooler.h"
#include "Interfaces/IPoolableActor.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include"WorldActors/PoolableActorBase.h"
AObjectPooler* AObjectPooler::Instance = nullptr;

AObjectPooler::AObjectPooler()
{
    PrimaryActorTick.bCanEverTick = false;
}

void AObjectPooler::BeginPlay()
{
    Super::BeginPlay();

    Instance = this;
    World = GetWorld();

    for (const auto& Class : PreloadClasses)
    {
        RegisterPool(Class, PreSpawnCount);
    }
}




AObjectPooler* AObjectPooler::GetInstance()
{
    return Instance;
}

void AObjectPooler::RegisterPool(TSubclassOf<AActor> ActorClass, int32 InitialSize)
{
    if (!ActorClass) return;

    UClass* RawClass = ActorClass.Get();
    FPlayerBulletPoolList& PoolList = PoolMap.FindOrAdd(RawClass);

    for (int32 i = 0; i < InitialSize; ++i)
    {
        AActor* NewActor = World->SpawnActor<AActor>(RawClass, FVector(0, 0, -1000), FRotator::ZeroRotator);
        
            IIPoolableActor* PoolableActor=Cast<IIPoolableActor>(NewActor);
             if (PoolableActor)
            PoolableActor->OnDeactivateToPool();
            PoolList.Actors.Add(NewActor);
        
    }
}

AActor* AObjectPooler::GetFromPool(TSubclassOf<AActor> ActorClass)
{
    if (!ActorClass) return nullptr;

    UClass* RawClass = ActorClass.Get();
    FPlayerBulletPoolList& PoolList = PoolMap.FindOrAdd(RawClass);

    for (AActor* Actor : PoolList.Actors)
    {
        APoolableActorBase* PooledActor;
        PooledActor=Cast<APoolableActorBase>(Actor);
        
        if (PooledActor && !(PooledActor->bCurrentlyActive))
        {
            IIPoolableActor* PoolableActor=Cast<IIPoolableActor>(Actor);
            if (PoolableActor)
            PoolableActor->OnActivateFromPool();
            return Actor;
        }
    }

    AActor* NewActor = World->SpawnActor<AActor>(RawClass, FVector(0, 0, -1000), FRotator::ZeroRotator);
   
        PoolList.Actors.Add(NewActor);
        IIPoolableActor* PoolableActor=Cast<IIPoolableActor>(NewActor);
    if (PoolableActor)
    {
        PoolableActor->OnActivateFromPool();
        return NewActor;

    }
    return nullptr;
}

void AObjectPooler::ReturnToPool(AActor* Actor)
{
   
        IIPoolableActor* PoolableActor=Cast<IIPoolableActor>(Actor);
        if (PoolableActor)
        PoolableActor->OnDeactivateToPool();
    
}
