// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/CommonEnemyBTScripts/BT_PlayBBMontage.h"

#include "AIController.h"
#include "PlayMontageCallbackProxy.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "GameFramework/Character.h"
#include "Kismet/KismetSystemLibrary.h"

EBTNodeResult::Type UBT_PlayBBMontage::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    TreeRef = &OwnerComp;
    CompletedPlaying = false;
    float Duration = 0;

    ControllerCharacter = Cast<ACharacter>(OwnerComp.GetAIOwner()->GetPawn());
    if (!ControllerCharacter || !ControllerCharacter->GetMesh() || !ControllerCharacter->GetMesh()->GetAnimInstance())
    {
        UE_LOG(LogTemp, Warning, TEXT("Failed to get character or animation instance"));
        return EBTNodeResult::Failed;  // Gracefully fail if there's an issue
    }

    // Get the animation montage from the blackboard
    AnimationToPlay = Cast<UAnimMontage>(OwnerComp.GetAIOwner()->GetBlackboardComponent()->GetValueAsObject(MontageToPlay.SelectedKeyName));
    if (!AnimationToPlay)
    {
        UE_LOG(LogTemp, Warning, TEXT("No montage found in the blackboard"));
        CompletedPlaying = true;
        return EBTNodeResult::Succeeded;
    }

    // Create proxy for callbacks
    PlayMontageCallbackProxy = UPlayMontageCallbackProxy::CreateProxyObjectForPlayMontage(ControllerCharacter->GetMesh(), AnimationToPlay);
    if (!PlayMontageCallbackProxy)
    {
        UE_LOG(LogTemp, Warning, TEXT("Failed to create PlayMontageCallbackProxy"));
        return EBTNodeResult::Failed;
    }

    // Bind the callbacks before playing the montage
    PlayMontageCallbackProxy->OnCompleted.AddDynamic(this, &UBT_PlayBBMontage::AnimationDonePlaying);
    PlayMontageCallbackProxy->OnInterrupted.AddDynamic(this, &UBT_PlayBBMontage::AnimationInterupted);

    // Play the montage and get its duration
    Duration = ControllerCharacter->GetMesh()->GetAnimInstance()->Montage_Play(AnimationToPlay);

    // If duration is zero or negative, finish the task immediately
    if (Duration <= 0)
    {
        UE_LOG(LogTemp, Warning, TEXT("Invalid duration for montage. Finishing task immediately."));
        CompletedPlaying = true;
        return EBTNodeResult::Succeeded;
    }

    // Adjust the duration based on the early offset, ensuring it's not too small or negative
    Duration -= FinishEarlyOffset;
    if (Duration <= 0)
    {
        Duration = 0.1f; // Ensure at least a small delay for the timer
    }

    // Set the timer to finish the task early
    GetWorld()->GetTimerManager().SetTimer(MontageHandle, this, &UBT_PlayBBMontage::FinishAnimationEarly, Duration, false);

    return EBTNodeResult::InProgress;
}

void UBT_PlayBBMontage::AnimationDonePlaying(FName NotifyName)
{
    if (!CompletedPlaying)
    {
        CompletedPlaying = true;
        FinishLatentTask(*TreeRef, EBTNodeResult::Succeeded);  // Mark task as completed
        UE_LOG(LogTemp, Warning, TEXT("Animation completed: %s"), *NotifyName.ToString());
    }
}

void UBT_PlayBBMontage::FinishAnimationEarly()
{
    if (MontageHandle.IsValid() && !CompletedPlaying)
    {
        CompletedPlaying = true;
        GetWorld()->GetTimerManager().ClearTimer(MontageHandle);
        MontageHandle.Invalidate();
        FinishLatentTask(*TreeRef, EBTNodeResult::Succeeded);  // Mark task as completed
        UE_LOG(LogTemp, Warning, TEXT("Finished early and task completed"));
    }
}

void UBT_PlayBBMontage::AnimationInterupted(FName NotifyName)
{
    // Ensure we only call this if the animation is actually interrupted (this might require a more precise check)
    if (!CompletedPlaying)
    {
        CompletedPlaying = true;
        FinishLatentTask(*TreeRef, EBTNodeResult::Succeeded);  // Mark task as completed
        UE_LOG(LogTemp, Warning, TEXT("Animation interrupted: %s"), *NotifyName.ToString());
    }
}
