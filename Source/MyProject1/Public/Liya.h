// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "Liya.generated.h"


UCLASS()
class MYPROJECT1_API ALiya : public ACharacter
{
	GENERATED_BODY()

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

		//瞬移
		UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
		class UInputAction* TeleportingAction;

		//技能
		UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
		class UInputAction* SkillAction;

public:
	// Sets default values for this character's properties
	ALiya();


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	void  Move(const FInputActionValue& value);

	void Look(const FInputActionValue& value);

	void Attack(const FInputActionValue& value);

	void Skill(const FInputActionValue& value);

	void PlayAttackMontage();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Collision")
		class UBoxComponent* CollisionBox;


public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	//攻击动画蒙太奇部分
	UPROPERTY(EditDefaultsOnly, Category = Montage)
	UAnimMontage* AttackMontage;

	UPROPERTY(EditDefaultsOnly, Category = Montage)
	UAnimMontage* AttackMontage2;

	UPROPERTY(EditDefaultsOnly, Category = Montage)
	UAnimMontage* AttackMontage3;

	UPROPERTY(EditDefaultsOnly, Category = Montage)
	UAnimMontage* TeleportingMontage;

	UPROPERTY(EditDefaultsOnly, Category = Montage)
	UAnimMontage* SkillMontage;

	UPROPERTY(EditDefaultsOnly, Category = Montage)
	UAnimMontage* LiyaBeAttackMontage;


	UAnimInstance* AnimInstance;
	//攻击逻辑部分
	bool Attacking = false;

	UPROPERTY(EditDefaultsOnly, Category = Montage)
	float DelayTime = 1.0f;

	UPROPERTY(EditDefaultsOnly, Category = Montage)
	float DelayTime2 = 2.0f;

	UPROPERTY(EditDefaultsOnly, Category = Montage)
	int Distance = 1000;

	UPROPERTY(EditDefaultsOnly, Category = Montage)
	int SkillReady = 1;

	UPROPERTY(EditDefaultsOnly, Category = Montage)
	int SkillTime = 5;

	FTimerHandle DelayHandle;

	FTimerHandle DelayHandle2;

	FTimerHandle DelayHandle3;

	FTimerHandle DelayHandleTeleporting;

	FTimerHandle DelayHandleSkill;

	FTimerHandle DelayHandleCoolDown;

	UFUNCTION(BlueprintCallable)
	void DelayedFunction();

	UFUNCTION(BlueprintCallable)
	void DelayedFunction2();

	UFUNCTION(BlueprintCallable)
	void DelayedFunctionTeleporting();

	UFUNCTION(BlueprintCallable)
	void DelayedFunctionSkill();

	UFUNCTION(BlueprintCallable)
	void DelayedFunctionCoolDown();

	int Combo = 1;

	void TeleportingMove();

	int Teleporting = 1;


	static int SkillValue;
	
	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly, Category = Blood)
		int LiyaBlood = 1000;

	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly, Category = Blood)
		int SkillBValue = 0;

	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly, Category = Blood)
		bool Mouse = false;

	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly, Category = Damage)
		int EnemyDamage = 100;


	UFUNCTION(BlueprintCallable)
		void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
			int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	bool BeAttack = false;

	UFUNCTION(BlueprintCallable)
	void DelayedFunctionBeAttack();

	FTimerHandle DelayHandleBeAttack;

};
