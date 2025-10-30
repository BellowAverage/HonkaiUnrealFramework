// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Weapon.h"
#include "Engine/Engine.h"
#include "Liya.h"
#include "SkillJudgment.h"


int  AEnemy::a = 0;

// Sets default values
AEnemy::AEnemy()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
	CollisionBox->SetupAttachment(RootComponent);
	CollisionBox->SetGenerateOverlapEvents(true);

	CollisionBox2 = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox2"));
	CollisionBox2->SetupAttachment(RootComponent);
	CollisionBox2->SetGenerateOverlapEvents(true);

}

// Called when the game starts or when spawned
void AEnemy::BeginPlay()
{
	Super::BeginPlay();
	
	CollisionBox->OnComponentBeginOverlap.AddDynamic(this, &AEnemy::OnOverlapBegin);

	CollisionBox2->OnComponentBeginOverlap.AddDynamic(this, &AEnemy::OnOverlapBegin2);

	CollisionBox2->OnComponentEndOverlap.AddDynamic(this, &AEnemy::OnOverlapEnd2);

	AEnemy::a = 0;

}

// Called every frame
void AEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	a2 = a;

	if (Blood <= 0 && !Deaded)
	{
		Dead();
		Deaded = true;
	}
	if (Attack1&&Attack2)
	{
		AnimInstance = GetMesh()->GetAnimInstance();
		AnimInstance->Montage_Play(AttackMontage);
		Attack2 = false;
		GetWorldTimerManager().SetTimer(AttackDelayHandle, this, &AEnemy::AttackDelayedFunction, 3.f, false);
	}
	

}

// Called to bind functionality to input
void AEnemy::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
}

void AEnemy::Dead()
{
	AnimInstance = GetMesh()->GetAnimInstance();
	AnimInstance->Montage_Play(DeadMontage);
	GetWorldTimerManager().SetTimer(DeadDelayHandle, this, &AEnemy::DeadDelayedFunction, 0.8f, false);
}

void AEnemy::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AWeapon* WeaponActor = Cast<AWeapon>(OtherActor);
	ASkillJudgment* SkillJudgmentActor = Cast<ASkillJudgment>(OtherActor);
	if (WeaponActor!=nullptr&& Blood>0&&Attacked==false)   
	{
		if (ALiya::SkillValue < 150)
		{
			ALiya::SkillValue = ALiya::SkillValue + 10;
		}
		
		AnimInstance = GetMesh()->GetAnimInstance();
		AnimInstance->Montage_Play(BeAttackMontage);
		Attacked = true;
		a = a + 1;
		Blood = Blood - Damage;
		FString BloodString = FString::Printf(TEXT("%d"), Blood);
		FString a1 = FString::Printf(TEXT("%d"), a);
		/*GEngine->AddOnScreenDebugMessage(2, 1.f, FColor::Yellow, BloodString);
		GEngine->AddOnScreenDebugMessage(4, 1.f, FColor::Yellow, a1);*/
		/*GetWorldTimerManager().SetTimer(DelayHandle, this, &AEnemy::DelayedFunction, 1.f, false);*/
	}
	else if (SkillJudgmentActor != nullptr && Blood > 0 && Skilled == false)
	{
		AnimInstance = GetMesh()->GetAnimInstance();
		AnimInstance->Montage_Play(BeAttackMontage);
		Skilled = true;
		Blood = Blood - 8*Damage;
		FString a1 = FString::Printf(TEXT("%d"), Blood);
		/*GEngine->AddOnScreenDebugMessage(2, 1.f, FColor::Yellow, a1);*/
	}
	else if(Blood==0)
	{
		/*GEngine->AddOnScreenDebugMessage(3, 1.f, FColor::Red, TEXT("Dead"));*/
	}

}

void AEnemy::OnOverlapBegin2(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	ALiya* LiyaActor = Cast<ALiya>(OtherActor);
	if (LiyaActor != nullptr)
	{
		
		Attack1 = true;	
	}
	
}

void AEnemy::OnOverlapEnd2(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	ALiya* LiyaActor = Cast<ALiya>(OtherActor);
	if (LiyaActor != nullptr)
	{
		Attack1 = false;
	}
}

void AEnemy::AttackDelayedFunction()
{
	Attack2 = true;
}



void AEnemy::DeadDelayedFunction()
{
	Destroy();
}


