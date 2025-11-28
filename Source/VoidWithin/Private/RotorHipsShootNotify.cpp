// Fill out your copyright notice in the Description page of Project Settings.


#include "RotorHipsShootNotify.h"

#include "RuntimePlayerDataManager.h"
#include "Kismet/GameplayStatics.h"
#include "Player/PlayerActorComponents/AC_PlayerHealthComponent.h"
#include "VoidWithin/VoidWithinCharacter.h"

void URotorHipsShootNotify::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                   const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);
}
	/*Super::Notify(MeshComp, Animation, EventReference);
	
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



		
			float InAccuracyAngle=UKismetMathLibrary::MapRangeClamped(PlayerRef->GetVelocity().Length(),InAccuracyCharacterMinSpeed,InAccuracyMaxCharacterSpeed,0,MaxInaccuracyAngle);
			Direction=UKismetMathLibrary::RandomUnitVectorInConeInDegrees(Direction,InAccuracyAngle);
			Direction.Normalize();

			/*
			FVector Right = FVector::CrossProduct(Direction, FVector::UpVector).GetSafeNormal();
			FVector Up = FVector::CrossProduct(Right, Direction).GetSafeNormal();
	
			float MaxOffset = FMath::GetMappedRangeValueClamped(
		FVector2D(0.0f, MaxPlayerSpeed),
		FVector2D(0.0f, MaxInaccuracyRadius),
		PlayerRef->GetVelocity().Size()
	);
			float Angle = FMath::RandRange(0.0f, 2 * PI);
			float Radius = FMath::RandRange(0.0f, MaxOffset);
			FVector Offset = Right * FMath::Cos(Angle) * Radius + Up * FMath::Sin(Angle) * Radius;
			
			FVector FinalTarget = TargetLoc + Offset;
			FVector FinalDirection = (FinalTarget - StarLocation).GetSafeNormal();
			Direction=FinalDirection;
			#1#
		

	
		
			ProjectleRef->ProjectileMovementComponent->MaxSpeed=ProjectileSpeed;
			ProjectleRef->ProjectileMovementComponent->Velocity=Direction*ProjectileSpeed;
		
		}
	}
}

FVector URotorHipsShootNotify::CalculateTargetLocation()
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
	
	
		
	return FinalPoistion;;
}
*/
