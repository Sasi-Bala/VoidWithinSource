// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/BrokenJaw/BrokenJawAnimInstance.h"

#include "Enemies/BrokenJaw/BrokenJaw.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"


void UBrokenJawAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);
	if (JawRef)
	{
		Speed=JawRef->GetVelocity().Length();
		float ActualDirection=CalculateDirection(JawRef->GetVelocity(),JawRef->GetActorRotation());
		{
			// if (Direction*ActualDirection<0)
			// {
			// 	DifAmount=abs(abs(Direction)-abs(ActualDirection));
			// 	if (DifAmount>35)
			// 	Direction=FMath::FInterpTo(Direction,ActualDirection,GetWorld()->GetDeltaSeconds(),DeadZoneInterpSpeed);
			// }
			// else
			// {
				Direction=ActualDirection;
		//	}
		}

		CalculateSpineAngle();
		
	}
	else
	{
		JawRef=Cast<ABrokenJaw>(TryGetPawnOwner());
	}
}

void UBrokenJawAnimInstance::CalculateSpineAngle()
{
	if (JawRef&&UGameplayStatics::GetPlayerPawn(GetWorld(),0))
	SpineLookAtAngle=UKismetMathLibrary::FindLookAtRotation(JawRef->GetActorLocation(),UGameplayStatics::GetPlayerPawn(GetWorld(),0)->GetActorLocation());
	SpineLookAtAngle=UKismetMathLibrary::NormalizedDeltaRotator(SpineLookAtAngle,JawRef->GetMesh()->GetSocketRotation(FName("spine_02")));
	SpineLookAtAngle.Yaw=SpineLookAtAngle.Yaw/SpineCount;
	SpineLookAtAngle.Roll=SpineLookAtAngle.Roll/SpineCount;
	SpineLookAtAngle.Pitch=SpineLookAtAngle.Pitch/SpineCount;
	
	
}
