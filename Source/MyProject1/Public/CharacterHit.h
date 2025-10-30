// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CharacterHit.generated.h"


UCLASS()
class MYPROJECT1_API ACharacterHit : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ACharacterHit();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	//碰撞盒子
	UPROPERTY(EditAnywhere, BluePrintReadOnly, CateGory = "Components")
	class UBoxComponent* CollisionBox;

	//碰撞事件
	UFUNCTION(BlueprintCallable)
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	//伤害数值
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Damage,meta = (ExposeOnSpawn = true))
	float Damage = 10.0f;

	//造成伤害计时器
	UPROPERTY(BlueprintReadWrite, EditAnyWhere, Category = Damage)
	FTimerHandle DamageDelayHandle;

	//伤害销毁延迟事件
	UFUNCTION(BlueprintCallable)
	void DamageDelayedFunction1();

};
