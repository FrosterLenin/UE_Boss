// Fill out your copyright notice in the Description page of Project Settings.


#include "Tasks/EnemyBossRangeAttack.h"
#include "EnemyBoss.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "AIController.h"


UEnemyBossRangeAttack::UEnemyBossRangeAttack()
{
    NodeName = "Atacco ranged";
    CanDoAttackKey.AddBoolFilter(this, GET_MEMBER_NAME_CHECKED(UEnemyBossRangeAttack, CanDoAttackKey)); // CanDoRangedAttack o qualche altro tipo che gli si mette
    LastAttackTimeKey.AddFloatFilter(this, GET_MEMBER_NAME_CHECKED(UEnemyBossRangeAttack, LastAttackTimeKey)); // LastRangedAttackTime o qualche altro tipo che gli si mette
    TargetKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UEnemyBossRangeAttack, TargetKey), AActor::StaticClass()); // Target
}

// succeed se e' dentro il range di attacco
EBTNodeResult::Type UEnemyBossRangeAttack::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    AAIController* AICon = OwnerComp.GetAIOwner();
    if (!AICon) return EBTNodeResult::Failed;
    AEnemyBoss* Enemy = Cast<AEnemyBoss>(AICon->GetPawn());
    if (!Enemy) return EBTNodeResult::Failed;

    UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();

    AActor* target = Cast<AActor>(BB->GetValueAsObject(TargetKey.SelectedKeyName));
    if (!target) return EBTNodeResult::Failed;

    Enemy->RangedAttack();
    BB->SetValueAsFloat(LastAttackTimeKey.SelectedKeyName, OwnerComp.GetWorld()->GetTimeSeconds());
    BB->SetValueAsBool(CanDoAttackKey.SelectedKeyName, false);

    return EBTNodeResult::Succeeded;
}