// Fill out your copyright notice in the Description page of Project Settings.


#include "Tasks/AttackCooldownService.h"
#include "BehaviorTree/BlackboardComponent.h"

UAttackCooldownService::UAttackCooldownService() 
{
    NodeName = "Cooldown tra un attacco e l'altro";
    bNotifyBecomeRelevant = true; // reset timer quando il servizio parte
    CanDoAttackKey.AddBoolFilter(this, GET_MEMBER_NAME_CHECKED(UAttackCooldownService, CanDoAttackKey)); // CanDoRangedAttack o qualche altro tipo che gli si mette
    LastAttackTimeKey.AddFloatFilter(this, GET_MEMBER_NAME_CHECKED(UAttackCooldownService, LastAttackTimeKey)); // LastRangedAttackTime o qualche altro tipo che gli si mette
}

void UAttackCooldownService::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
    UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();
    if (!BB) return;

    float LastAttack = BB->GetValueAsFloat(LastAttackTimeKey.SelectedKeyName);
    float CurrentTime = OwnerComp.GetWorld()->GetTimeSeconds();

    bool CanAttack = (CurrentTime - LastAttack) >= CooldownTime;
    BB->SetValueAsBool(CanDoAttackKey.SelectedKeyName, CanAttack);
}

