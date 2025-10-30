// Fill out your copyright notice in the Description page of Project Settings.


#include "HelpActor.h"
#include "CaiYunCharacter.h"
#include "Kismet/KismetSystemLibrary.h"

// Sets default values
AHelpActor::AHelpActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	SphereComponent1 = CreateDefaultSubobject<USphereComponent>(TEXT("Sphere"));
	SphereComponent1->SetGenerateOverlapEvents(true);
	SphereComponent1->SetSphereRadius(50.0f);

	RootComponent = SphereComponent1;


}

// Called when the game starts or when spawned
void AHelpActor::BeginPlay()
{
	Super::BeginPlay();
	SphereComponent1->OnComponentBeginOverlap.AddDynamic(this, &AHelpActor::OnOverlapBegin);
	SphereComponent1->OnComponentEndOverlap.AddDynamic(this, &AHelpActor::OnOverlapEnd);
}

// Called every frame
void AHelpActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
}

void AHelpActor::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	
		if (ACaiYunCharacter* Character = Cast<ACaiYunCharacter>(OtherActor))//判断是否是角色类
		{
			if (OtherActor != this->GetInstigator())//判断是否是自己的创造者
			{
				if (!Character->ISDead)//判断对象是否死亡
				{
					Num = Num + 1;
					if (Num <= 1)
					{
						if (UKismetSystemLibrary::IsDedicatedServer(this))//判断是否在专有服务器
						{
							GetWorldTimerManager().SetTimer(HelpDelayHandle, this,
								&AHelpActor::HelpDelayedFunction, 5.0f, false);
						}
						UIStart();
					}
				}
			}
		}
	
}

void AHelpActor::OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	
		if (ACaiYunCharacter* Character = Cast<ACaiYunCharacter>(OtherActor))//判断是否是角色类
		{
			if (OtherActor != this->GetInstigator())//判断是否是自己的创造者
			{
				if (!Character->ISDead)//判断对象是否死亡
				{
					if (Num > 0)//判断队友是否离开
					{
						Num = Num - 1;
					}

					if (Num < 1)//如果没有队友就停止复活
					{
						if (UKismetSystemLibrary::IsDedicatedServer(this))//判断是否在专有服务器
						{
							GetWorldTimerManager().ClearTimer(HelpDelayHandle);
						}
						UIEnd();
					}
				}
			}
		}
	
	
}

void AHelpActor::HelpDelayedFunction()
{
	ACaiYunCharacter* CaiYunCharacter = Cast<ACaiYunCharacter>(this->GetInstigator()->GetController()->GetPawn());
	if (CaiYunCharacter)
	{
		CaiYunCharacter->ServerHelp();
	}
}

