// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "EnemyBossAttack.generated.h"

/**
 * 
 */
UCLASS()
class BOSS_API UEnemyBossAttack : public UBTTaskNode
{
	GENERATED_BODY()

public:
	UEnemyBossAttack();

	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector TargetKey; // Target

protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};
