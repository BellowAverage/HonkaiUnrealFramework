// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "AIController1.generated.h"


/**
 * 
 */
class UAISenseConfig_Sight;

UCLASS()
class MYPROJECT1_API AAIController1 : public AAIController
{
	GENERATED_BODY()
	

public:
	AAIController1();

	virtual void Tick(float DeltaTime) override;

	UAISenseConfig_Sight* Sight;

	AActor* Actor2;

protected:

	virtual void BeginPlay() override;

	UFUNCTION()
		void LookPlayerUpdata(AActor* Actor,FAIStimulus Stimulus);

private:

};
