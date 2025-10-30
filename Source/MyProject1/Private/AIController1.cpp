// Fill out your copyright notice in the Description page of Project Settings.


#include "AIController1.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Liya.h"

AAIController1::AAIController1()
{
		PerceptionComponent = CreateDefaultSubobject<UAIPerceptionComponent>("Perception");
		Sight = CreateDefaultSubobject<UAISenseConfig_Sight>("Sight");

		Sight->DetectionByAffiliation.bDetectNeutrals = true;

		PerceptionComponent->ConfigureSense(*Sight);
}

void AAIController1::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	MoveToActor(Actor2);
}

void AAIController1::BeginPlay()
{
	Super::BeginPlay();

	PerceptionComponent->OnTargetPerceptionUpdated.AddDynamic(this, &AAIController1::LookPlayerUpdata);
}

void AAIController1::LookPlayerUpdata(AActor* Actor, FAIStimulus Stimulus)
{
	ALiya* LiyaActor = Cast<ALiya>(Actor);
	if (LiyaActor != nullptr)
	{
		Actor2 = LiyaActor;
	}
}
