// Fill out your copyright notice in the Description page of Project Settings.


#include "SkillEnemy.h"
#include "Components/BoxComponent.h"

// Sets default values
ASkillEnemy::ASkillEnemy()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;


	CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
	CollisionBox->SetupAttachment(RootComponent);
	CollisionBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

// Called when the game starts or when spawned
void ASkillEnemy::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ASkillEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ASkillEnemy::SEOn()
{
	CollisionBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
}

void ASkillEnemy::SEOff()
{
	CollisionBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

