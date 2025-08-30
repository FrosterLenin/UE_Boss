// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "EnemyBossChase.generated.h"

/**
 * 
 */
UCLASS()
class BOSS_API UEnemyBossChase : public UBTTaskNode
{
	GENERATED_BODY()

public:
	UEnemyBossChase();
	UPROPERTY()
	float AcceptableRadius = 100.0f; // distanza accettabile

	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector CanChaseKey; // CanChase

	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector TargetKey; // Target


protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	virtual void TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;
};
