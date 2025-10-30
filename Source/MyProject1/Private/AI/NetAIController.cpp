// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/NetAIController.h"

ANetAIController::ANetAIController(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	
}

void ANetAIController::BeginPlay()
{
	Super::BeginPlay();

	RunBehaviorTree(BTAsset);

	UseBlackboard(BlackboardAsset, BlackboardComponent);
}


