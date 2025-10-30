// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "NetAIController.generated.h"

/**
 * 
 */
UCLASS()
class MYPROJECT1_API ANetAIController : public AAIController
{
	GENERATED_BODY()

public:
	ANetAIController(const FObjectInitializer& ObjectInitializer);
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:

	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = BT)
	UBehaviorTree* BTAsset;

	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = BT)
	UBlackboardData* BlackboardAsset;

	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = BT)
	UBlackboardComponent* BlackboardComponent;


};
