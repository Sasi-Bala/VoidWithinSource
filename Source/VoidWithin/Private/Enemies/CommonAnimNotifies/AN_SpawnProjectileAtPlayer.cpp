// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/CommonAnimNotifies/AN_SpawnProjectileAtPlayer.h"

#include "Enemies/EnemyProjectileBase.h"
#include "GameFramework/Character.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"


/*void UAN_SpawnProjectileAtPlayer::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation)
{
	Super::Notify(MeshComp, Animation);
	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner=MeshComp->GetOwner();
	if (APawn *Owner=Cast<APawn>(MeshComp->GetOwner()))
	SpawnParams.Instigator=Owner;
	SpawnedProjectileBase=GetWorld()->SpawnActor<AEnemyProjectileBase>(ProjectileRef,MeshComp->GetSocketLocation(SpawnSocketName),MeshComp->GetSocketRotation(SpawnSocketName),SpawnParams);
	if (UGameplayStatics::GetPlayerPawn(GetWorld(),0))
	 LookAtAngle=UKismetMathLibrary::FindLookAtRotation(MeshComp->GetSocketLocation(SpawnSocketName),UGameplayStatics::GetPlayerPawn(GetWorld(),0)->GetActorLocation());
	if (EnableGravity)
	{
		SpawnedProjectileBase->ProjectileMovementComponent->ProjectileGravityScale=GravityScale;
	}
	else
	{
		SpawnedProjectileBase->ProjectileMovementComponent->ProjectileGravityScale=0;
	}
	SpawnedProjectileBase->SetActorRotation(LookAtAngle,ETeleportType::TeleportPhysics);
	FVector Direction;
	if (UGameplayStatics::GetPlayerPawn(GetWorld(),0))
		Direction=UGameplayStatics::GetPlayerPawn(GetWorld(),0)->GetActorLocation()-MeshComp->GetSocketLocation(SpawnSocketName);
	Direction.Normalize();
	SpawnedProjectileBase->ProjectileMovementComponent->Velocity=Direction*Speed;

}*/

void UAN_SpawnProjectileAtPlayer::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);

	if (UGameplayStatics::GetPlayerCharacter(MeshComp->GetWorld(),0))	
	{
	if (MeshComp->GetWorld())
    	{
		
		
	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner=MeshComp->GetOwner();
	if (APawn *Owner=Cast<APawn>(MeshComp->GetOwner()))
		SpawnParams.Instigator=Owner;
	
	SpawnedProjectileBase=MeshComp->GetWorld()->SpawnActor<AEnemyProjectileBase>(ProjectileRef,MeshComp->GetSocketLocation(SpawnSocketName),MeshComp->GetSocketRotation(SpawnSocketName),SpawnParams);
	if (UGameplayStatics::GetPlayerCharacter(MeshComp->GetWorld(),0))
		LookAtAngle=UKismetMathLibrary::FindLookAtRotation(MeshComp->GetSocketLocation(SpawnSocketName),UGameplayStatics::GetPlayerCharacter(MeshComp->GetWorld(),0)->GetMesh()->GetSocketLocation(TargetSocketName));
	if (EnableGravity)
	{
		SpawnedProjectileBase->ProjectileMovementComponent->ProjectileGravityScale=GravityScale;
	}
	else
	{
		SpawnedProjectileBase->ProjectileMovementComponent->ProjectileGravityScale=0;
	}
	SpawnedProjectileBase->SetActorRotation(LookAtAngle,ETeleportType::TeleportPhysics);
	FVector Direction;
	if (UGameplayStatics::GetPlayerPawn(MeshComp->GetWorld(),0))
		Direction=UGameplayStatics::GetPlayerCharacter(MeshComp->GetWorld(),0)->GetMesh()->GetSocketLocation(TargetSocketName)-MeshComp->GetSocketLocation(SpawnSocketName);
	Direction.Normalize();
	SpawnedProjectileBase->ProjectileMovementComponent->Velocity=Direction*Speed;
	}
	else
	{if (!GetWorld())	
	{
		
	}
	}
	}
}
