
#include "CaiYunCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/InputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/SpringArmComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/Engine.h"
#include "Components/BoxComponent.h"
#include "Net/UnrealNetwork.h"
#include "CharacterHit.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "NetEnemy.h"

#pragma region Creat

ACaiYunCharacter::ACaiYunCharacter()
{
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
}

#pragma endregion

#pragma region Begin And Tick

void ACaiYunCharacter::BeginPlay()
{
	Super::BeginPlay();

	//映射
	if (APlayerController* PlayerController = Cast< APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}

	//获取动画实例
	AnimInstance = GetMesh()->GetAnimInstance();

	HealthNow = HealthMax;

	UIBloodNum();

}

void ACaiYunCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

#pragma endregion


#pragma region Input

void ACaiYunCharacter::Move(const FInputActionValue& value)
{
	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!PlayerController->bShowMouseCursor)
	{
		FVector2D MovementVector = value.Get<FVector2D>(); // 获取传入的移动向量

		if (Controller != nullptr && !ComboAndMove && !ISDead) // 检查控制器和攻击状态是否有效
		{
			const FRotator Rotation = Controller->GetControlRotation(); // 获取控制器的朝向
			const FRotator YawRotation(0, Rotation.Yaw, 0); // 创建一个只含有 yaw 轴旋转的旋转矩阵

			const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X); // 获取向前的方向向量
			const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y); // 获取向右的方向向量

			AddMovementInput(ForwardDirection, MovementVector.Y); // 在前后方向上应用移动向量的 Y 分量来进行移动
			AddMovementInput(RightDirection, MovementVector.X); // 在左右方向上应用移动向量的 X 分量来进行移动
		}
	}
	

}

void ACaiYunCharacter::Look(const FInputActionValue& value)
{
	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!PlayerController->bShowMouseCursor)
	{
		FVector2D LookAxisVector = value.Get<FVector2D>();

		if (Controller != nullptr)
		{
			AddControllerYawInput(LookAxisVector.X);
			AddControllerPitchInput(LookAxisVector.Y);
		}
	}
}

void ACaiYunCharacter::Attack(const FInputActionValue& value)
{
	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!PlayerController->bShowMouseCursor)
	{
		if (!ISDead)
		{
			
				//调用服务器攻击事件
				ServerAttack();
			
		}
	}
}

void ACaiYunCharacter::Roll(const FInputActionValue& value)
{
	if (!ISDead)
	{
		//调用服务器翻滚事件
		ServerRoll();
	}
}

void ACaiYunCharacter::Skill1(const FInputActionValue& value)
{
	if (!ISDead)
	{
		//调用服务器技能1事件
		ServerSkill1();
	}
}

void ACaiYunCharacter::Skill2(const FInputActionValue& value)
{
	if (!ISDead)
	{
		//调用服务器技能2事件
		ServerSkill2();
	}
}

void ACaiYunCharacter::Camera(const FInputActionValue& value)
{
	float Axis = value.Get<float>();
	float NowLen = CameraBoom->TargetArmLength;
	CameraBoom->TargetArmLength = FMath::Clamp((NowLen - Axis* MSpeed),100,600);
}

void ACaiYunCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked< UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ACaiYunCharacter::Move);

		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ACaiYunCharacter::Look);

		EnhancedInputComponent->BindAction(AttackAction, ETriggerEvent::Started, this, &ACaiYunCharacter::Attack);

		EnhancedInputComponent->BindAction(RollAction, ETriggerEvent::Started, this, &ACaiYunCharacter::Roll);

		EnhancedInputComponent->BindAction(Skill1Action, ETriggerEvent::Started, this, &ACaiYunCharacter::Skill1);

		EnhancedInputComponent->BindAction(Skill2Action, ETriggerEvent::Started, this, &ACaiYunCharacter::Skill2);

		EnhancedInputComponent->BindAction(CameraBoomAction, ETriggerEvent::Triggered, this, &ACaiYunCharacter::Camera);
	}
}

#pragma endregion

#pragma region Attack


//服务器攻击事件
void ACaiYunCharacter::ServerAttack_Implementation()
{
	if (!Attacking)
	{
		Attacking = true;

		ComboAndMove = true;

		MultiPlayAttackMontage();

		OverlapClose();

		DlayAttack();

		DamageAttack();
	}

}
bool ACaiYunCharacter::ServerAttack_Validate()
{
	return true;
}

//多播播放攻击动画
void ACaiYunCharacter::MultiPlayAttackMontage_Implementation()
{

#pragma region PlayMontage
		if (combo == 1)
		{
			/*AnimInstance->Montage_Play(AttackMontage1);*/
			this->PlayAnimMontage(AttackMontage1);
			combo = 2;
		}
		else if (combo == 2)
		{
			//AnimInstance->Montage_Play(AttackMontage2);
			this->PlayAnimMontage(AttackMontage2);
			combo = 3;
		}
		else if (combo == 3)
		{
			/*AnimInstance->Montage_Play(AttackMontage3);*/
			this->PlayAnimMontage(AttackMontage3);
			combo = 4;
		}
		else if (combo == 4)
		{
			/*AnimInstance->Montage_Play(AttackMontage4);*/
			this->PlayAnimMontage(AttackMontage4);
			combo = 5;
		}
		else if (combo == 5)
		{
			/*AnimInstance->Montage_Play(AttackMontage5);*/
			this->PlayAnimMontage(AttackMontage5);
			combo = 1;
		}
#pragma endregion
	
}
bool ACaiYunCharacter::MultiPlayAttackMontage_Validate()
{
	return true;
}

//判断距离最近的敌人，并且转换朝向
void ACaiYunCharacter::OverlapClose()
{
	//生成的sphere参数
	TArray<TEnumAsByte<EObjectTypeQuery> > ObjectTypes;
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECollisionChannel::ECC_Pawn));
	TArray<AActor*>OverlapActors;
	TArray<AActor*>IgnoreActors;
	IgnoreActors.Add(this);
	
	//生成碰撞体
	UKismetSystemLibrary::SphereOverlapActors(GetWorld(), GetActorLocation(), 
		SphereRadius, ObjectTypes,nullptr, IgnoreActors, OverlapActors);

	//遍历相关参数
	AActor* ClosestActor = nullptr;
	float ClosetDistance = MAX_FLT;

	//遍历重叠角色
	for (AActor* OverlapActor : OverlapActors)
	{
		FVector ActorLocation = OverlapActor->GetActorLocation();

		float Distance = FVector::Dist(GetActorLocation(), ActorLocation);

		if (Friend)
		{
			if (Distance < ClosetDistance)
			{
				ClosestActor = OverlapActor;
				ClosetDistance = Distance;
			}
		}
		else 
		{
			if ((Distance < ClosetDistance) &&
				(OverlapActor->GetClass()!=this->GetClass()) )
			{
				ClosestActor = OverlapActor;
				ClosetDistance = Distance;
			}
		}	
	}

	//如果获取到最近角色设置actor旋转
	if (ClosestActor)
	{	
		if (ACaiYunCharacter* Character = Cast<ACaiYunCharacter>(ClosestActor))
		{
			Character->UILock();
		}

		if (ANetEnemy* Character = Cast<ANetEnemy>(ClosestActor))
		{
			Character->UILock(this);
		}


		FVector NLocation = GetActorLocation();
		FVector TLocation = ClosestActor->GetActorLocation();

		FRotator Find =
			UKismetMathLibrary::FindLookAtRotation(NLocation, TLocation);

		FRotator Value =
			FRotator(GetActorRotation().Pitch, Find.Yaw, GetActorRotation().Roll);

		SetActorRotation(Value);
	}
}

#pragma endregion

#pragma region Roll

//服务器翻滚事件
void ACaiYunCharacter::ServerRoll_Implementation()
{
	if (CanRoll)
	{
		MultiRoll();
		CanRoll = false;
		Attacking = true;
		GetWorldTimerManager().SetTimer(RollDelayHandle, this,
			&ACaiYunCharacter::RollDelayedFunction, 1.0f, false);
		DlayAttack();
		DlayRoll();
	}
}
bool ACaiYunCharacter::ServerRoll_Validate()
{
	return true;
}

//多播翻滚事件
void ACaiYunCharacter::MultiRoll_Implementation()
{
	AnimInstance->Montage_Play(RollMontage);
}
bool ACaiYunCharacter::MultiRoll_Validate()
{
	return true;
}

//翻滚延迟事件
void ACaiYunCharacter::RollDelayedFunction()
{
	CanRoll = true;
	GetWorldTimerManager().ClearTimer(RollDelayHandle);
}

#pragma endregion


#pragma region TakeDamage
//服务器伤害数值事件
float ACaiYunCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,
	AController* EventInstigator, AActor* DamageCauser)
{

	if (!ISDead)
	{
		if (!Invincible && (DamageCauser->GetInstigatorController()->GetPawn() != this))//无敌判断
		{
			if (Friend)
			{
				//开启队友伤害情况
				//FString Damage = FString::Printf(TEXT("%f"), DamageAmount);

				//GEngine->AddOnScreenDebugMessage(1, 1.f, FColor::Blue, Damage);

				HealthNow = HealthNow - DamageAmount;

				DamageNum = DamageAmount;

				UIBloodNum();

				//获取造成伤害的角色
				DamageCauser1 = DamageCauser->GetInstigatorController()->GetPawn();

				if (ACaiYunCharacter* Character = Cast<ACaiYunCharacter>(DamageCauser1))
				{
					EnergyValue(Character, ADDEnergyValueNum);
				}

				//播放受击、死亡动画
				if (HealthNow > 0)
				{
					if (!ISSuperArmor)//平判断是否处于霸体
					{
						MultiTakeDamageMontage();
					}
				}
				else
				{
					MultiDeadMontage();
					DeadUI();
				}

			}
			else
			{
				//关闭队友伤害
				if (ACharacterHit* CharacterHit = Cast<ACharacterHit>(DamageCauser))
				{
					GEngine->AddOnScreenDebugMessage(1, 1.f, FColor::Blue, TEXT("Friend"));
				}
				else
				{
					//FString Damage = FString::Printf(TEXT("%f"), DamageAmount);

					//GEngine->AddOnScreenDebugMessage(1, 1.f, FColor::Blue, Damage);

					HealthNow = HealthNow - DamageAmount;

					DamageNum = DamageAmount;

					UIBloodNum();//同步血条显示

					//获取造成伤害的角色
					DamageCauser1 = DamageCauser->GetInstigatorController()->GetPawn();

					//播放受击、死亡动画
					if (HealthNow > 0)
					{
						if (!ISSuperArmor)//平判断是否处于霸体
						{
							MultiTakeDamageMontage();
						}
					}
					else
					{
						MultiDeadMontage();
					}
				}
			}
		}
	}

	return DamageAmount;
}

//多播伤害动画事件
void ACaiYunCharacter::MultiTakeDamageMontage_Implementation()
{
	int HitNum = FMath::RandRange(1, 2);

	DlayDamage();

	if (HitNum == 1)
	{
		AnimInstance->Montage_Play(TakeDamageMontage1);
	}
	else if (HitNum == 2)
	{
		AnimInstance->Montage_Play(TakeDamageMontage2);
	}

}
bool ACaiYunCharacter::MultiTakeDamageMontage_Validate()
{
	return true;
}

//多播死亡动画事件
void ACaiYunCharacter::MultiDeadMontage_Implementation()
{
	AnimInstance->Montage_Play(DeadMontage1);
	ISDead = true;

	if (!Friend)//是否开启队友伤害
	{
		//生成死亡法阵
		UWorld* World = GetWorld();
		if (AHelpActor1)
		{
			FActorSpawnParameters SpawnParams;

			SpawnParams.Instigator = this;

			Help = World->SpawnActor<AHelpActor>(AHelpActor1, GetActorLocation(), GetActorRotation(), SpawnParams);
			if (Help)
			{
				Help->AttachToActor(this, FAttachmentTransformRules::KeepWorldTransform);
			}
		}

	}
}
bool ACaiYunCharacter::MultiDeadMontage_Validate()
{
	return true;
}

#pragma endregion


#pragma region Skill1

//服务器技能1
void ACaiYunCharacter::ServerSkill1_Implementation()
{
	if (!Attacking&&CanSkill1)
	{
		ISSuperArmor = true;
		MultiSkill1Montage();
		Attacking = true;
		ComboAndMove = true;
		OverlapClose();
		CanSkill1 = false;

		//技能冷却延迟
		GetWorldTimerManager().SetTimer(Skill1DelayHandle, this,
			&ACaiYunCharacter::Skill1DelayedFunction, Buff1CoolingTime, false);

		//技能霸体延迟
		GetWorldTimerManager().SetTimer(Skill1SuperArmorDelayHandle, this,
			&ACaiYunCharacter::Skill1SuperArmorDelayedFunction, Skill1SuperArmorDelayedTime, false);


		DlaySkill1();

	}
}
bool ACaiYunCharacter::ServerSkill1_Validate()
{
	return true;
}

void ACaiYunCharacter::Skill1SuperArmorDelayedFunction()
{
	if (!Buff2)
	{
		ISSuperArmor = false;
	}
}

//多播技能1
void ACaiYunCharacter::MultiSkill1Montage_Implementation()
{
	AnimInstance->Montage_Play(SkillMontage1);
	UISkill1();
}
bool ACaiYunCharacter::MultiSkill1Montage_Validate()
{
	return true;
}

//技能1冷却判断
void ACaiYunCharacter::Skill1DelayedFunction()
{
	CanSkill1 = true;
}

#pragma endregion



#pragma region Skill2

void ACaiYunCharacter::Skill2DelayedFunction()
{
	CanSkill2 = true;
}

//服务器技能2事件
void ACaiYunCharacter::ServerSkill2_Implementation()
{
	if (!Attacking && CanSkill2 && EnergyNow>=70.0f)
	{
		ISSuperArmor = true;
		EnergyNow = EnergyNow - 70.0f;
		Attacking = true;
		ComboAndMove = true;
		OverlapClose();
		MultiSkill2Montage();
		CanSkill2 = false;

		//技能冷却延迟
		GetWorldTimerManager().SetTimer(Skill2DelayHandle, this,
			&ACaiYunCharacter::Skill2DelayedFunction, Skill2CoolingTime, false);

		//技能霸体延迟
		GetWorldTimerManager().SetTimer(Skill2SuperArmorDelayHandle, this,
			&ACaiYunCharacter::Skill2SuperArmorDelayedFunction, Skill2SuperArmorDelayedTime, false);

		DamageSkill2();
	}
}
bool ACaiYunCharacter::ServerSkill2_Validate()
{
	return true;
}

void ACaiYunCharacter::Skill2SuperArmorDelayedFunction()
{
	ISSuperArmor = false;
}

//多播技能2蒙太奇
void ACaiYunCharacter::MultiSkill2Montage_Implementation()
{
	AnimInstance->Montage_Play(SkillMontage2);
	UISkill2();
}
bool ACaiYunCharacter::MultiSkill2Montage_Validate()
{
	return true;
}

#pragma endregion

#pragma region Help
//生命值事件
void ACaiYunCharacter::HealthValue(ACaiYunCharacter* Character, float value)
{
	if (!ISDead)
	{
		if ((Character->HealthNow < Character->HealthMax))
		{
			Character->HealthNow = FMath::Clamp((Character->HealthNow + value)
				, 0, Character->HealthMax);
			ADDBloodNum = value;
			Character->UIBloodNotDamage();
			Character->UIADDBlood(value);
		}
		HealthCa();
	}
}

//能量值事件
void ACaiYunCharacter::EnergyValue(ACaiYunCharacter* Character, float value)
{
	if (!ISDead)
	{
		if ((Character->EnergyNow < Character->EnergyMax) && !(Character->Buff2))
		{
			Character->EnergyNow = FMath::Clamp((Character->EnergyNow + value)
				, 0, Character->EnergyMax);
			
		}
		EnergyCa();
	}
}


//服务器复活事件
void ACaiYunCharacter::ServerHelp_Implementation()
{
	ISDead = false;
	HealthNow = HealthMax;
	MultiHelpMontage();
}
bool ACaiYunCharacter::ServerHelp_Validate()
{
	return true;
}

//多播复活事件
void ACaiYunCharacter::MultiHelpMontage_Implementation()
{
	AnimInstance->Montage_Play(HelpMontage);

	UIBloodNum();//同步血条显示

	if (Help)
	{
		Help->Destroy();
	}
}
bool ACaiYunCharacter::MultiHelpMontage_Validate()
{
	return true;
}

#pragma endregion

#pragma region Net
//网络复制
void ACaiYunCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	//连招段数
	DOREPLIFETIME_CONDITION(ACaiYunCharacter, combo, COND_None);
	//攻击
	DOREPLIFETIME_CONDITION(ACaiYunCharacter, Attacking, COND_None);
	//连招和移动
	DOREPLIFETIME_CONDITION(ACaiYunCharacter, ComboAndMove, COND_None);
	//翻滚
	DOREPLIFETIME_CONDITION(ACaiYunCharacter, CanRoll, COND_None);
	//是否开启队友伤害
	DOREPLIFETIME_CONDITION(ACaiYunCharacter, Friend, COND_None);
	//是否开启无敌
	DOREPLIFETIME_CONDITION(ACaiYunCharacter, Invincible, COND_None);
	//是否开启Buff1
	DOREPLIFETIME_CONDITION(ACaiYunCharacter, Buff1, COND_None);
	//是否能够释放技能1
	DOREPLIFETIME_CONDITION(ACaiYunCharacter, CanSkill1, COND_None);
	//是否能够释放技能2
	DOREPLIFETIME_CONDITION(ACaiYunCharacter, CanSkill2, COND_None);
	//最大生命值
	DOREPLIFETIME_CONDITION(ACaiYunCharacter, HealthMax, COND_None);
	//当前生命值
	DOREPLIFETIME_CONDITION(ACaiYunCharacter, HealthNow, COND_None);
	//扣除生命值
	DOREPLIFETIME_CONDITION(ACaiYunCharacter, DamageNum, COND_None);
	//最大能量值
	DOREPLIFETIME_CONDITION(ACaiYunCharacter, EnergyMax, COND_None);
	//当前能量值
	DOREPLIFETIME_CONDITION(ACaiYunCharacter, EnergyNow, COND_None);
	//是否死亡
	DOREPLIFETIME_CONDITION(ACaiYunCharacter, ISDead, COND_None);
	//增加血量数字
	DOREPLIFETIME_CONDITION(ACaiYunCharacter, ADDBloodNum, COND_None);
}
#pragma endregion


#pragma region 

#pragma endregion