// Fill out your copyright notice in the Description page of Project Settings.


#include "Text/My123456.h"

// Sets default values
AMy123456::AMy123456()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AMy123456::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AMy123456::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AMy123456::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

