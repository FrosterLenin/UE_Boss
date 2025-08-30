// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTService.h"
#include "AttackCooldownService.generated.h"

/**
 * 
 */
UCLASS()
class BOSS_API UAttackCooldownService : public UBTService
{
	GENERATED_BODY()

 public:
    UAttackCooldownService();

    UPROPERTY(EditAnywhere, Category = "Cooldown")
    float CooldownTime = 5.0f; //default

    UPROPERTY(EditAnywhere, Category = "Blackboard")
    FBlackboardKeySelector CanDoAttackKey;
    UPROPERTY(EditAnywhere, Category = "Blackboard")
    FBlackboardKeySelector LastAttackTimeKey;

protected:
    virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;
};
