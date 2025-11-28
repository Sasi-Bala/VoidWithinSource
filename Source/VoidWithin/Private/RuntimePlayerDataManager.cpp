// Fill out your copyright notice in the Description page of Project Settings.


#include "RuntimePlayerDataManager.h"

#include "Kismet/KismetSystemLibrary.h"

// Sets default values
ARuntimePlayerDataManager::ARuntimePlayerDataManager()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ARuntimePlayerDataManager::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ARuntimePlayerDataManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (!GetWorld()->GetFirstPlayerController()->GetPawn())
	{
		return;
	}
	
	FVector PlayerLocation=GetWorld()->GetFirstPlayerController()->GetPawn()->GetActorLocation();
	FHitResult Hit;
	
	UKismetSystemLibrary::LineTraceSingleForObjects(
		GetWorld(),
		FVector(PlayerLocation.X, PlayerLocation.Y, PlayerLocation.Z),
		FVector(PlayerLocation.X, PlayerLocation.Y, PlayerLocation.Z - 10000),
		TArray<TEnumAsByte<EObjectTypeQuery>> {ObjectTypeQuery1},
		false,
		TArray<AActor*>(),
		EDrawDebugTrace::Type::None,
		Hit,
		true
	);	float GroundZValue=Hit.ImpactPoint.Z;
	PlayerLocationProjectedToGround=FVector(PlayerLocation.X,PlayerLocation.Y,GroundZValue);

}

