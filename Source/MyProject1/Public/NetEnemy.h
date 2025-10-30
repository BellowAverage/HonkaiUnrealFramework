// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "NavBooxActor.h"
#include "CaiYunCharacter.h"
#include "EnemyHit.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Components/WidgetComponent.h"
#include "HealthFood.h"
#include "NetEnemy.generated.h"

UCLASS()
class MYPROJECT1_API ANetEnemy : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ANetEnemy();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	//网络复制
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
#pragma region Nav;
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Box)
	TSubclassOf<ANavBooxActor>ANavBooxActor1;

	//生成索敌范围
	UFUNCTION(BlueprintCallable)
	void SpawnNavActor();

	//生成索敌范围
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Box)
	ANavBooxActor* SpawnActor1;

	//被锁定的actor，在索敌范围里面赋值
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Box)
	ACaiYunCharacter* CaiYunCharacter1;
#pragma endregion

#pragma region BlackBord;
	UFUNCTION(BlueprintCallable)
	void SetBackValue();

	UFUNCTION(BlueprintCallable)
	void SetBackAttackValue();

	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = BT)
	UBlackboardComponent* BlackboardComponent;
#pragma endregion

#pragma region Attack;
	UFUNCTION(BlueprintCallable)
	void Attack();

	//widget技能范围
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Pawn)
	class UDecalComponent* SkillWarnComponent1;

	//是否处于攻击状态
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Pawn)
	bool ISAttacking = false;

	//怪物攻击持续时间
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Pawn)
	float AttackingTime = 2.0f;

	//怪物攻击距离
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Pawn)
	float AttackingDistance = 140.0f;

	//怪物攻击伤害
#pragma region AttackDamage
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Montage)
	float AttackDamage1 = 2.0f;
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Montage)
	float AttackDamage2 = 4.0f;
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Montage)
	float AttackDamage3 = 6.0f;

#pragma endregion

	//攻击计时器
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Montage)
	FTimerHandle AttackDelayHandle;
	
	//翻滚延迟事件
	UFUNCTION(BlueprintCallable)
	void AttackDelayedFunction();

	//攻击动画蒙太奇
#pragma region Montage
	//攻击动作1
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Montage)
	UAnimMontage* AttackMontage1;
	//攻击动作2
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Montage)
	UAnimMontage* AttackMontage2;
	//攻击动作3
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Montage)
	UAnimMontage* AttackMontage3;
#pragma endregion

	//是否进入攻击状态
	UPROPERTY(Replicated, BlueprintReadWrite, EditAnyWhere, Category = Attack)
	bool AttackIdle = false;

	//攻击连招阶段
	UPROPERTY(Replicated, BlueprintReadWrite, EditAnyWhere, Category = Attack)
	int EnemyCombo = 1;

	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Attack)
	TSubclassOf<AEnemyHit>EnemyHitBox1;


	//服务器攻击事件
	UFUNCTION(Server, Reliable, WithValidation)
	void ServerAttack();
	void ServerAttack_Implementation();
	bool ServerAttack_Validate();

	//多播动画蒙太奇
#pragma region MultiPlayAttackMontage
	//多播播放攻击动画
	UFUNCTION(NetMulticast, Reliable, WithValidation)
	void MultiPlayAttackMontage();
	void MultiPlayAttackMontage_Implementation();
	bool MultiPlayAttackMontage_Validate();

	//多播播放攻击动画
	UFUNCTION(NetMulticast, Reliable, WithValidation)
	void MultiPlayAttackMontage2();
	void MultiPlayAttackMontage2_Implementation();
	bool MultiPlayAttackMontage2_Validate();

	//多播播放攻击动画
	UFUNCTION(NetMulticast, Reliable, WithValidation)
	void MultiPlayAttackMontage3();
	void MultiPlayAttackMontage3_Implementation();
	bool MultiPlayAttackMontage3_Validate();
#pragma endregion

	//生成伤害事件
	UFUNCTION(BlueprintCallable)
	void CreatAttackBox();

	//接受伤害事件
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser);

	//选择攻击姿势
	UFUNCTION(BlueprintCallable)
	void AttackSelect();

	//攻击索敌旋转
	UFUNCTION(BlueprintCallable)
	void AttackTrun();

#pragma endregion

#pragma region GetHit;

#pragma region GetHitMontage
	//受击动作
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Montage)
	UAnimMontage* GetHitMontageFront;
	//受击动作
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Montage)
	UAnimMontage* GetHitMontageBack;
	//受击动作
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Montage)
	UAnimMontage* GetHitMontageLeft;
	//受击动作
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Montage)
	UAnimMontage* GetHitMontageRight;

	//受击动作
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Montage)
	UAnimMontage* HeavyGetHitMontageFront;
	//受击动作
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Montage)
	UAnimMontage* HeavyGetHitMontageBack;
	//受击动作
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Montage)
	UAnimMontage* HeavyGetHitMontageLeft;
	//受击动作
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Montage)
	UAnimMontage* HeavyGetHitMontageRight;
	//死亡动作1
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Montage)
	UAnimMontage* DeadMontage1;
	//死亡动作2
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Montage)
	UAnimMontage* DeadMontage2;
	//死亡动作3
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Montage)
	UAnimMontage* DeadMontage3;
	//死亡动作4
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Montage)
	UAnimMontage* DeadMontage4;
	//曝气动作
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Montage)
	UAnimMontage* LowHealthMontage;

	//多播播放受击动画
	UFUNCTION(NetMulticast, Reliable, WithValidation)
	void MultiPlayGetHitFrontMontage();
	void MultiPlayGetHitFrontMontage_Implementation();
	bool MultiPlayGetHitFrontMontage_Validate();
	//多播播放受击动画
	UFUNCTION(NetMulticast, Reliable, WithValidation)
	void MultiPlayGetHitBackMontage();
	void MultiPlayGetHitBackMontage_Implementation();
	bool MultiPlayGetHitBackMontage_Validate();
	//多播播放受击动画
	UFUNCTION(NetMulticast, Reliable, WithValidation)
	void MultiPlayGetHitLeftMontage();
	void MultiPlayGetHitLeftMontage_Implementation();
	bool MultiPlayGetHitLeftMontage_Validate();
	//多播播放受击动画
	UFUNCTION(NetMulticast, Reliable, WithValidation)
	void MultiPlayGetHitRightMontage();
	void MultiPlayGetHitRightMontage_Implementation();
	bool MultiPlayGetHitRightMontage_Validate();

	//多播播放受击动画
	UFUNCTION(NetMulticast, Reliable, WithValidation)
	void MultiHeavyPlayGetHitFrontMontage();
	void MultiHeavyPlayGetHitFrontMontage_Implementation();
	bool MultiHeavyPlayGetHitFrontMontage_Validate();
	//多播播放受击动画
	UFUNCTION(NetMulticast, Reliable, WithValidation)
	void MultiHeavyPlayGetHitBackMontage();
	void MultiHeavyPlayGetHitBackMontage_Implementation();
	bool MultiHeavyPlayGetHitBackMontage_Validate();
	//多播播放受击动画
	UFUNCTION(NetMulticast, Reliable, WithValidation)
	void MultiHeavyPlayGetHitLeftMontage();
	void MultiHeavyPlayGetHitLeftMontage_Implementation();
	bool MultiHeavyPlayGetHitLeftMontage_Validate();
	//多播播放受击动画
	UFUNCTION(NetMulticast, Reliable, WithValidation)
	void MultiHeavyPlayGetHitRightMontage();
	void MultiHeavyPlayGetHitRightMontage_Implementation();
	bool MultiHeavyPlayGetHitRightMontage_Validate();

	//多播播放死亡动画
	UFUNCTION(NetMulticast, Reliable, WithValidation)
	void MultiDeadMontage1();
	void MultiDeadMontage1_Implementation();
	bool MultiDeadMontage1_Validate();
	//多播播放死亡动画
	UFUNCTION(NetMulticast, Reliable, WithValidation)
	void MultiDeadMontage2();
	void MultiDeadMontage2_Implementation();
	bool MultiDeadMontage2_Validate();
	//多播播放死亡动画
	UFUNCTION(NetMulticast, Reliable, WithValidation)
	void MultiDeadMontage3();
	void MultiDeadMontage3_Implementation();
	bool MultiDeadMontage3_Validate();
	//多播播放死亡动画
	UFUNCTION(NetMulticast, Reliable, WithValidation)
	void MultiDeadMontage4();
	void MultiDeadMontage4_Implementation();
	bool MultiDeadMontage4_Validate();
	//多播血量降低曝气动画
	UFUNCTION(NetMulticast, Reliable, WithValidation)
	void MultiLowHealth();
	void MultiLowHealth_Implementation();
	bool MultiLowHealth_Validate();
#pragma endregion
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = Attack)
	void TryNum(float DamageAmount, AActor* DamageCauser);

	//怪物收到攻击播放动画蒙太奇的判断依据
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = GetHit)
	float SwitchHitMontageNum = 20.0f;

	UPROPERTY(Replicated, BlueprintReadWrite, EditAnyWhere, Category = GetHit)
	float EnemyHealthNow = 1000.0f;

	//当前被攻击的伤害数值
	UPROPERTY(Replicated, BlueprintReadWrite, EditAnyWhere, Category = GetHit)
	float GetHitDamageNum = 0;


	//怪物是否死亡
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = GetHit)
	bool EnemyIsDead = false;

	//怪物黑板
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Montage)
	UBlackboardComponent* OwnerComp1;

	//怪物是否能够被打断攻击
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = GetHit)
	bool ISInterrupt = true;

	//被打断了攻击
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = GetHit)
	bool AttackInterrupt = false;

	//调用伤害UI
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = Attack)
	void SetDamageNum();

	//仇恨事件
	UFUNCTION(BlueprintCallable)
	void Hatred(float DamageAmount, AActor* DamageCauser);


	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = GetHit)
	TArray<float>DamageAmountTArray;

	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = GetHit)
	TArray<AActor*>DamageCauserTArray;

	//死亡后UI执行的事件
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = Attack)
	void DeadedBPUI();

	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = GetHit)
	bool ATKADD = false;

	//生命值降低时强化事件
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = Attack)
	void LowHealthEnHance();

	//死亡后特效执行的事件
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = Attack)
	void DeadedEnhance();

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = Attack)
	void UILock(AActor* Actor);

	//增加能量事件
	UFUNCTION(BlueprintCallable)
	void ADDEnergy(AActor* DamageCauser);

	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = GetHit)
	float ADDEnergyValueNum = 10.0f;

#pragma endregion

#pragma region SpawnFood;

	UFUNCTION(BlueprintCallable)
	void SpawnFood();

	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Attack)
	TSubclassOf<AHealthFood>HealthFood1;

	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Attack)
	TSubclassOf<AHealthFood>EnergyFood1;

	//最少食物
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Character)
	int FoodMin = 3;

	//最多食物
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Character)
	int FoodMax = 5;

#pragma endregion

#pragma region Stats;

	//攻击力
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Character)
	float ATK = 20.0f;

	//生命值
	UPROPERTY(Replicated, BlueprintReadWrite, EditAnyWhere, Category = Character)
	float HP = 1000.0f;

	//防御力
	UPROPERTY(Replicated, BlueprintReadWrite, EditAnyWhere, Category = Character)
	float DEF = 5.0f;

#pragma endregion
};
