// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/BTTaskAttaack.h"
#include "AIController.h"
#include <Kismet/KismetSystemLibrary.h>
#include "Engine/World.h"


EBTNodeResult::Type UBTTaskAttaack::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	NetEnemy1 = Cast<ANetEnemy>(OwnerComp.GetAIOwner()->GetPawn());
	if (NetEnemy1)
	{
		NetEnemy1->Attack();

		OwnerComp1 = &OwnerComp;

		//GetWorld()->GetTimerManager().SetTimer(AttackDelayHandle, this,
		//	&UBTTaskAttaack::AttackDelayFunction, 4.0f, false);

	}

	/*return EBTNodeResult::InProgress;*/
	return	EBTNodeResult::Succeeded;
}

void UBTTaskAttaack::AttackDelayFunction()
{
	FinishLatentTask(*OwnerComp1,EBTNodeResult::Succeeded);
}
