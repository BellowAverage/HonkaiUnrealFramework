// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Weapon.generated.h"


UCLASS()
class MYPROJECT1_API AWeapon : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWeapon();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	//¾²Ì¬Íø¸ñÌå
	UPROPERTY(VisibleAnywhere, BluePrintReadOnly, CateGory = "Components")
		class UStaticMeshComponent* StaticMeshComponent;
 
	//Åö×²
	UPROPERTY(VisibleAnywhere, BluePrintReadOnly, CateGory = "Components")
		class UBoxComponent* CollisionBox;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintCallable)
		void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent,AActor* OtherActor,UPrimitiveComponent* OtherComp,
			int32 OtherBodyIndex, bool bFromSweep,const FHitResult& SweepResult);

};
