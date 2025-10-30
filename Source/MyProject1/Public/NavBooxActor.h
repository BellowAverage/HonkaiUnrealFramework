// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NavBooxActor.generated.h"

UCLASS()
class MYPROJECT1_API ANavBooxActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ANavBooxActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	//Åö×²
	UPROPERTY(VisibleAnywhere, BluePrintReadOnly, CateGory = "Components")
	class UBoxComponent* CollisionBox;

	UFUNCTION(BlueprintCallable)
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION(BlueprintCallable)
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, 
		int32 OtherBodyIndex);

	UPROPERTY(VisibleAnywhere, BluePrintReadOnly, CateGory = "Components")
	int Enternumber = 0;

	UPROPERTY(VisibleAnywhere, BluePrintReadOnly, CateGory = "Components")
	bool HasCharacter = false;
};
