// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/SphereComponent.h"
#include "HelpActor.generated.h"

UCLASS()
class MYPROJECT1_API AHelpActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AHelpActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	//碰撞球体
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Sphere)
	USphereComponent* SphereComponent1;

	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Sphere)
	int Num = 0;

	//开始重叠事件
	UFUNCTION(BlueprintCallable)
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	//开始重叠事件
	UFUNCTION(BlueprintCallable)
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor*  OtherActor, 
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	//复活计时器
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Sphere)
	FTimerHandle HelpDelayHandle;

	//复活事件
	UFUNCTION(BlueprintCallable)
	void HelpDelayedFunction();

	//UI动画开始
	UFUNCTION(BlueprintImplementableEvent,Category = Sphere)
	void UIStart();

	//UI动画结束
	UFUNCTION(BlueprintImplementableEvent, Category = Sphere)
	void UIEnd();

};
