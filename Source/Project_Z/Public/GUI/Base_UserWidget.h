// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include<Components/TextBlock.h>
#include<Components/Button.h>
#include<Components/Image.h>

#include "Base_UserWidget.generated.h"

/**
 * 
 */
UCLASS()
class PROJECT_Z_API UBase_UserWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	virtual void NativeConstruct() override;
protected:
	virtual void Bind();
};
