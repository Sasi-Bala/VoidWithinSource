// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/CommonAnimNotifies/NotifyStateSphereTraceEnemy.h"

#include "Kismet/GameplayStatics.h"
#include "Player/PlayerActorComponents/AC_PlayerHealthComponent.h"
#include "VoidWithin/VoidWithinCharacter.h"

void UNotifyStateSphereTraceEnemy::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                              float FrameDeltaTime, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);

	if (MeshComp->GetWorld())
	{
		UWorld* WorldRef=MeshComp->GetWorld();

		if (Cast<AVoidWithinCharacter>(UGameplayStatics::GetPlayerCharacter(WorldRef,0)))
		{

			AVoidWithinCharacter*
				
			PlayerRef=Cast<AVoidWithinCharacter>(UGameplayStatics::GetPlayerCharacter(WorldRef,0));
			
			FVector StartLoc=MeshComp->GetSocketLocation(TraceStartSocketName);
			FVector EndLoc=MeshComp->GetSocketLocation(TraceEndSocketName);
			TArray<AActor*> ActorsToIgnore;
			ActorsToIgnore.Add(MeshComp->GetOwner());
			FHitResult OutHit;
			
			UKismetSystemLibrary::SphereTraceSingleForObjects(WorldRef,StartLoc,EndLoc,TraceRadius,ObjectTypesToTrace,false,ActorsToIgnore,
				DrawDebug?EDrawDebugTrace::ForDuration:
				EDrawDebugTrace::None,OutHit,true,FLinearColor::Red,FLinearColor::Green,5.f);
			if (OutHit.bBlockingHit)
			{
				FPlayerDamageInfo DamageInfo={.HitComponent = OutHit.GetComponent(), .HitNormal = OutHit.Normal, .HitLocation = OutHit.Location,
					.DamageAmount =DamageAmount	 };
				PlayerRef->PlayerHealthComponent->ReduceHealth(DamageInfo);
				
			}
		
		}
		
	}
}
