// Fill out your copyright notice in the Description page of Project Settings.


#include "MyCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/InputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/SpringArmComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"

// Sets default values
AMyCharacter::AMyCharacter()
{
	// 设置碰撞胶囊的大小
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);

	// 不旋转角色控制器。让其只影响相机。
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// 配置角色移动
	GetCharacterMovement()->bOrientRotationToMovement = true; // 角色按输入方向移动
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f); // 移动速度的旋转率

	// 注意：为了更快的迭代时间，这些变量和更多其他变量可以在角色蓝图中调整，而不是重新编译来调整它们
	GetCharacterMovement()->JumpZVelocity = 700.f; // 跳跃的垂直速度
	GetCharacterMovement()->AirControl = 0.35f; // 空中的控制力度
	GetCharacterMovement()->MaxWalkSpeed = 500.f; // 最大行走速度
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f; // 最低模拟行走速度
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f; // 行走时的刹车减速度

	// 创建相机摇臂（在发生碰撞时拉近玩家）
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent); // 将相机摇臂附着到根组件
	CameraBoom->TargetArmLength = 400.0f; // 相机距离角色的距离
	CameraBoom->bUsePawnControlRotation = true; // 根据控制器旋转相机摇臂

	// 创建跟随相机
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName); // 将相机附加到摇臂末端，并让摇臂调整以匹配控制器方向
	FollowCamera->bUsePawnControlRotation = false; // 相机不与摇臂相对旋转

	// 注意：骨骼网格和动画蓝图引用在Mesh组件上（从角色继承而来）
	// 在名为ThirdPersonCharacter的派生蓝图资产中设置（为了避免在C++中直接引用内容）
}

// Called when the game starts or when spawned
void AMyCharacter::BeginPlay()
{
	Super::BeginPlay();
	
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

void AMyCharacter::SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent)
{
	// 设置动作绑定
	if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent)) {



		// 移动
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AMyCharacter::Move);

		// 视角控制
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AMyCharacter::Look);

	}
}

// Called every frame
void AMyCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}


void AMyCharacter::Move(const FInputActionValue& Value)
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

void AMyCharacter::Look(const FInputActionValue& Value)
{
	// 输入为一个Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		// 将偏航和俯仰输入添加给控制器
		AddControllerYawInput(LookAxisVector.X);
		AddControllerPitchInput(LookAxisVector.Y);
	}
}

