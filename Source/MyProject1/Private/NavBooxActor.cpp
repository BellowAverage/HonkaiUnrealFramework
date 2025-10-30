// Fill out your copyright notice in the Description page of Project Settings.


#include "NavBooxActor.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "Engine/Engine.h"
#include "CaiYunCharacter.h"
#include "NetEnemy.h"


// Sets default values
ANavBooxActor::ANavBooxActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
	CollisionBox->SetGenerateOverlapEvents(true);
	SetRootComponent(CollisionBox);

}

// Called when the game starts or when spawned
void ANavBooxActor::BeginPlay()
{
	Super::BeginPlay();
	CollisionBox->OnComponentBeginOverlap.AddDynamic(this, &ANavBooxActor::OnOverlapBegin);
	CollisionBox->OnComponentEndOverlap.AddDynamic(this, &ANavBooxActor::OnOverlapEnd);
}

// Called every frame
void ANavBooxActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

//玩家进入事件
void ANavBooxActor::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
		ACaiYunCharacter* Character = Cast<ACaiYunCharacter>(OtherActor);
		if (Character)
		{
			if (!HasCharacter)
			{
				HasCharacter = true;
				ANetEnemy* NetEnemyCharacter = Cast<ANetEnemy>(GetInstigator());
				NetEnemyCharacter->CaiYunCharacter1 = Character;//赋值
				NetEnemyCharacter->SetBackValue();//执行设置黑板值事件
				NetEnemyCharacter->AttackIdle = true;//把攻击状态设为true
			}
			
			Enternumber = Enternumber + 1;//人数计数
		}
}

//玩家走出范围事件
void ANavBooxActor::OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	ACaiYunCharacter* Character = Cast<ACaiYunCharacter>(OtherActor);
	if (Character && Enternumber>1)
	{
		Enternumber = Enternumber - 1;
	}
	else if ( Character && Enternumber == 1)
	{
		HasCharacter = false;
		Enternumber = Enternumber - 1;
		ANetEnemy* NetEnemyCharacter = Cast<ANetEnemy>(GetInstigator());
		NetEnemyCharacter->AttackIdle = false;//把攻击状态设为false
	}

}


