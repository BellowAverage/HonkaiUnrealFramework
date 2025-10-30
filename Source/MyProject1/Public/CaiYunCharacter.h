// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "HelpActor.h"
#include "CaiYunCharacter.generated.h"

UCLASS()
class MYPROJECT1_API ACaiYunCharacter : public ACharacter
{
	GENERATED_BODY()

#pragma region Creat
	//相机手臂
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	class USpringArmComponent* CameraBoom;

	//相机
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	class UCameraComponent* FollowCamera;

	//移动输入
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputAction* MoveAction;

	//映射
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputMappingContext* DefaultMappingContext;

	//视角
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputAction* LookAction;

	//攻击
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputAction* AttackAction;

	//翻滚
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputAction* RollAction;

	//技能1
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputAction* Skill1Action;

	//技能2
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputAction* Skill2Action;

	//视角缩放
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputAction* CameraBoomAction;

#pragma endregion

public:
	// Sets default values for this character's properties
	ACaiYunCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	void Move(const FInputActionValue& value);

	void Look(const FInputActionValue& value);

	void Attack(const FInputActionValue& value);

	void Roll(const FInputActionValue& value);

	void Skill1(const FInputActionValue& value);

	void Skill2(const FInputActionValue& value);

	void Camera(const FInputActionValue& value);

public:	
	// Called every frames
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	//网络复制
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	//接受伤害事件
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser);


#pragma region Attack

	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Attack)
	UAnimInstance* AnimInstance;

	//判断是否处于攻击状态
	UPROPERTY(Replicated, BlueprintReadWrite, EditAnyWhere, Category = Attack)
	bool Attacking = false; 

	//判断是否可以连招，并且是否可以移动
	UPROPERTY(Replicated, BlueprintReadWrite, EditAnyWhere, Category = Attack)
	bool ComboAndMove = false;

	//连招阶段
	UPROPERTY(Replicated, BlueprintReadWrite, EditAnyWhere, Category = Attack)
	int combo = 1;

	//是否开启队友伤害
	UPROPERTY(Replicated, BlueprintReadWrite, EditAnyWhere, Category = Attack)
	bool Friend = false;

	//翻滚无敌判定
	UPROPERTY(Replicated, BlueprintReadWrite, EditAnyWhere, Category = Attack)
	bool Invincible = false;

	//追踪攻击半径
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Attack)
	float SphereRadius = 500.0f;

	//默认攻击力
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Attack)
	float AttackDamage = 10.0f;

#pragma region Montage;
	//攻击动作1
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Montage)
	UAnimMontage* AttackMontage1;

	//攻击动作2
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Montage)
	UAnimMontage* AttackMontage2;

	//攻击动作3
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Montage)
	UAnimMontage* AttackMontage3;

	//攻击动作4
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Montage)
	UAnimMontage* AttackMontage4;

	//攻击动作5
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Montage)
	UAnimMontage* AttackMontage5;
#pragma endregion

	//判断距离最近的敌人
	UFUNCTION(BlueprintCallable)
	void OverlapClose();

	//服务器攻击事件
	UFUNCTION(Server,Reliable,WithValidation)
	void ServerAttack();
	void ServerAttack_Implementation();
	bool ServerAttack_Validate();

	//多播播放攻击动画
	UFUNCTION(NetMulticast, Reliable, WithValidation)
	void MultiPlayAttackMontage();
	void MultiPlayAttackMontage_Implementation();
	bool MultiPlayAttackMontage_Validate();

	//被索敌显示
	UFUNCTION(BlueprintImplementableEvent, Category = Attack)
	void UILock();

	//攻击延迟
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = Attack)
	void DlayAttack();

	//伤害延迟
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = Attack)
	void DamageAttack();


#pragma endregion 


#pragma region Roll

	//翻滚动作
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Montage)
	UAnimMontage* RollMontage;

	//计时器
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Montage)
	FTimerHandle RollDelayHandle;

	//翻滚判断
	UPROPERTY(Replicated, BlueprintReadWrite, EditAnyWhere, Category = Montage)
	bool CanRoll = true;

	//服务器翻滚
	UFUNCTION(Server, Reliable, WithValidation)
	void ServerRoll();
	void ServerRoll_Implementation();
	bool ServerRoll_Validate();

	//多播播放翻滚动画
	UFUNCTION(NetMulticast, Reliable, WithValidation)
	void MultiRoll();
	void MultiRoll_Implementation();
	bool MultiRoll_Validate();

	//翻滚延迟事件
	UFUNCTION(BlueprintCallable)
	void RollDelayedFunction();

	//翻滚延迟
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = Attack)
	void DlayRoll();

#pragma endregion


#pragma region TakeDamage

	//伤害数值
	UPROPERTY(Replicated, BlueprintReadWrite, EditAnyWhere, Category = Montage)
	float DamageNum = 0;

	//获取造成伤害者
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Montage)
	AActor* DamageCauser1;

	//受击动作1
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Montage)
	UAnimMontage* TakeDamageMontage1;

	//受击动作2
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Montage)
	UAnimMontage* TakeDamageMontage2;

	//死亡动作1
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Montage)
	UAnimMontage* DeadMontage1;

	//是否死亡
	UPROPERTY(Replicated, BlueprintReadWrite, EditAnyWhere, Category = Health)
	bool ISDead = false;

	//多播播放受击动画
	UFUNCTION(NetMulticast, Reliable, WithValidation)
	void MultiTakeDamageMontage();
	void MultiTakeDamageMontage_Implementation();
	bool MultiTakeDamageMontage_Validate();

	//多播播放死亡动画
	UFUNCTION(NetMulticast, Reliable, WithValidation)
	void MultiDeadMontage();
	void MultiDeadMontage_Implementation();
	bool MultiDeadMontage_Validate();

	//翻滚延迟
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = DlayDamag)
	void DlayDamage();

#pragma endregion


#pragma region Skill1

	//技能判断
	UPROPERTY(Replicated, BlueprintReadWrite, EditAnyWhere, Category = Skill1)
	bool CanSkill1 = true;

	//技能动作1
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Skill1)
	UAnimMontage* SkillMontage1;

	//Buff1是否开启
	UPROPERTY(Replicated, BlueprintReadWrite, EditAnyWhere, Category = Skill1)
	bool Buff1 = false;

	//Buff1冷却时间
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Skill1)
	float Buff1CoolingTime = 15.0f;

	//Buff1持续时长
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Skill1)
	float Buff1ConTime = 8.0f;

	//技能1计时器
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Skill1)
	FTimerHandle Skill1DelayHandle;

	//Buff1攻击提升倍率
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Skill1)
	float Buff1Damage = 2.0f;

	//Buff1攻击提升倍率
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Skill1)
	float Skill1SuperArmorDelayedTime = 2.0f;

	//延迟结束霸体计时器
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Skill1)
	FTimerHandle Skill1SuperArmorDelayHandle;

	//延迟结束霸体事件
	UFUNCTION(BlueprintCallable)
	void Skill1SuperArmorDelayedFunction();

	//服务器技能1事件
	UFUNCTION(Server, Reliable, WithValidation)
	void ServerSkill1();
	void ServerSkill1_Implementation();
	bool ServerSkill1_Validate();

	//多播播放技能动画
	UFUNCTION(NetMulticast, Reliable, WithValidation)
	void MultiSkill1Montage();
	void MultiSkill1Montage_Implementation();
	bool MultiSkill1Montage_Validate();

	//技能延迟事件
	UFUNCTION(BlueprintCallable)
	void Skill1DelayedFunction();

	//技能1显示
	UFUNCTION(BlueprintImplementableEvent, Category = Sphere)
	void UISkill1();

	//技能1延迟
	UFUNCTION(BlueprintImplementableEvent,BlueprintCallable,Category = Sphere)
	void DlaySkill1();

	//给敌人增加的能量值
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = GetHit)
	float ADDEnergyValueNum = 10.0f;

#pragma endregion

#pragma region Skill2

	//技能动作2
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Skill2)
	UAnimMontage* SkillMontage2;

	//技能判断
	UPROPERTY(Replicated, BlueprintReadWrite, EditAnyWhere, Category = Skill2)
	bool CanSkill2 = true;

	//技能持续判断
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Skill2)
	bool Buff2 = false;

	//Buff2攻击提升倍率
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Skill2)
	float Buff2Damage = 3.0f;

	//冷却时间
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Skill1)
	float Skill2CoolingTime = 30.0f;

	//技能1计时器
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Skill2)
	FTimerHandle Skill2DelayHandle;

	//技能延迟事件
	UFUNCTION(BlueprintCallable)
	void Skill2DelayedFunction();

	//Buff2攻击提升倍率
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Skill2)
	float Skill2SuperArmorDelayedTime = 3.0f;

	//延迟结束霸体计时器
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Skill2)
	FTimerHandle Skill2SuperArmorDelayHandle;

	//延迟结束霸体事件
	UFUNCTION(BlueprintCallable)
	void Skill2SuperArmorDelayedFunction();

	//服务器技能2事件
	UFUNCTION(Server, Reliable, WithValidation)
	void ServerSkill2();
	void ServerSkill2_Implementation();
	bool ServerSkill2_Validate();

	//多播播放技能动画
	UFUNCTION(NetMulticast, Reliable, WithValidation)
	void MultiSkill2Montage();
	void MultiSkill2Montage_Implementation();
	bool MultiSkill2Montage_Validate();

	//技能2显示
	UFUNCTION(BlueprintImplementableEvent, Category = Sphere)
	void UISkill2();

	//技能2伤害
	UFUNCTION(BlueprintImplementableEvent, Category = Sphere)
	void DamageSkill2();


#pragma endregion

#pragma region Health

	//是否处于霸体
	UPROPERTY(Replicated, BlueprintReadWrite, EditAnyWhere, Category = Health)
	bool ISSuperArmor = false;


	//最大生命值
	UPROPERTY(Replicated,BlueprintReadWrite, EditAnyWhere, Category = Health)
	float HealthMax = 1000;

	//现有生命值
	UPROPERTY(Replicated, BlueprintReadWrite, EditAnyWhere, Category = Health)
	float HealthNow = 1000;

	//最大能量值
	UPROPERTY(Replicated, BlueprintReadWrite, EditAnyWhere, Category = Health)
	float EnergyMax = 150;

	//现有能量值
	UPROPERTY(Replicated, BlueprintReadWrite, EditAnyWhere, Category = Health)
	float EnergyNow = 0;

	//视角移动速度
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Health)
	float MSpeed = 100;

	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Health)
	TSubclassOf<AHelpActor>AHelpActor1;

	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Health)
	AHelpActor* Help;

	//复活蒙太奇
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Health)
	UAnimMontage* HelpMontage;

	//复活蒙太奇
	UPROPERTY(Replicated,BlueprintReadWrite, EditAnyWhere, Category = Health)
	float ADDBloodNum = 0.0f;

	//生命值事件
	UFUNCTION(BlueprintCallable)
	void HealthValue(ACaiYunCharacter* Character, float value);

	//能量值事件
	UFUNCTION(BlueprintCallable)
	void EnergyValue(ACaiYunCharacter* Character, float value);

	//服务器复活事件
	UFUNCTION(Server, Reliable, WithValidation)
	void ServerHelp();
	void ServerHelp_Implementation();
	bool ServerHelp_Validate();

	//多播复活事件
	UFUNCTION(NetMulticast, Reliable, WithValidation)
	void MultiHelpMontage();
	void MultiHelpMontage_Implementation();
	bool MultiHelpMontage_Validate();

	//附带伤害生命值显示
	UFUNCTION(BlueprintImplementableEvent, Category = Health)
	void UIBloodNum();

	//不附带伤害生命值显示
	UFUNCTION(BlueprintImplementableEvent, Category = Health)
	void UIBloodNotDamage();

	//死亡UI显示
	UFUNCTION(BlueprintImplementableEvent, Category = Health)
	void DeadUI();

	//增加血量UI显示
	UFUNCTION(BlueprintImplementableEvent, Category = Health)
	void UIADDBlood(float value);

	//增加能量UI显示
	UFUNCTION(BlueprintImplementableEvent, Category = Health)
	void UIADDEnergy(float value);

	//血量增加特效显示
	UFUNCTION(BlueprintImplementableEvent, Category = Health)
	void HealthCa();

	//能量增加特效显示
	UFUNCTION(BlueprintImplementableEvent, Category = Health)
	void EnergyCa();
#pragma endregion



};
