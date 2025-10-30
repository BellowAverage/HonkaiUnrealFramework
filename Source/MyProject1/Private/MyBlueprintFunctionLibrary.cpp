// Fill out your copyright notice in the Description page of Project Settings.


#include "MyBlueprintFunctionLibrary.h"
#include"Misc/FileHelper.h"
#include"Misc/Paths.h"

FString UMyBlueprintFunctionLibrary::ReadText(FString RelativeFiePath)
{
	FString ResultString;
	FString FilePath = FPaths::ProjectContentDir() + RelativeFiePath;
	FFileHelper::LoadFileToString(ResultString, *FilePath);
	return ResultString;
}

bool UMyBlueprintFunctionLibrary::WriteText(FString RelativeFiePath, FString Content)
{
	FString FilePath = FPaths::ProjectContentDir() + RelativeFiePath;
	bool Result = FFileHelper::SaveStringToFile(Content, *FilePath);
	return Result;
}
