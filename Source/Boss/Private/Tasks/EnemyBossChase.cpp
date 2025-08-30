// Fill out your copyright notice in the Description page of Project Settings.


#include "Tasks/EnemyBossChase.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "AIController.h"
#include "GameFramework/Actor.h"


UEnemyBossChase::UEnemyBossChase()
{
    NodeName = "Rincorre il nemico (target)";
    bNotifyTick = true;
    TargetKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UEnemyBossChase, TargetKey), AActor::StaticClass()); // Target
    CanChaseKey.AddBoolFilter(this, GET_MEMBER_NAME_CHECKED(UEnemyBossChase, CanChaseKey)); // CanChase

}

EBTNodeResult::Type UEnemyBossChase::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    return EBTNodeResult::InProgress;
}
// HO VISTO SERVE IMPLEMENTARE QUESTA FUNZIONE PERCHE CONTINUI A SEGUIRE IL TARGET E NON SI BLOCCHI
void UEnemyBossChase::TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
    Super::TickTask(OwnerComp, NodeMemory, DeltaSeconds);

    AAIController* AIController = OwnerComp.GetAIOwner();
    UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();
    if (!AIController || !BB) return;

    if (!BB->GetValueAsBool(CanChaseKey.SelectedKeyName)) 
    {
        AIController->StopMovement();
        FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
        return;
    }

    // SE se lo perde non lo segue piu e fallisce
    AActor* Target = Cast<AActor>(BB->GetValueAsObject(TargetKey.SelectedKeyName));
    APawn* Pawn = AIController->GetPawn();
    if (!Target || !Pawn)
    {
        AIController->StopMovement();
        FinishLatentTask(OwnerComp, EBTNodeResult::Failed); // Siccome il servizio ad un certo punto lo toglie allora non lo segue piu 
        return;
    }
    // chiamo il task moveTo di default
    AIController->MoveToActor(Target, AcceptableRadius);
}