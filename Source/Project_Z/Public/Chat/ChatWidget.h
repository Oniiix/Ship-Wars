// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ChatWidget.generated.h"

/**
 * 
 */
UCLASS()
class PROJECT_Z_API UChatWidget : public UUserWidget
{
	GENERATED_BODY()
	UPROPERTY(VisibleAnywhere) class AShip* owner = nullptr;
	UPROPERTY(meta = (BindWidget)) class UScrollBox* scrollBox = nullptr;
	UPROPERTY(EditAnywhere) TSubclassOf<class UMessageWidget> messageWidget;

	FTimerHandle timer;

	virtual void NativeConstruct() override;
	void UpdateChat();
};
