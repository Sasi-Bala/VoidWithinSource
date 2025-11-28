// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/BrokenJaw/BrokenJaw.h"

#include "AIController.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Components/CapsuleComponent.h"
#include "Enemies/BrokenJaw/BrokenJawAnimInstance.h"
#include "Enemies/BrokenJaw/BrokenJawEnums.h"
#include "Enemies/CommonActorComponents/AC_EnemyHealth.h"
#include "Kismet/GameplayStatics.h"

#include "Kismet/KismetSystemLibrary.h"

ABrokenJaw::ABrokenJaw()
{
	SetRanges();
}

void ABrokenJaw::BeginPlay()	
{
	Super::BeginPlay();
	JawCont= Cast<AAIController>(this->Controller);
	JawAnimInstance=Cast<UBrokenJawAnimInstance>(GetMesh()->GetAnimInstance());
	JawBoard= JawCont->GetBlackboardComponent();
	JawBoard->SetValueAsObject(FName("PlayerRef"),UGameplayStatics::GetPlayerPawn(GetWorld(),0));
	EnemyHealthComponent->DeadDelegate.BindUObject(this,&ABrokenJaw::Dead);
	EnemyHealthComponent->HitDelegate.BindUObject(this,&ABrokenJaw::CriticalHit);
	
}



void ABrokenJaw::Dead()
{
	
	Super::Dead();
}

void ABrokenJaw::CriticalHit()
{
	
	ProcessDamage(LastHitInfo.HitComponent,LastHitInfo.HitLocation,LastHitInfo.HitNormal);
	//Cast<AAIController>(this->GetController())->GetBlackboardComponent()->SetValueAsBool(FName("PlayingHitMontage"),true);
	/*if (LastHitInfo.HitComponent)
	{
		if (DamagableParts.Find(LastHitInfo.HitComponent))
		{
			JawDamagablePartsList DamagedPart=	DamagableParts.FindChecked(LastHitInfo.HitComponent);
			ApplyDamage(DamagedPart);
		}
	}*/

	
}

void ABrokenJaw::SetRanges()
{
	MeleeDistance=NonSqMeleeDistance*NonSqMeleeDistance;
	MeleeDistance=1600;
	FString MyFloatString = FString::Printf(TEXT("MyFloat value is: %f"), NonSqMeleeDistance);
	if (GEngine)
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, MyFloatString);
	
}

void ABrokenJaw::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	AAIController* ContRef=Cast<AAIController>(GetController());
	ContRef->GetBlackboardComponent()->SetValueAsVector(FName("EyeSightLoc"),GetActorLocation()+FVector(0,0,this
		->GetCapsuleComponent()->GetScaledCapsuleHalfHeight()));
	ContRef->GetBlackboardComponent()->SetValueAsVector(FName("PlayerLoc"),UGameplayStatics::GetPlayerCharacter(GetWorld(),0)->GetActorLocation());
	
}

void ABrokenJaw::DamageToEnemy(FDamageToEnemyInfo DamageInfo)
{
	
	LastHitInfo=DamageInfo;
	EnemyHealthComponent->ReduceHealth(DamageInfo.Amount);
	if (DamageInfo.HitComponent==LeftShoulder&&LeftActive)
	{
		LeftShoulderHealth-=DamageInfo.Amount;
		if (LeftShoulderHealth<=0)
		{
			JawBoard->SetValueAsBool(FName("LostLeftArm"),true);
			
			
			LeftActive=false;
//			ApplyDamage(JawDamagablePartsList::Shoulder_L);
			ProcessDamage(LastHitInfo.HitComponent,DamageInfo.HitLocation,DamageInfo.HitNormal);
			GetMesh()->BreakConstraint(LastHitInfo.HitNormal*100,FVector::Zero(),FName("upperarm_l"));
		//	Cast<AAIController>(this->GetController())->GetBlackboardComponent()->SetValueAsBool(FName("OnSpecial"),true);
		}
	}

	if (DamageInfo.HitComponent==RightShoulder&&RightActive)
	{
		RightShoulderHealth-=DamageInfo.Amount;
		if (RightShoulderHealth<=0)
		{
			JawBoard->SetValueAsBool(FName("LostRightArm"),true);
			RightActive=false;
			//ApplyDamage(JawDamagablePartsList::Shoulder_R);
			ProcessDamage(LastHitInfo.HitComponent,DamageInfo.HitLocation,DamageInfo.HitNormal);
			GetMesh()->BreakConstraint(LastHitInfo.HitNormal*100,FVector::Zero(),FName("upperarm_r"));
			GetMesh()->SetAllBodiesBelowSimulatePhysics(FName("upperarm_r"),true);	
		//	Cast<AAIController>(this->GetController())->GetBlackboardComponent()->SetValueAsBool(FName("OnSpecial"),true);
		}
	}
	if (JawBoard->GetValueAsEnum(FName("BrokenJawArms"))==1)
	{
	
	if (!(LeftActive&&RightActive))
	{
		
		JawBoard->SetValueAsEnum(FName("BrokenJawArms"),2);
		
	}
	}
	if (JawBoard->GetValueAsEnum(FName("BrokenJawArms"))==2)
	{
		if (!(LeftActive||RightActive))
		{
			JawBoard->SetValueAsEnum(FName("BrokenJawArms"),0);
			JawAnimInstance->CurrentArmState=BrokenJawArms::None;
			this->bUseControllerRotationYaw=true;
		}
		
	}
	
	
}

void ABrokenJaw::TookDamage_Implementation(JawDamagablePartsList Part)
{

	
}



