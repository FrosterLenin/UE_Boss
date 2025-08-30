// Fill out your copyright notice in the Description page of Project Settings.


#include "Tasks/ClearTargetService.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "AIController.h"
#include "Perception/AIPerceptionComponent.h"
#include "GameFramework/Actor.h"
#include "Perception/AISenseConfig_Sight.h"

UClearTargetService::UClearTargetService()
{
    NodeName = "Rimuovi target se non lo vedi dopo TTL";
    bNotifyBecomeRelevant = true; // reset timer quando il servizio parte
}

void UClearTargetService::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
    Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

    UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();
    AAIController* AIController = OwnerComp.GetAIOwner();
    if (!BB || !AIController) return;

    AActor* Target = Cast<AActor>(BB->GetValueAsObject("Target"));
    if (!Target) 
    {
        TimeSinceLastSeen = 0.0f; 
        return;
    }

    APawn* Pawn = AIController->GetPawn();
    if (!Pawn) return;

    UAIPerceptionComponent* Perception = Pawn->FindComponentByClass<UAIPerceptionComponent>();
    if (!Perception) return;

    FActorPerceptionBlueprintInfo Info;
    Perception->GetActorsPerception(Target, Info);

    bool seen = false;
    for (const FAIStimulus& Stim : Info.LastSensedStimuli)
    {
        if (Stim.Type == UAISense::GetSenseID<UAISense_Sight>() && Stim.WasSuccessfullySensed()) 
        {
            seen = true; 
            break;
        } 
    }
    if (seen)
        TimeSinceLastSeen = 0.0f; // reseta il timer
    else
    {
        TimeSinceLastSeen += DeltaSeconds;
        if (TimeSinceLastSeen >= TTL)
        {
            BB->ClearValue("Target");
            TimeSinceLastSeen = 0.0f;
            UE_LOG(LogTemp, Warning, TEXT("Target perso"));
        }
    }
}