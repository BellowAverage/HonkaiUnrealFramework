// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyHit.h"
#include "Components/BoxComponent.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AEnemyHit::AEnemyHit()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
	CollisionBox->SetGenerateOverlapEvents(true);

	RootComponent = CollisionBox;
}

// Called when the game starts or when spawned
void AEnemyHit::BeginPlay()
{
	Super::BeginPlay();

	CollisionBox->OnComponentBeginOverlap.AddDynamic(this, &AEnemyHit::OnOverlapBegin);

	//¿ªÊ¼ÑÓ³ÙÏú»Ù
	GetWorldTimerManager().SetTimer(DamageDelayHandle, this,
		&AEnemyHit::DamageDelayedFunction1, 0.3f, false);
}

// Called every frame
void AEnemyHit::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AEnemyHit::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	UGameplayStatics::ApplyDamage(OtherActor, Damage, nullptr, this, nullptr);
}

void AEnemyHit::DamageDelayedFunction1()
{
	Destroy();
}


