// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "EnemyBossRangeAttack.generated.h"

/**
 * 
 */
UCLASS()
class BOSS_API UEnemyBossRangeAttack : public UBTTaskNode
{
	GENERATED_BODY()
public:
	UEnemyBossRangeAttack();

	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector CanDoAttackKey; //CanDoRangedAttack

	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector LastAttackTimeKey; //LastRangedAttackTime

	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector TargetKey; // Target

protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

};
