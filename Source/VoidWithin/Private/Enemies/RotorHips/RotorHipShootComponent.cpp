// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/RotorHips/RotorHipShootComponent.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Components/CapsuleComponent.h"
#include "Enemies/Public/EnemyBase.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "WorldActors/TokenManager.h"


// Sets default values for this component's properties
URotorHipShootComponent::URotorHipShootComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void URotorHipShootComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}

void URotorHipShootComponent::CheckForTokens()
{
	if (IsOnCoolDown)
		return;
	AEnemyBase*		EnemyRef=Cast<AEnemyBase>(GetOwner());
	float Dot;
	FVector DirectionToPlayer=UGameplayStatics::GetPlayerCharacter(GetWorld(),0)->GetActorLocation()-GetOwner()->GetActorLocation();
	DirectionToPlayer.Normalize();
	FVector ArmDirection=EnemyRef->GetMesh()->GetSocketLocation(FName("forearm_twist_r"))-EnemyRef->GetMesh()->GetSocketLocation(FName("forearm_stretch_r"));
	ArmDirection.Normalize();
	Dot=FVector::DotProduct(ArmDirection,DirectionToPlayer);
	//UKismetSystemLibrary::PrintString(GetWorld(),FString::SanitizeFloat(Dot));

if (Dot<0.5)
{
	UKismetSystemLibrary::PrintString(GetWorld(),FString("Dot is Less thann 0.5"));
	return;
	
}
	if (IsShooting)
	{
		return;
		
	}
	AAIController* Cont=Cast<AAIController>(Cast<ACharacter>(GetOwner())->GetController());
	if (!Cont)
	{
		return;
	}
	UBlackboardComponent *bb=Cont->GetBlackboardComponent();
	if (!bb)
	{
		return;
	}
	bool CanShoot=bb->GetValueAsBool(FName("CanShoot"));
//	CanShoot=true;
	
	if (CanShoot)
	{
		UKismetSystemLibrary::PrintString(GetWorld(),FString("Made it to can shoot"));

		
		ACharacter* PlayerRef=UGameplayStatics::GetPlayerCharacter(GetWorld(),0);
		ETraceTypeQuery TraceChannel=TraceTypeQuery1;
		FHitResult Hit;
		UKismetSystemLibrary::LineTraceSingle(GetWorld(),EnemyRef->GetMesh()->GetSocketLocation(FName("MuzzleLocation")),PlayerRef->GetActorLocation()+FVector(0,0,PlayerRef->GetCapsuleComponent()->GetScaledCapsuleHalfHeight()),TraceChannel,false,TArray<AActor*>(),EDrawDebugTrace::None,Hit,true);

		if (Hit.IsValidBlockingHit())
		{
			return;
		}


		if (EnemyRef->bPlayerAtFront)
		{
				
				
			if ((GetWorld()->TimeSeconds-EnemyRef->GameTimeAtWhichPlayerSaw)>=TokenOverRideMaxTime)
			{
				IsShooting=true;
				IsOnCoolDown=true;
			//	AvailableToken=TokenCostToShoot;
				this->ShootAtPlayer();
				FTimerHandle ReturnTokenHandle;
				FTimerHandle ResetCoolDownHandle;
				
				GetWorld()->GetTimerManager().SetTimer(ReturnTokenHandle,this,&URotorHipShootComponent::ReturnTokenCallback,TokenHoldTime,false);
				GetWorld()->GetTimerManager().SetTimer(ResetCoolDownHandle,this,&URotorHipShootComponent::ResetCoolDownCallback,CoolDownTime+UKismetMathLibrary::RandomFloatInRange(0,0.1));

				
			}
			
			else
			{
				
			
		
				if (ATokenManager::Instance->GetBaseToken(TokenCostToShoot))
				{
					IsShooting=true;
					IsOnCoolDown=true;
					AvailableToken=TokenCostToShoot;
					this->ShootAtPlayer();
					FTimerHandle ReturnTokenHandle;
					FTimerHandle ResetCoolDownHandle;
			
					GetWorld()->GetTimerManager().SetTimer(ReturnTokenHandle,this,&URotorHipShootComponent::ReturnTokenCallback,TokenHoldTime,false);
					GetWorld()->GetTimerManager().SetTimer(ResetCoolDownHandle,this,&URotorHipShootComponent::ResetCoolDownCallback,CoolDownTime+UKismetMathLibrary::RandomFloatInRange(0,0.1));

				}
		
		
		
			}
		}
	}
}

void URotorHipShootComponent::ShootAtPlayer()
{

	UKismetSystemLibrary::PrintString(GetWorld(),FString("Playing the montage"));
	UAnimMontage* ToPlayMontage=UKismetMathLibrary::RandomBool()?ShootMontage1:ShootMontage2;
	AEnemyBase*		EnemyRef=Cast<AEnemyBase>(GetOwner());
	float Duration=EnemyRef->GetMesh()->GetAnimInstance()->Montage_Play(ToPlayMontage);
	FTimerHandle ShootDoneHandle;
	GetWorld()->GetTimerManager().SetTimer(ShootDoneHandle,FTimerDelegate::CreateLambda([=,this]()
	{
		IsShooting=false;
	}),Duration,false);
	
}

void URotorHipShootComponent::ReturnTokenCallback()
{
	ATokenManager::Instance->AvailableBaseTokenCount+=AvailableToken;
}

void URotorHipShootComponent::ResetCoolDownCallback()
{
	IsOnCoolDown=false;
}

void URotorHipShootComponent::StartLookingForToken()
{

	FTimerHandle CheckForTokenHandle;
	GetWorld()->GetTimerManager().SetTimer(CheckForTokenHandle,this,&URotorHipShootComponent::CheckForTokens,0.1f,true);
}

// Called every frame
void URotorHipShootComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                            FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

