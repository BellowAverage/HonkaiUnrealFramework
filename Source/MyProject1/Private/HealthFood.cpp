// Fill out your copyright notice in the Description page of Project Settings.


#include "HealthFood.h"
#include "Components/SphereComponent.h"
#include "CaiYunCharacter.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AHealthFood::AHealthFood()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	HealthFoodMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("HealthFoodMesh"));
	RootComponent = HealthFoodMesh;

	HealthFoodMesh2 = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("HealthFoodMesh2"));
	HealthFoodMesh2->SetupAttachment(RootComponent);

	CollisionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionSphere"));
	CollisionSphere->SetGenerateOverlapEvents(true);
	CollisionSphere->SetupAttachment(RootComponent);

}

// Called when the game starts or when spawned
void AHealthFood::BeginPlay()
{
	Super::BeginPlay();
	if (UKismetSystemLibrary::IsDedicatedServer(GetWorld()))
	{
		CollisionSphere->OnComponentBeginOverlap.AddDynamic(this, &AHealthFood::OnOverlapBegin);
	}
}

// Called every frame 
void AHealthFood::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (UKismetSystemLibrary::IsDedicatedServer(GetWorld()))
	{
		FoodRotato();
	}
}

void AHealthFood::FoodRotato()
{
	FRotator DeltaRotation(0.0f,FoodSpeed,0.0f);
	FHitResult SweepHitResult;
	this->K2_AddActorWorldRotation(DeltaRotation*GetWorld()->GetDeltaSeconds(),false, SweepHitResult,false);
}

void AHealthFood::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (ACaiYunCharacter* CaiYUnCharacter = Cast<ACaiYunCharacter>(OtherActor))
	{
		if (!CaiYUnCharacter->ISDead)
		{
			if (DoOnce)
			{
				DoOnce = false;
				if (ISHealth)
				{
					CaiYUnCharacter->HealthValue(CaiYUnCharacter, ADDHealthValue);
				}
				else
				{
					CaiYUnCharacter->EnergyValue(CaiYUnCharacter, ADDEnergyValue);
					CaiYUnCharacter->UIADDEnergy(ADDEnergyValue);
				}
				MultiADDEnergySound();
				Destroy();
			}
		}
	}
	
}

void AHealthFood::DoOverlap()
{
	//生成的sphere参数
	TArray<TEnumAsByte<EObjectTypeQuery> > ObjectTypes;
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECollisionChannel::ECC_Pawn));
	TArray<AActor*>OverlapActors;
	TArray<AActor*>IgnoreActors;
	IgnoreActors.Add(GetInstigator());

	//生成碰撞体
	UKismetSystemLibrary::SphereOverlapActors(GetWorld(), GetActorLocation(),
		SphereRadius, ObjectTypes, nullptr, IgnoreActors, OverlapActors);

	//遍历相关参数
	AActor* ClosestActor = nullptr;
	float ClosetDistance = MAX_FLT;

	//遍历重叠角色
	for (AActor* OverlapActor : OverlapActors)
	{
		FVector ActorLocation = OverlapActor->GetActorLocation();

		float Distance = FVector::Dist(GetActorLocation(), ActorLocation);

			if ((Distance < ClosetDistance) &&
				(OverlapActor->GetClass() != GetInstigator()->GetClass()))
			{
				ClosestActor = OverlapActor;
				ClosetDistance = Distance;
			}
		
	}

	if (ClosestActor)
	{
		FindPlayerEnd(ClosestActor);
	}
}

void AHealthFood::MultiADDEnergySound_Implementation()
{
	if (!UKismetSystemLibrary::IsDedicatedServer(GetWorld()))
	{
		if (Sound)
		{
			UGameplayStatics::PlaySoundAtLocation(GetWorld(), Sound,
				GetActorLocation(), GetActorRotation());
		}
	}
}
bool AHealthFood::MultiADDEnergySound_Validate()
{
	return true;
}

