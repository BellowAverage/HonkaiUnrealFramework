// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "NetEnemy.h"
#include "BTTaskAttaack.generated.h"

/**
 * 
 */
UCLASS()
class MYPROJECT1_API UBTTaskAttaack : public UBTTaskNode
{
	GENERATED_BODY()

public:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory);

	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Pawn)
	ANetEnemy* NetEnemy1;

	//¹¥»÷¼ÆÊ±Æ÷
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Montage)
	FTimerHandle AttackDelayHandle;

	//¹¥»÷ÑÓ³ÙÊÂ¼þ
	UFUNCTION(BlueprintCallable)
	void AttackDelayFunction();

	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Montage)
	UBehaviorTreeComponent* OwnerComp1;

};
