// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "EnemyBossAIController.generated.h"

/**
 * 
 */
UCLASS()
class BOSS_API AEnemyBossAIController : public AAIController
{
	GENERATED_BODY()

public:
	AEnemyBossAIController();

	virtual void OnPossess(APawn* InPawn) override;

protected:
	UPROPERTY(EditAnywhere, Category = "AI")
	class UBehaviorTreeComponent* BehaviorTreeAsset;

	UPROPERTY(EditAnywhere, Category = "AI")
	class UBlackboardComponent* BlackboardAsset;
	
};
