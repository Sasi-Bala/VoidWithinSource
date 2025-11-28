// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/SteamCopter/SteamCopterLightFireNotify.h"

#include "Enemies/EnemyProjectileBase.h"
#include "EntitySystem/MovieSceneEntitySystemRunner.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Player/PlayerActorComponents/AC_PlayerHealthComponent.h"
#include "VoidWithin/VoidWithinCharacter.h"
#include "WorldActors/ObjectPooler.h"

	void USteamCopterLightFireNotify::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                         const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);

	if (MeshComp->GetWorld())
	{
		MeshCompRef=MeshComp;
	if (Cast<AVoidWithinCharacter>(UGameplayStatics::GetPlayerCharacter(MeshComp->GetWorld(),0)))
	{

		
		PlayerRef=Cast<AVoidWithinCharacter>(UGameplayStatics::GetPlayerCharacter(MeshComp->GetWorld(),0));
	
		FVector TargetLoc=CalculateTargetLocation();
		FVector StarLocation=MeshComp->GetSocketLocation(ProjectileSpawnLocation);
		ProjectleRef=Cast<AEnemyProjectileBase>(AObjectPooler::GetInstance()->GetFromPool(ProjectileBP));
		ProjectleRef->SpawnOwner=MeshComp->GetOwner();
		FRotator SpawnAngle=		UKismetMathLibrary::FindLookAtRotation(StarLocation,TargetLoc);

		ProjectleRef->SetActorLocation(StarLocation);
		ProjectleRef->SetActorRotation(SpawnAngle);
		FVector Direction=TargetLoc-StarLocation;
			Direction.Normalize();



		

		float InAccuracyAngle=InAccuracyCurve->GetFloatValue(PlayerRef->PlayerHealthComponent->CurrentArmour);	

		Direction=UKismetMathLibrary::RandomUnitVectorInConeInDegrees(Direction,InAccuracyAngle);
		Direction.Normalize();


		

	
		
		ProjectleRef->ProjectileMovementComponent->MaxSpeed=ProjectileSpeed;
		ProjectleRef->ProjectileMovementComponent->Velocity=Direction*ProjectileSpeed;
		
	}
	}
		
}

FVector USteamCopterLightFireNotify::CalculateTargetLocation()
{
		
	FVector TargetLoc=PlayerRef->GetMesh()->GetSocketLocation(FName("head"));
	FVector StarLocation=MeshCompRef->GetSocketLocation(ProjectileSpawnLocation);
	float InverseSpeed=1/ProjectileSpeed;

	float DistanceToTarget=(StarLocation-TargetLoc).Length();
	
	float InitalTimeToTarget=InverseSpeed*DistanceToTarget;
	FVector FinalPoistion=PlayerRef->GetMesh()->GetSocketLocation(FName("head"))+(PlayerRef->PlayerHealthComponent->AverageVelocity*InitalTimeToTarget);

	for (int i=0;i<TotalLoopCount;i++)
	{
		DistanceToTarget=(StarLocation-FinalPoistion).Length();
		InitalTimeToTarget=InverseSpeed*DistanceToTarget;
		FinalPoistion=PlayerRef->GetMesh()->GetSocketLocation(FName("head"))+(PlayerRef->PlayerHealthComponent->AverageVelocity*InitalTimeToTarget);
		
	}
	
	
		
			return  FinalPoistion;;
		
}
