// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTService.h"
#include "ChaseableTargetService.generated.h"

/**
 * 
 */
UCLASS()
class BOSS_API UChaseableTargetService : public UBTService
{
	GENERATED_BODY()

public:
    UChaseableTargetService();

    UPROPERTY(EditAnywhere, Category = "Blackboard")
    FBlackboardKeySelector AttackRangeKey; // AttackRange
    UPROPERTY(EditAnywhere, Category = "Blackboard")
    FBlackboardKeySelector RangedAttackRangeKey; // RangedAttackRange

    UPROPERTY(EditAnywhere, Category = "Blackboard")
    FBlackboardKeySelector CanDoRangedAttackKey; // CanDoRangedAttack

    UPROPERTY(EditAnywhere, Category = "Blackboard")
    FBlackboardKeySelector CanChaseKey; // CanChase

    UPROPERTY(EditAnywhere, Category = "Blackboard")
    FBlackboardKeySelector TargetKey; // Target


protected:

    virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;
};
