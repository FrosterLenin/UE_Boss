// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "EnemyBossPatrol.generated.h"

/**
 * 
 */
UCLASS()
class BOSS_API UEnemyBossPatrol : public UBTTaskNode
{
	GENERATED_BODY()
public:
	UEnemyBossPatrol();

protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};
