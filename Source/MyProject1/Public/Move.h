// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Move.generated.h"

UCLASS()
class MYPROJECT1_API AMove : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMove();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere, Category = "Move")
		float MYSpeed = 200.f;

	UPROPERTY(EditAnywhere, Category = "Move")
		float MXSpeed = 200.f;

	UPROPERTY(EditAnywhere, Category = "Move")
		float RSpeed = 200.f;

	UPROPERTY(EditAnywhere, Category = "Move")
		float YStart = 0.f;

	UPROPERTY(EditAnywhere, Category = "Move")
		float YEnd = 0.f;

	UPROPERTY(EditAnywhere, Category = "Move")
		float XStart = 0.f;

	UPROPERTY(EditAnywhere, Category = "Move")
		float XEnd = 0.f;

	UPROPERTY(EditAnywhere, Category = "Move")
		float SYaw = 0.f;

	UPROPERTY(EditAnywhere, Category = "Move")
		float EYaw = 0.f;

	UPROPERTY(EditAnywhere, Category = "Move")
		bool a = true;

	UPROPERTY(EditAnywhere, Category = "Move")
		int b = 0;



};
