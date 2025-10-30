// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HealthFood.generated.h"

UCLASS()
class MYPROJECT1_API AHealthFood : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AHealthFood();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = HealthFood)
	class USkeletalMeshComponent* HealthFoodMesh;

	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = HealthFood)
	class USkeletalMeshComponent* HealthFoodMesh2;

	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = HealthFood)
	float FoodSpeed=10.0f;

	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = HealthFood)
	float ADDHealthValue = 100.0f;

	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = HealthFood)
	float ADDEnergyValue = 10.0f;

	UFUNCTION(BlueprintCallable)
	void FoodRotato();

	//碰撞
	UPROPERTY(VisibleAnywhere, BluePrintReadOnly, CateGory = "Components")
	class USphereComponent* CollisionSphere;

	//碰撞事件
	UFUNCTION(BlueprintCallable)
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UPROPERTY()
	bool DoOnce = true;

	//检测碰撞事件
	UFUNCTION(BlueprintCallable)
	void DoOverlap();

	//追踪攻击半径
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = HealthFood)
	float SphereRadius = 50.0f;

	//是否为血量道具
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = HealthFood)
	bool ISHealth = true;

	//播放的声音
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = HealthFood)
	USoundBase* Sound;

	//追踪玩家
	UFUNCTION(BlueprintImplementableEvent, Category = HealthFood)
	void FindPlayerEnd(AActor* ClosestActor);

	//多播恢复声音事件
	UFUNCTION(NetMulticast, Reliable, WithValidation)
	void MultiADDEnergySound();
	void MultiADDEnergySound_Implementation();
	bool MultiADDEnergySound_Validate();

};
