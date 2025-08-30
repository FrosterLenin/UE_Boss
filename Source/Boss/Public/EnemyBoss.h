// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"

//#include "Components/SplineComponent.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Perception/AISenseConfig_Hearing.h"
#include "BehaviorTree/BehaviorTree.h"

#include "EnemyBoss.generated.h"

UCLASS()
class BOSS_API AEnemyBoss : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AEnemyBoss();
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AttackRange = 200.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float RangedAttackRange = 400.0f;
	UPROPERTY(EditAnywhere, Category = "AI")
	UBehaviorTree* BehaviorTreeAsset;
	UPROPERTY(EditAnywhere, Category = "AI")
	AActor* PatrolRoute;


	UFUNCTION()
	FORCEINLINE float GetAttackRange() const { return AttackRange; }
	UFUNCTION()
	FORCEINLINE float GetRangedAttackRange() const { return RangedAttackRange; }
	UFUNCTION()
	FORCEINLINE AActor* GetPatrolRoute() const { return PatrolRoute; }
	UFUNCTION()
	void Attack();
	UFUNCTION()
	void RangedAttack();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, Category = "AI")
	UAIPerceptionComponent* Perception;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	UAISenseConfig_Sight* SightConfig;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	UAISenseConfig_Hearing* HearingConfig;

	UFUNCTION()
	virtual void OnPerceptionUpdate(const TArray<AActor*>& UpdatedActors);

private:
	UFUNCTION()
	void SetupAISensing();
	UFUNCTION()
	void ReactToStimuli(AActor* StimulusInstigator, FAIStimulus Stimulus);
	UFUNCTION()
	bool IsEnemy(AActor* SelfActor, AActor* OtherActor);

};
