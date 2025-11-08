// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MessageWidget.generated.h"

/**
 * 
 */
UCLASS()
class PROJECT_Z_API UMessageWidget : public UUserWidget
{
	GENERATED_BODY()
	FString pseudo;
	UPROPERTY(meta = (BindWidget)) class UTextBlock* text = nullptr;

public:
	void SetMessage(FString _message);
};
