// Fill out your copyright notice in the Description page of Project Settings.


#include "Move.h"

// Sets default values
AMove::AMove()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AMove::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AMove::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	FVector NewLocation = GetActorLocation();

	if (NewLocation.Y>=YEnd && NewLocation.X>=XEnd)
	{
		a = false;

	}
	else if(NewLocation.Y <= YStart && NewLocation.X <= XStart)
	{
		a = true;
	}


	if (a)
	{
		NewLocation = GetActorLocation() + FVector(MXSpeed * DeltaTime, MYSpeed * DeltaTime, 0.f);
		SetActorLocation(NewLocation);
	}
	else
	{
		NewLocation = GetActorLocation() - FVector(MXSpeed * DeltaTime, MYSpeed * DeltaTime, 0.f);
		SetActorLocation(NewLocation);
	}
	
	FRotator CurrentRotation = GetActorRotation();

	if (a&&b==1)
	{
		CurrentRotation = FRotator(CurrentRotation.Pitch, CurrentRotation.Yaw + RSpeed * DeltaTime, CurrentRotation.Roll);
		SetActorRotation(CurrentRotation);
		if (CurrentRotation.Yaw > EYaw)
		{
			b = 2;
		}
	}
	else if (!a&&b==2)
	{
		CurrentRotation = FRotator(CurrentRotation.Pitch, CurrentRotation.Yaw - RSpeed * DeltaTime, CurrentRotation.Roll);
		SetActorRotation(CurrentRotation);
		if (CurrentRotation.Yaw < SYaw)
		{
			b = 1;
		}
	}



}

