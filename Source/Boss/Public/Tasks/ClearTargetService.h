// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTService.h"
#include "ClearTargetService.generated.h"

/**
 * 
 */
UCLASS()
class BOSS_API UClearTargetService : public UBTService
{
	GENERATED_BODY()

public:
    UClearTargetService();

protected:
    UPROPERTY(EditAnywhere, Category = "AI")
    float TTL = 2.0f;

    virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

private:
    float TimeSinceLastSeen = 0.0f;
};
