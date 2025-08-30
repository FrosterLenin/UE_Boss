// Fill out your copyright notice in the Description page of Project Settings.


#include "Tasks/ChaseableTargetService.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "EnemyBoss.h"
#include <BehaviorTree/BTTaskNode.h>

UChaseableTargetService::UChaseableTargetService()
{
    NodeName = "Fa fallire il chase se e' dentro l'attack range";
    bNotifyBecomeRelevant = true; // reset timer quando il servizio parte
    AttackRangeKey.AddFloatFilter(this, GET_MEMBER_NAME_CHECKED(UChaseableTargetService, AttackRangeKey)); // AttackRange
    RangedAttackRangeKey.AddFloatFilter(this, GET_MEMBER_NAME_CHECKED(UChaseableTargetService, RangedAttackRangeKey)); // RangedAttackRange
    CanChaseKey.AddBoolFilter(this, GET_MEMBER_NAME_CHECKED(UChaseableTargetService, CanChaseKey)); // CanChase
    TargetKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UChaseableTargetService, TargetKey), AActor::StaticClass()); // Target
    CanDoRangedAttackKey.AddBoolFilter(this, GET_MEMBER_NAME_CHECKED(UChaseableTargetService, CanDoRangedAttackKey)); // CanDoRangedAttack

}

void UChaseableTargetService::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
    AAIController* AIController = OwnerComp.GetAIOwner();
    if (!AIController) return;

    AEnemyBoss* Enemy = Cast<AEnemyBoss>(AIController->GetPawn());
    if (!Enemy) return;

    UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();
    if (!BB) return;

    AActor* Target = Cast<AActor>(BB->GetValueAsObject(TargetKey.SelectedKeyName));
    if (!Target) return;

    float AcceptableRange = BB->GetValueAsFloat(AttackRangeKey.SelectedKeyName);
    float AcceptableRangedRange = BB->GetValueAsFloat(RangedAttackRangeKey.SelectedKeyName);
    float CanDoRangedAttack= BB->GetValueAsBool(CanDoRangedAttackKey.SelectedKeyName);
    float Distance = FVector::Dist(Enemy->GetActorLocation(), Target->GetActorLocation());
    //BB->SetValueAsBool(CanChaseKey.SelectedKeyName, Distance > AcceptableRange || (!CanDoRangedAttack && Distance > AcceptableRangedRange));

    bool CanChase = true;
    if (Distance < AcceptableRange)
    {
        CanChase = false;
    }
    else if (Distance < AcceptableRangedRange && CanDoRangedAttack)
    {
        CanChase = false;
    }

    BB->SetValueAsBool(CanChaseKey.SelectedKeyName, CanChase);
}

