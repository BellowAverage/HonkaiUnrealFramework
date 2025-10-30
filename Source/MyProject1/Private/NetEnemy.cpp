// Fill out your copyright notice in the Description page of Project Settings.


#include "NetEnemy.h"
#include "Blueprint/AIBlueprintHelperLibrary.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Net/UnrealNetwork.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "CaiYunCharacter.h"
#include "Components/DecalComponent.h"

// Sets default values
ANetEnemy::ANetEnemy()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	SkillWarnComponent1 = CreateDefaultSubobject<UDecalComponent>(TEXT("ISMySkillWarn"));
	SkillWarnComponent1->SetupAttachment(RootComponent);
}

// Called when the game starts or when spawned
void ANetEnemy::BeginPlay()
{
	Super::BeginPlay();
	SpawnNavActor();
	EnemyHealthNow = HP;
	SetDamageNum();
}

// Called every frame
void ANetEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void ANetEnemy::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}
//生成索敌范围
void ANetEnemy::SpawnNavActor()
{
	FActorSpawnParameters SpawnParams;

	SpawnParams.Instigator = this;

	SpawnActor1 = GetWorld()->SpawnActor<ANavBooxActor>(ANavBooxActor1, GetActorLocation(), GetActorRotation(), SpawnParams);
}
//设置黑板值
void ANetEnemy::SetBackValue()
{
	if (CaiYunCharacter1)
	{
		BlackboardComponent = UAIBlueprintHelperLibrary::GetBlackboard(this);
		if (BlackboardComponent)
		{
			BlackboardComponent->SetValueAsObject(FName("TargetCharacter"), CaiYunCharacter1);
		}
	}
}
void ANetEnemy::SetBackAttackValue()
{
	BlackboardComponent = UAIBlueprintHelperLibrary::GetBlackboard(this);
	if (BlackboardComponent)
	{
		BlackboardComponent->SetValueAsBool(FName("IsAttacking"), ISAttacking);
	}
}
//攻击事件
void ANetEnemy::Attack()
{
	if (!EnemyIsDead)
	{
		if (!ISAttacking)
		{
			EnemyCombo = UKismetMathLibrary::RandomIntegerInRange(1, 6);

			ISAttacking = true;//设置攻击状态

			SetBackAttackValue();

			GetWorldTimerManager().SetTimer(AttackDelayHandle, this,
				&ANetEnemy::AttackDelayedFunction, AttackingTime, false);//延迟恢复攻击状态

			ServerAttack();//调用服务器攻击

		}
	}
}

void ANetEnemy::AttackDelayedFunction()
{
	ISAttacking = false;

	ISInterrupt = true;//设置能否被打断

	SetBackAttackValue();

	GetWorldTimerManager().ClearTimer(AttackDelayHandle);


}

//服务器攻击
void ANetEnemy::ServerAttack_Implementation()
{
	//调用共计选择朝向玩家
	AttackTrun();

	//选定攻击动画
	AttackSelect();

	//延迟伤害事件
#pragma region Laten;
	FLatentActionInfo LatentInfo;
	LatentInfo.Linkage = 0;
	LatentInfo.UUID = 1;
	LatentInfo.ExecutionFunction = FName("CreatAttackBox");
	LatentInfo.CallbackTarget = this;
	UKismetSystemLibrary::Delay(GetWorld(), 1.5f, LatentInfo);
	/*AttackBox();*/
#pragma endregion


}
bool ANetEnemy::ServerAttack_Validate()
{
	return true;
}

//多播攻击
#pragma region PlayMontage;
void ANetEnemy::MultiPlayAttackMontage_Implementation()
{
	this->PlayAnimMontage(AttackMontage1);
}
bool ANetEnemy::MultiPlayAttackMontage_Validate()
{
	return true;
}

void ANetEnemy::MultiPlayAttackMontage2_Implementation()
{
	this->PlayAnimMontage(AttackMontage2);
}
bool ANetEnemy::MultiPlayAttackMontage2_Validate()
{
	return true;
}

void ANetEnemy::MultiPlayAttackMontage3_Implementation()
{
	this->PlayAnimMontage(AttackMontage3);
}
bool ANetEnemy::MultiPlayAttackMontage3_Validate()
{
	return true;
}
#pragma endregion

//生成攻击盒子事件
void ANetEnemy::CreatAttackBox()
{
	if (!AttackInterrupt)
	{
		FTransform SpawnTransform(GetActorRotation(), GetActorLocation() + GetActorForwardVector() * AttackingDistance);
		AEnemyHit* EnemyHitBox =
			GetWorld()->SpawnActorDeferred<AEnemyHit>(EnemyHitBox1, SpawnTransform, this, this);
		if (EnemyHitBox)
		{
			if (EnemyCombo == 1 || EnemyCombo == 2 || EnemyCombo == 3)
			{
				EnemyHitBox->Damage = ATK*AttackDamage1;
			}
			else if (EnemyCombo == 4 || EnemyCombo == 5)
			{
				EnemyHitBox->Damage = ATK*AttackDamage2;
			}
			else if (EnemyCombo == 6)
			{
				EnemyHitBox->Damage = ATK*AttackDamage3;
			}
			UGameplayStatics::FinishSpawningActor(EnemyHitBox, SpawnTransform);
		}
	}

	SkillWarnComponent1->SetVisibility(false, true);

	ISInterrupt = true;
	
}

//受到伤害事件
float ANetEnemy::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	if (DamageCauser->GetInstigatorController()->GetPawn() != this)//判断是否是自己发射出的伤害
	{
		if (!EnemyIsDead)//在造成伤害前判断是否死亡
		{
			TryNum(DamageAmount, DamageCauser);
			
//受到伤害播放动画蒙太奇和伤害扣血事件
#pragma region GetHitMontage
				AActor* Player = DamageCauser->GetInstigatorController()->GetPawn();
				FVector EnemyLocation = GetActorLocation();
				FVector PlayerLocation = Player->GetActorLocation();
				FVector RelativeLocation = PlayerLocation - EnemyLocation;

				float Radian = FMath::Atan2(RelativeLocation.Y, RelativeLocation.X);
				float RelativeAngle = FMath::RadiansToDegrees(Radian);
				RelativeAngle = FMath::FindDeltaAngleDegrees(RelativeAngle, GetActorRotation().Yaw);

				if (RelativeAngle > -45 && RelativeAngle <= 45)
				{
					UKismetSystemLibrary::PrintString(GetWorld(), TEXT("前"));
					EnemyHealthNow = EnemyHealthNow - 0.8f * DamageAmount;
					GetHitDamageNum = 0.8f * DamageAmount;

					if (ISInterrupt)//判断是否能够被打断攻击
					{
						AttackInterrupt = true;

						if (DamageAmount < SwitchHitMontageNum)
						{
							MultiPlayGetHitFrontMontage();
						}
						else
						{
							MultiHeavyPlayGetHitFrontMontage();
						}
					}
					else
					{
						AttackInterrupt = false;
					}

				}
				else if (RelativeAngle > 45 && RelativeAngle <= 135)
				{
					UKismetSystemLibrary::PrintString(GetWorld(), TEXT("左"));
					EnemyHealthNow = EnemyHealthNow - 0.9f * DamageAmount;
					GetHitDamageNum = 0.9f * DamageAmount;

					if (ISInterrupt)//判断是否能够被打断攻击
					{
						AttackInterrupt = true;

						if (DamageAmount < SwitchHitMontageNum)
						{
							MultiPlayGetHitLeftMontage();
						}
						else
						{
							MultiHeavyPlayGetHitLeftMontage();
						}
					}
					else
					{
						AttackInterrupt = false;
					}
				}
				else if (RelativeAngle < -45 && RelativeAngle >= -135)
				{
					UKismetSystemLibrary::PrintString(GetWorld(), TEXT("右"));
					EnemyHealthNow = EnemyHealthNow - 0.9f * DamageAmount;
					GetHitDamageNum = 0.9f * DamageAmount;

					if (ISInterrupt)//判断是否能够被打断攻击
					{
						AttackInterrupt = true;

						if (DamageAmount < SwitchHitMontageNum)
						{
							MultiPlayGetHitRightMontage();
						}
						else
						{
							MultiHeavyPlayGetHitRightMontage();
						}
					}
					else
					{
						AttackInterrupt = false;
					}
				}
				else
				{
					UKismetSystemLibrary::PrintString(GetWorld(), TEXT("后"));
					EnemyHealthNow = EnemyHealthNow - 1.5f * DamageAmount;
					GetHitDamageNum = 1.5f * DamageAmount;

					if (ISInterrupt)//判断是否能够被打断攻击
					{
						AttackInterrupt = true;

						if (DamageAmount < SwitchHitMontageNum)
						{
							MultiPlayGetHitBackMontage();
						}
						else
						{
							MultiHeavyPlayGetHitBackMontage();
						}
					}
					else
					{
						AttackInterrupt = false;
					}
				}



				
#pragma endregion
				//血量少于一定数值，攻击力翻倍
				if (EnemyHealthNow<HP*0.5f&&!ATKADD)
				{
					ATK = 2 * ATK;
					ATKADD = true;
					LowHealthEnHance();

					ISAttacking = true;//设置攻击状态

					ISInterrupt = false;//设置能否被打断

					AttackInterrupt = true;//不生成攻击盒子

					SetBackAttackValue();

					MultiLowHealth();

					GetWorldTimerManager().SetTimer(AttackDelayHandle, this,
						&ANetEnemy::AttackDelayedFunction, AttackingTime, false);//延迟恢复攻击状态

					SpawnFood();
				}


//播放死亡动画蒙太奇
#pragma region PlayDeadMontage
			UKismetSystemLibrary::PrintString(GetWorld(), FString::Printf(TEXT("%f"), EnemyHealthNow));
			if (EnemyHealthNow <= 0.0f)//在造成伤害后判断是否死亡
			{
				EnemyIsDead = true;

				DeadedBPUI();

				DeadedEnhance();

				OwnerComp1 = UAIBlueprintHelperLibrary::GetBlackboard(this);
				OwnerComp1 -> SetValueAsBool(FName("ISDead"), EnemyIsDead);

				int DeadMonNum = FMath::RandRange(1, 4);
				if (DeadMonNum == 1)
				{
					MultiDeadMontage1();
				}
				else if (DeadMonNum == 2)
				{
					MultiDeadMontage2();
				}
				else if (DeadMonNum == 3)
				{
					MultiDeadMontage3();
				}
				else if (DeadMonNum == 4)
				{
					MultiDeadMontage4();
				}
			}
#pragma endregion

			SetDamageNum();//设置伤害数字跳动，血条等事件，在蓝图里面写的

			Hatred(GetHitDamageNum,DamageCauser);//仇恨事件

			ADDEnergy(DamageCauser);//为人物增加能量

		} 

	}
	return DamageAmount;
}

//挑选攻击姿势
void ANetEnemy::AttackSelect()
{
	if (EnemyCombo == 1 || EnemyCombo == 2 || EnemyCombo == 3)
	{
		MultiPlayAttackMontage();
		ISInterrupt = true;
		AttackInterrupt = false;
	}
	else if (EnemyCombo == 4 || EnemyCombo == 5)
	{
		MultiPlayAttackMontage2();
		ISInterrupt = true;
		AttackInterrupt = false;
	}
	else if (EnemyCombo == 6)
	{
		MultiPlayAttackMontage3();
		ISInterrupt = false;
		AttackInterrupt = false;
		SkillWarnComponent1->SetVisibility(true, true);
	}
}

//攻击时朝向敌人
void ANetEnemy::AttackTrun()
{
	UBlackboardComponent* Blackbord =
	 UAIBlueprintHelperLibrary::GetBlackboard(this);

	AActor* TarActor  = Cast<AActor>(Blackbord->GetValueAsObject(TEXT("TargetCharacter")));

	FVector NLocation = GetActorLocation();
	FVector TLocation = TarActor->GetActorLocation();

	FRotator Find =
		UKismetMathLibrary::FindLookAtRotation(NLocation, TLocation);

	FRotator Value =
		FRotator(GetActorRotation().Pitch, Find.Yaw, GetActorRotation().Roll);

	SetActorRotation(Value);
}

//怪物仇恨
void ANetEnemy::Hatred(float DamageAmount, AActor* DamageCauser)
{
	AActor* InstigatorActor = DamageCauser->GetInstigator();
	if (InstigatorActor)
	{
		bool HasInstigator = DamageCauserTArray.Contains(InstigatorActor);
		if (HasInstigator)//被敌人攻击过的情况下
		{
			int Index = 0;
			for (auto& Element : DamageCauserTArray)
			{
				if (Element == InstigatorActor)
				{
					break;
				}
				Index++;
			}

			DamageAmountTArray[Index] = DamageAmountTArray[Index] + DamageAmount;

		}
		else//没有被该敌人攻击的情况下
		{
			DamageCauserTArray.Add(InstigatorActor);
			DamageAmountTArray.Add(DamageAmount);
		}

		//遍历数组，找到当前最高伤害的索引
		float MaxValue = 0;
		int MaxIndex = 0;
		int Index2 = 0;
		for (auto& Element : DamageAmountTArray)
		{	
			if (!(Cast<ACaiYunCharacter>(DamageCauserTArray[Index2])->ISDead))
			{
				if (MaxValue < Element)
				{
					MaxIndex = Index2;
					MaxValue = Element;
				}
			}
				Index2++;
		}

		//获取黑板
		UBlackboardComponent* Blackbord =
			UAIBlueprintHelperLibrary::GetBlackboard(this);

		//将值设置给2黑板
		Blackbord->SetValueAsObject(FName("TargetCharacter"), DamageCauserTArray[MaxIndex]);

	}



}

//为人物增加能量
void ANetEnemy::ADDEnergy(AActor* DamageCauser)
{
	APawn* DamageActor = DamageCauser->GetInstigatorController()->GetPawn();

	ACaiYunCharacter* CaiYunC1 = Cast<ACaiYunCharacter>(DamageActor);
	if (CaiYunC1)
	{
		CaiYunC1->EnergyValue(CaiYunC1, ADDEnergyValueNum);
	}

}

//创建食物道具
void ANetEnemy::SpawnFood()
{
	int FoodNum = FMath::RandRange(FoodMin, FoodMax);
	TArray<AHealthFood*>HealthFoodArray;
	TArray<AHealthFood*>EnergyFoodArray;
	for (int i=0; i < FoodNum;i++)
	{
		FTransform SpawnTransform(GetActorRotation(), GetActorLocation());
		//生成血量道具
		AHealthFood* HealthFood2 =
			GetWorld()->SpawnActorDeferred<AHealthFood>(HealthFood1, SpawnTransform, this, this);
		if (HealthFood2)
		{
			UGameplayStatics::FinishSpawningActor(HealthFood2, SpawnTransform);
			HealthFoodArray.Add(HealthFood2);
		}
		//生成能量道具
		AHealthFood* EnergyFood2 =
			GetWorld()->SpawnActorDeferred<AHealthFood>(EnergyFood1, SpawnTransform, this, this);
		if (EnergyFood2)
		{
			UGameplayStatics::FinishSpawningActor(EnergyFood2, SpawnTransform);
			EnergyFoodArray.Add(EnergyFood2);
		}
	}
	
} 

#pragma region GetHitMontage
//前
void ANetEnemy::MultiPlayGetHitFrontMontage_Implementation()
{
	this->PlayAnimMontage(GetHitMontageFront);
}
bool ANetEnemy::MultiPlayGetHitFrontMontage_Validate()
{
	return true;
}
//后
void ANetEnemy::MultiPlayGetHitBackMontage_Implementation()
{
	this->PlayAnimMontage(GetHitMontageBack);
}
bool ANetEnemy::MultiPlayGetHitBackMontage_Validate()
{
	return true;
}
//左
void ANetEnemy::MultiPlayGetHitLeftMontage_Implementation()
{
	this->PlayAnimMontage(GetHitMontageLeft);
}
bool ANetEnemy::MultiPlayGetHitLeftMontage_Validate()
{
	return true;
}
//右
void ANetEnemy::MultiPlayGetHitRightMontage_Implementation()
{
	this->PlayAnimMontage(GetHitMontageRight);
}
bool ANetEnemy::MultiPlayGetHitRightMontage_Validate()
{
	return true;
}

//重前
void ANetEnemy::MultiHeavyPlayGetHitFrontMontage_Implementation()
{
	this->PlayAnimMontage(HeavyGetHitMontageFront);
}
bool ANetEnemy::MultiHeavyPlayGetHitFrontMontage_Validate()
{
	return true;
}
//重后
void ANetEnemy::MultiHeavyPlayGetHitBackMontage_Implementation()
{
	this->PlayAnimMontage(HeavyGetHitMontageBack);
}
bool ANetEnemy::MultiHeavyPlayGetHitBackMontage_Validate()
{
	return true;
}
//重左
void ANetEnemy::MultiHeavyPlayGetHitLeftMontage_Implementation()
{
	this->PlayAnimMontage(HeavyGetHitMontageLeft);
}
bool ANetEnemy::MultiHeavyPlayGetHitLeftMontage_Validate()
{
	return true;
}
//重右
void ANetEnemy::MultiHeavyPlayGetHitRightMontage_Implementation()
{
	this->PlayAnimMontage(HeavyGetHitMontageRight);
}
bool ANetEnemy::MultiHeavyPlayGetHitRightMontage_Validate()
{
	return true;
}

//死亡动画1
void ANetEnemy::MultiDeadMontage1_Implementation()
{
	this->PlayAnimMontage(DeadMontage1);
}
bool ANetEnemy::MultiDeadMontage1_Validate()
{
	return true;
}
//死亡动画2
void ANetEnemy::MultiDeadMontage2_Implementation()
{
	this->PlayAnimMontage(DeadMontage2);
}
bool ANetEnemy::MultiDeadMontage2_Validate()
{
	return true;
}
//死亡动画3
void ANetEnemy::MultiDeadMontage3_Implementation()
{
	this->PlayAnimMontage(DeadMontage3);
}
bool ANetEnemy::MultiDeadMontage3_Validate()
{
	return true;
}
//死亡动画4
void ANetEnemy::MultiDeadMontage4_Implementation()
{
	this->PlayAnimMontage(DeadMontage4);
}
bool ANetEnemy::MultiDeadMontage4_Validate()
{
	return true;
}

void ANetEnemy::MultiLowHealth_Implementation()
{
	this->PlayAnimMontage(LowHealthMontage);
}
bool ANetEnemy::MultiLowHealth_Validate()
{
	return true;
}



#pragma endregion

#pragma region Net
//网络复制
void ANetEnemy::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	//是否进入状态
	DOREPLIFETIME_CONDITION(ANetEnemy, AttackIdle, COND_None);

	//攻击连招
	DOREPLIFETIME_CONDITION(ANetEnemy, EnemyCombo, COND_None);

	//生命值有关事件
	DOREPLIFETIME_CONDITION(ANetEnemy, HP, COND_None);
	DOREPLIFETIME_CONDITION(ANetEnemy, EnemyHealthNow, COND_None);
	DOREPLIFETIME_CONDITION(ANetEnemy, GetHitDamageNum, COND_None);

}
#pragma endregion

