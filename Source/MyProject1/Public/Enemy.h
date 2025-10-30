// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Components/BoxComponent.h"
#include "Enemy.generated.h"

UCLASS()
class MYPROJECT1_API AEnemy : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AEnemy();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Collision")
		class UBoxComponent* CollisionBox;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Collision")
		class UBoxComponent* CollisionBox2;



public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UFUNCTION(BlueprintCallable)
		void Dead();

	UFUNCTION(BlueprintCallable)
		void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
			int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION(BlueprintCallable)
		void OnOverlapBegin2(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
			int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION(BlueprintCallable)
		void OnOverlapEnd2(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
			int32 OtherBodyIndex);

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = Blood)
		int Blood = 1000;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = Damage)
		int Damage = 100;

	UPROPERTY(BlueprintReadWrite,EditDefaultsOnly, Category = "Attacked")
		bool Attacked = true;

	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly, Category = "Skilled")
		bool Skilled = true;

		bool Deaded = false;

		bool Attack1 = false;

		bool Attack2 = true;

		FTimerHandle DeadDelayHandle;

		FTimerHandle AttackDelayHandle;

	UFUNCTION(BlueprintCallable)
			void AttackDelayedFunction();

	UFUNCTION(BlueprintCallable)
		void DeadDelayedFunction();

		
		static int a;

		UPROPERTY(BlueprintReadWrite, EditDefaultsOnly, Category = Blood)
			int a2 = 0;

		UPROPERTY(EditDefaultsOnly, Category = Montage)
			UAnimMontage* BeAttackMontage;

		UPROPERTY(EditDefaultsOnly, Category = Montage)
			UAnimMontage* DeadMontage;

		UPROPERTY(EditDefaultsOnly, Category = Montage)
			UAnimMontage* AttackMontage;

		UAnimInstance* AnimInstance;
};
