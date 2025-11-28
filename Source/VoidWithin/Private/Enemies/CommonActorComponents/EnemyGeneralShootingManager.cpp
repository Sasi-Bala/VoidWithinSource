// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/CommonActorComponents/EnemyGeneralShootingManager.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Enemies/Public/EnemyBase.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "VoidWithin/VoidWithinCharacter.h"
#include "WorldActors/TokenManager.h"

class AAIController;
// Sets default values for this component's properties
UEnemyGeneralShootingManager::UEnemyGeneralShootingManager()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UEnemyGeneralShootingManager::BeginPlay()
{
	Super::BeginPlay();
	
	GetWorld()->GetTimerManager().SetTimer(TickHandle,this,&UEnemyGeneralShootingManager::CheckForTokens,TickRate,true);
	SortAndCalculateProbability(LightAttackMontages);
	SortAndCalculateProbability(HeavyAttackMontages);
	if (UGameplayStatics::GetPlayerCharacter(GetWorld(),0))
		PlayerRef=Cast<AVoidWithinCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(),0));

	EnemyRef=Cast<AEnemyBase>(GetOwner());
	
	GetWorld()->GetTimerManager().SetTimer(TickHandle,this,&UEnemyGeneralShootingManager::CheckForTokens,TickRate,true);
}


void UEnemyGeneralShootingManager::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);


}

void UEnemyGeneralShootingManager::CheckForTokens()
{

	if (CanShoot)
	if (!IsOnCoolDown)
	{
		ETraceTypeQuery TraceChannel=TraceTypeQuery1;
		FHitResult HitResult;
		AAIController* Controller=Cast<AAIController>(EnemyRef->GetController());
		if (CanChooseAttack)
		ChooseAttachk();
		
		UKismetSystemLibrary::LineTraceSingle(GetWorld(),EnemyRef->GetMesh()->GetSocketLocation(ChosenAttack.EyeSocketName),
			PlayerRef->GetMesh()->GetSocketLocation(FName("head")),TraceChannel,false,TArray<AActor*>{},EDrawDebugTrace::None,HitResult,true);

		if (Controller&&Controller->GetBlackboardComponent())
			if (!(HitResult.IsValidBlockingHit())&&Controller->GetBlackboardComponent()->GetValueAsBool(BlackBoardCanShootKeyName))
			{ 
	
				if (ATokenManager::Instance->GetBaseToken(ChosenAttack.TokenCostToShoot))
				{
					AvailableToken=ChosenAttack.TokenCostToShoot;
			
					this->Shoot();
			

				}	
				else
				{
			
					if (EnemyRef->bPlayerAtFront)
					{
					
						if ((GetWorld()->TimeSeconds-EnemyRef->GameTimeAtWhichPlayerSaw)>=TokenOverRideMaxTime)
						{
					
							this->Shoot();
						
						}
			
					}
			
				}
			}
	}

	
}

void UEnemyGeneralShootingManager::SortAndCalculateProbability(TArray<FAttackMontageStats> &AttackMontage)
{


	AttackMontage.Sort([]
	(const FAttackMontageStats &a,const FAttackMontageStats &b)
	{

	return a.ChoosingProbabiltyPercent<b.ChoosingProbabiltyPercent;
	
	}
	);
	

	
	int CurrentIndex=0;
	for (auto &Element : AttackMontage)
	{
		
		int AdditiveIndex=CurrentIndex;
		while (AdditiveIndex>=0)
		{
			Element.ActualChoosingProbabiltypercent+=AttackMontage[AdditiveIndex].ChoosingProbabiltyPercent;
			AdditiveIndex--;
		
		}

		CurrentIndex++;
		
	}

}

void UEnemyGeneralShootingManager::ChooseAttachk()
{
	CanChooseAttack=false;
	float probabilty=	UKismetMathLibrary::RandomFloat();
	
	if (probabilty<HeavyAttackProbabilty)
	{

		probabilty=UKismetMathLibrary::RandomFloatInRange(0,HeavyAttackMontages[HeavyAttackMontages.Num()-1].ActualChoosingProbabiltypercent);
		for (auto Element : HeavyAttackMontages)
		{

			if (probabilty<=Element.ActualChoosingProbabiltypercent)
			{
				ChosenAttack=Element;
				return;
			}
			
		}

		
	}
	else
	{

			probabilty=UKismetMathLibrary::RandomFloatInRange(0,LightAttackMontages[LightAttackMontages.Num()-1].ActualChoosingProbabiltypercent);
		for (auto Element : LightAttackMontages)
		{

			if (probabilty<=Element.ActualChoosingProbabiltypercent)
			{
				ChosenAttack=Element;
				return;
			}
			
		}
		
	}

	
	
}

void UEnemyGeneralShootingManager::Shoot()
{

	
	
	IsOnCoolDown=true;
 float duration=EnemyRef->GetMesh()->GetAnimInstance()->Montage_Play(ChosenAttack.MontageToPlay);
	FTimerHandle ResetCoolDownHandle;
	FTimerHandle ReturnTokenHandle;


		
	
	
	GetWorld()->GetTimerManager().SetTimer(ResetCoolDownHandle,this,&UEnemyGeneralShootingManager::ResetCoolDown,ChosenAttack.CoolDownTime);
	GetWorld()->GetTimerManager().SetTimer(ReturnTokenHandle,this,&UEnemyGeneralShootingManager::ReturnBackTokenToPool,ChosenAttack.TokenHoldTime);

	
}

void UEnemyGeneralShootingManager::ReturnBackTokenToPool()
{
	ATokenManager::Instance->AvailableBaseTokenCount+=AvailableToken;
	
}

void UEnemyGeneralShootingManager::ResetCoolDown()
{
	CanChooseAttack=true;
	IsOnCoolDown=false;

}

