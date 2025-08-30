// Fill out your copyright notice in the Description page of Project Settings.


#include "Tasks/IsInAttackRangeDecorator.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "EnemyBoss.h"

UIsInAttackRangeDecorator::UIsInAttackRangeDecorator()
{
    NodeName = "E' nel range di attacco designato";
    AttackRangeKey.AddFloatFilter(this, GET_MEMBER_NAME_CHECKED(UIsInAttackRangeDecorator, AttackRangeKey)); // AttackRange
    TargetKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UIsInAttackRangeDecorator, TargetKey), AActor::StaticClass()); // Target
}

bool UIsInAttackRangeDecorator::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
    AAIController* AIController = OwnerComp.GetAIOwner();
    if (!AIController) return false;

    AEnemyBoss* Enemy = Cast<AEnemyBoss>(AIController->GetPawn());
    if (!Enemy) return false;

    UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();
    if (!BB) return false;

    AActor* Target = Cast<AActor>(BB->GetValueAsObject(TargetKey.SelectedKeyName));
    if (!Target) return false;

    float AcceptableMeeleRange = BB->GetValueAsFloat(AttackRangeKey.SelectedKeyName);
    float Distance = FVector::Dist(Enemy->GetActorLocation(), Target->GetActorLocation());
    return Distance <= AcceptableMeeleRange;
}