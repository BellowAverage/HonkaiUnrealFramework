// Copyright Epic Games, Inc. All Rights Reserved.

#include "MyProject1Character.h"
#include "Camera/CameraComponent.h" // 包含了相机组件的头文件，用于处理游戏中的相机逻辑和视角控制。
#include "Components/CapsuleComponent.h" // 包含了胶囊体组件的头文件，用于表示游戏角色或物体的基本碰撞体积和碰撞响应。
#include "Components/InputComponent.h" // 包含了输入组件的头文件，用于处理玩家的输入事件，如按键、鼠标和手柄输入。
#include "GameFramework/CharacterMovementComponent.h" // 包含了角色移动组件的头文件，用于处理角色的移动和碰撞响应。
#include "GameFramework/Controller.h" // 包含了控制器类的头文件，用于控制游戏世界中的角色和其他实体。
#include "GameFramework/SpringArmComponent.h" // 包含了弹簧臂组件的头文件，用于在游戏中创建一个可移动、可控制的臂部，通常用于控制摄像机的位置和旋转。
#include "EnhancedInputComponent.h" // 包含了增强输入组件的头文件，用于处理输入事件的增强功能，例如输入的优先级、处理顺序等。
#include "EnhancedInputSubsystems.h" // 包含了增强输入子系统的头文件，用于管理和处理增强输入的相关逻辑。


//////////////////////////////////////////////////////////////////////////
// AMyProject1Character

AMyProject1Character::AMyProject1Character()
{
	// 设置碰撞胶囊的大小
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);

	// 配置角色移动
	GetCharacterMovement()->bOrientRotationToMovement = true; // 角色按输入方向移动
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f); // 移动速度的旋转率

	// 注意：为了更快的迭代时间，这些变量和更多其他变量可以在角色蓝图中调整，而不是重新编译来调整它们

	GetCharacterMovement()->AirControl = 0.35f; // 空中的控制力度
	GetCharacterMovement()->MaxWalkSpeed = 500.f; // 最大行走速度
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f; // 最低模拟行走速度
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f; // 行走时的刹车减速度

}


void AMyProject1Character::BeginPlay()
{
	// 调用基类的BeginPlay函数
	Super::BeginPlay();

	// 添加输入映射上下文
	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		// 获取本地玩家的增强输入子系统
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			// 将默认映射上下文添加到子系统中
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}
}
//////////////////////////////////////////////////////////////////////////
// Input

void AMyProject1Character::SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent)
{
	// 设置动作绑定
	if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent)) {


		// 移动
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AMyProject1Character::Move);

		
	}
}

void AMyProject1Character::Move(const FInputActionValue& Value)
{
	// 输入为一个Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		// 获取控制器的旋转角度
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// 获取朝向前方的向量
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

		// 获取朝向右方的向量 
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		// 添加行动
		AddMovementInput(ForwardDirection, MovementVector.Y);
		AddMovementInput(RightDirection, MovementVector.X);
	}
}





