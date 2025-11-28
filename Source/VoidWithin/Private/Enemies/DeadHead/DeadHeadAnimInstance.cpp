// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/DeadHead/DeadHeadAnimInstance.h"

#include "Enemies/DeadHead/DeadHead.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"

void UDeadHeadAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	DeadHeadRef=Cast<ADeadHead>(TryGetPawnOwner());

}

void UDeadHeadAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);
	if (DeadHeadRef)
	{
		if (GetWorld()&&UGameplayStatics::GetPlayerCharacter(GetWorld(),0))
		{
	LookAtLocation= UGameplayStatics::GetPlayerCharacter(GetWorld(),0)->GetActorLocation();
			StartingPoint=DeadHeadRef->GetMesh()->GetSocketTransform(CenterPoint);
	FRotator Value=		UKismetMathLibrary::FindRelativeLookAtRotation(StartingPoint,LookAtLocation);

	float TargetYaw=FocusPlayer?Value.Yaw:0;
		float TargetPitch=FocusPlayer?	Value.Pitch:0;
			
	RotationYaw=FMath::FInterpTo(RotationYaw,TargetYaw,GetWorld()->GetDeltaSeconds(),RotationInterpSpeed);
			RotationPitch=FMath::FInterpTo(RotationPitch,TargetPitch,GetWorld()->GetDeltaSeconds(),RotationInterpSpeed);

		}


		
	}
}
