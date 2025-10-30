// Fill out your copyright notice in the Description page of Project Settings.


#include "Liya.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/InputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/SpringArmComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/Engine.h"
#include "SkillEnemy.h"
#include "Components/BoxComponent.h"

int  ALiya::SkillValue = 0;

// Sets default values
ALiya::ALiya()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	//设置胶囊体
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.f);

	// 角色移动部分
	GetCharacterMovement()->bOrientRotationToMovement = true; // 设置角色朝向与移动方向一致
	GetCharacterMovement()->RotationRate = FRotator(0.f, 500.f, 0.f); // 设置角色旋转速率

	// 角色属性
	GetCharacterMovement()->MaxWalkSpeed = 500.f; // 设置角色的最大行走速度
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f; // 设置角色的最小模拟行走速度
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f; // 设置角色行走时的减速度

	//相机手臂
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f;
	CameraBoom->bUsePawnControlRotation = true;

	//相机
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	//碰撞
	CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
	CollisionBox->SetupAttachment(RootComponent);
	CollisionBox->SetGenerateOverlapEvents(true);
}

// Called to bind functionality to input
void ALiya::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	//绑定
	if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked< UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ALiya::Move);

		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ALiya::Look);

		EnhancedInputComponent->BindAction(AttackAction, ETriggerEvent::Triggered, this, &ALiya::Attack);

		EnhancedInputComponent->BindAction(TeleportingAction, ETriggerEvent::Triggered, this, &ALiya::TeleportingMove);

		EnhancedInputComponent->BindAction(SkillAction, ETriggerEvent::Triggered, this, &ALiya::Skill);



	}

}

// Called when the game starts or when spawned
void ALiya::BeginPlay()
{
	Super::BeginPlay();

	SkillValue = 0;

	CollisionBox->OnComponentBeginOverlap.AddDynamic(this, &ALiya::OnOverlapBegin);

	//映射
	if (APlayerController* PlayerController = Cast< APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}
}

void ALiya::Move(const FInputActionValue& Value)
{
	FVector2D MovementVector = Value.Get<FVector2D>(); // 获取传入的移动向量

	if (Controller != nullptr && !Attacking) // 检查控制器和攻击状态是否有效
	{
		const FRotator Rotation = Controller->GetControlRotation(); // 获取控制器的朝向
		const FRotator YawRotation(0, Rotation.Yaw, 0); // 创建一个只含有 yaw 轴旋转的旋转矩阵

		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X); // 获取向前的方向向量
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y); // 获取向右的方向向量

		AddMovementInput(ForwardDirection, MovementVector.Y); // 在前后方向上应用移动向量的 Y 分量来进行移动
		AddMovementInput(RightDirection, MovementVector.X); // 在左右方向上应用移动向量的 X 分量来进行移动
	}

}

void ALiya::Look(const FInputActionValue& value)
{
	FVector2D LookAxisVector = value.Get<FVector2D>();

	if (Controller != nullptr&&!Mouse)
	{
		AddControllerYawInput(LookAxisVector.X);
		AddControllerPitchInput(LookAxisVector.Y);
	}

}

void ALiya::Attack(const FInputActionValue& value)
{
	if (!Attacking)
	{
		Attacking = true;
		PlayAttackMontage();
		GetWorldTimerManager().SetTimer(DelayHandle, this, &ALiya::DelayedFunction, DelayTime, false);
	}
		
}
//技能
void ALiya::Skill(const FInputActionValue& value)
{
	FString a1 = FString::Printf(TEXT("%d"), ALiya::SkillValue);
	/*GEngine->AddOnScreenDebugMessage(5, 1.f, FColor::Green, a1);*/
	
	if (!Attacking&&SkillReady==1&&ALiya::SkillValue>=80)
	{
		ALiya::SkillValue = ALiya::SkillValue - 80;
		SkillReady = 2;
		Attacking = true;
		AnimInstance = GetMesh()->GetAnimInstance();
		AnimInstance->Montage_Play(SkillMontage);
		GetWorldTimerManager().SetTimer(DelayHandleSkill, this, &ALiya::DelayedFunctionSkill, 1.5f, false);
	}

}

void ALiya::PlayAttackMontage()
{
	AnimInstance = GetMesh()->GetAnimInstance();
	if (AnimInstance)
	{
		if (Combo == 1)
		{
			AnimInstance->Montage_Play(AttackMontage);
			GetWorldTimerManager().SetTimer(DelayHandle2, this, &ALiya::DelayedFunction2, DelayTime2, false);
			Combo = 2;
		}
		else if (Combo == 2)
		{
			AnimInstance->Montage_Play(AttackMontage2);
			GetWorldTimerManager().SetTimer(DelayHandle2, this, &ALiya::DelayedFunction2, DelayTime2, false);
			Combo = 3;
		}
		else if (Combo == 3)
		{
			AnimInstance->Montage_Play(AttackMontage3);
			Combo = 1;
		}
	}
}



void ALiya::Tick(float DeltaTime)
{
	SkillBValue = SkillValue;
}



void ALiya::TeleportingMove()
{
	if (Teleporting == 1 && !Attacking)
	{
		Teleporting = 2;
		Attacking = true;
		AnimInstance = GetMesh()->GetAnimInstance();
		AnimInstance->Montage_Play(TeleportingMontage);
		GetWorldTimerManager().SetTimer(DelayHandleTeleporting, this, &ALiya::DelayedFunctionTeleporting, 0.5f, false);

	}


}
//挨打
void ALiya::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	ASkillEnemy* SkillEnemyActor = Cast<ASkillEnemy>(OtherActor);
	if(SkillEnemyActor != nullptr&&!BeAttack)
	{
		LiyaBlood = LiyaBlood - 10;
		BeAttack = true;
		FString a1 = FString::Printf(TEXT("%d"), LiyaBlood);
		/*GEngine->AddOnScreenDebugMessage(6, 1.f, FColor::Yellow, a1);*/
		AnimInstance = GetMesh()->GetAnimInstance();
		AnimInstance->Montage_Play(LiyaBeAttackMontage);
		GetWorldTimerManager().SetTimer(DelayHandleBeAttack, this, &ALiya::DelayedFunctionBeAttack, 0.5f, false);
	}

}



void ALiya::DelayedFunction()
{
	Attacking = false;
	Teleporting = 1;
}

void ALiya::DelayedFunction2()
{
	Combo = 1;
}
//瞬移
void ALiya::DelayedFunctionTeleporting()
{
	//位置
	FVector  CurrentLocation = GetActorLocation();
	//旋转
	FRotator CurrentRotation = GetActorRotation();
	//方向
	FVector ForwardDirection = CurrentRotation.Vector();

	FVector Movement = ForwardDirection * Distance;

	FVector NewLocation = CurrentLocation + Movement;

	SetActorLocation(NewLocation);

	GetWorldTimerManager().SetTimer(DelayHandle, this, &ALiya::DelayedFunction, 0.5f, false);
}
//技能
void ALiya::DelayedFunctionSkill()
{
	Attacking = false;
	GetWorldTimerManager().SetTimer(DelayHandleCoolDown, this, &ALiya::DelayedFunctionCoolDown, SkillTime, false);
}
//技能冷却 
void ALiya::DelayedFunctionCoolDown()
{
	SkillReady = 1;
}
//挨打冷却 
void ALiya::DelayedFunctionBeAttack()
{
	BeAttack = false;
}


