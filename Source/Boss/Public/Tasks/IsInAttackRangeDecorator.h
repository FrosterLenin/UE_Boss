// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTDecorator.h"
#include "IsInAttackRangeDecorator.generated.h"

/**
 * 
 */
UCLASS()
class BOSS_API UIsInAttackRangeDecorator : public UBTDecorator
{
	GENERATED_BODY()

public:
	UIsInAttackRangeDecorator();
	
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector AttackRangeKey; // AttackRange

	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector TargetKey; // Target


protected:
	virtual bool CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const override;
	
};
