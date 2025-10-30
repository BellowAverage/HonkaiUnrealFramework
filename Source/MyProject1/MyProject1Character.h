// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h" // 包含了基本的常用类型和宏定义，是最常见的UE4引擎头文件之一。
#include "GameFramework/Character.h" // 包含了角色类的头文件，作为游戏中可控制角色的基类，提供了处理角色行为和输入的功能。
#include "InputActionValue.h" // 包含了输入动作值的头文件，用于表示输入动作的状态或值。
#include "MyProject1Character.generated.h" // 自动生成的头文件，用于包含角色类的声明和生成的代码。


UCLASS(config=Game)
class AMyProject1Character : public ACharacter
{
	GENERATED_BODY()

	/** 移动输入动作 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
		class UInputAction* MoveAction;

	/** 映射上下文 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
		class UInputMappingContext* DefaultMappingContext;

public:
	AMyProject1Character();
	

protected:

	/** 用于处理移动输入 */
	void Move(const FInputActionValue& Value);


			

protected:
	// APawn接口
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	// 添加映射上下文
	virtual void BeginPlay();

};

