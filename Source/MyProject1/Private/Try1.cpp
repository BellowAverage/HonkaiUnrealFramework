// Fill out your copyright notice in the Description page of Project Settings.


#include "Try1.h"
#include "Components/BoxComponent.h"

// Sets default values
ATry1::ATry1()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	StaticMeshComponent->SetupAttachment(GetRootComponent());

	// 创建触发器盒组件并附加到根组件
	TriggerBoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBoxComponent"));	
	TriggerBoxComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	TriggerBoxComponent->SetupAttachment(StaticMeshComponent);


}

// Called when the game starts or when spawned
void ATry1::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ATry1::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

