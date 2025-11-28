// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/FlamePouch/FlamePouchAnimInstance.h"

#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "VoidWithin/VoidWithinCharacter.h"

void UFlamePouchAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);
	if (PlayerRef)
		PlayerLocation=PlayerRef->GetActorLocation();
	else
	{
		if (Cast<AVoidWithinCharacter>(UGameplayStatics::GetPlayerPawn(GetWorld(),0)))
			PlayerRef=Cast<AVoidWithinCharacter>(UGameplayStatics::GetPlayerPawn(GetWorld(),0));
	}
	if (TryGetPawnOwner())
if (TryGetPawnOwner()->GetWorld()!=nullptr)
{
	FrontR=	UKismetMathLibrary::FInterpTo(FrontR,0,TryGetPawnOwner()->GetWorld()->GetDeltaSeconds(),ArmAnimInterpSpeed);
	FrontL=	UKismetMathLibrary::FInterpTo(FrontL,0,TryGetPawnOwner()->GetWorld()->GetDeltaSeconds(),ArmAnimInterpSpeed);
	BackL=	UKismetMathLibrary::FInterpTo(BackL,0,TryGetPawnOwner()->GetWorld()->GetDeltaSeconds(),ArmAnimInterpSpeed);
	BackR=	UKismetMathLibrary::FInterpTo(BackR,0,TryGetPawnOwner()->GetWorld()->GetDeltaSeconds(),ArmAnimInterpSpeed);
}
}

void UFlamePouchAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();
	if (Cast<AVoidWithinCharacter>(UGameplayStatics::GetPlayerPawn(GetWorld(),0)))
	PlayerRef=Cast<AVoidWithinCharacter>(UGameplayStatics::GetPlayerPawn(GetWorld(),0));
	
}
