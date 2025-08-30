// Fill out your copyright notice in the Description page of Project Settings.


#include "Tasks/EnemyBossAttack.h"
#include "EnemyBoss.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "AIController.h"

UEnemyBossAttack::UEnemyBossAttack()
{
    NodeName = "Atacco meele";
    TargetKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UEnemyBossAttack, TargetKey), AActor::StaticClass()); // Target
}

// succeed se e' dentro il range di attacco
EBTNodeResult::Type UEnemyBossAttack::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    AAIController* AICon = OwnerComp.GetAIOwner();
    if (!AICon) return EBTNodeResult::Failed;
    AEnemyBoss* Enemy = Cast<AEnemyBoss>(AICon->GetPawn());
    if (!Enemy) return EBTNodeResult::Failed;

    UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();

    AActor* target = Cast<AActor>(BB->GetValueAsObject(TargetKey.SelectedKeyName));
    if (!target) return EBTNodeResult::Failed;

    Enemy->Attack();
    return EBTNodeResult::Succeeded;

    //float distance = FVector::Dist(Enemy->GetActorLocation(), target->GetActorLocation());

    // AGGIUNTO DECORATOR PER CONTROLLO RANGE
    /* if (distance <= Enemy->GetAttackRange())
    {
        Enemy->Attack();
        return EBTNodeResult::Succeeded;
    }

    return EBTNodeResult::Failed; */
}