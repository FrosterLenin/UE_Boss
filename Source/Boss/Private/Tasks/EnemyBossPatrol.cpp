// Fill out your copyright notice in the Description page of Project Settings.


#include "Tasks/EnemyBossPatrol.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "AIController.h"
#include "NavigationSystem.h"
#include "Components/SplineComponent.h"

UEnemyBossPatrol::UEnemyBossPatrol()
{
    NodeName = "Pattuglia sulla spline";
}

EBTNodeResult::Type UEnemyBossPatrol::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();
    USplineComponent* spline = Cast<USplineComponent>(BB->GetValueAsObject("PatrolSpline"));
    if (!spline) return EBTNodeResult::Failed;

    static int index = 0; // static cosi' la salva per sempre 
    FVector point = spline->GetLocationAtSplinePoint(index, ESplineCoordinateSpace::World);
    BB->SetValueAsVector("NextLocation", point);

    index = (index + 1) % spline->GetNumberOfSplinePoints();

    return EBTNodeResult::Succeeded;
}