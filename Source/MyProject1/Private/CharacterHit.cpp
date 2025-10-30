// Fill out your copyright notice in the Description page of Project Settings.


#include "CharacterHit.h"
#include "Components/BoxComponent.h"
#include "Kismet/GameplayStatics.h"
  

// Sets default values
ACharacterHit::ACharacterHit()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
	CollisionBox->SetGenerateOverlapEvents(true);
	
	RootComponent = CollisionBox;
}

// Called when the game starts or when spawned
void ACharacterHit::BeginPlay()
{
	Super::BeginPlay();
	CollisionBox->OnComponentBeginOverlap.AddDynamic(this, &ACharacterHit::OnOverlapBegin);

	//¿ªÊ¼ÑÓ³ÙÏú»Ù
	GetWorldTimerManager().SetTimer(DamageDelayHandle, this,
		&ACharacterHit::DamageDelayedFunction1, 0.3f, false);
}

// Called every frame
void ACharacterHit::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ACharacterHit::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	GetWorldTimerManager().ClearTimer(DamageDelayHandle);

	UGameplayStatics::ApplyDamage(OtherActor, Damage, nullptr, this, nullptr);

	GetWorldTimerManager().SetTimer(DamageDelayHandle, this,
		&ACharacterHit::DamageDelayedFunction1, 0.4f, false);
}

void ACharacterHit::DamageDelayedFunction1()
{
	Destroy();
	/*float CurrentTime = GetWorld()->GetTimerManager().GetTimerElapsed(DamageDelayHandle);
	FString DebugMessage = FString::Printf(TEXT("Current time: %f seconds"), CurrentTime);
	GEngine->AddOnScreenDebugMessage(5,1.f,FColor::Blue, DebugMessage);*/
}


