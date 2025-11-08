// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GUI/Base_UserWidget.h"
#include <Components/ScrollBox.h>
#include <Components/ComboBoxString.h>
#include "3C/Ship.h"
#include "Chat_GUI.generated.h"

/**
 * 
 */
UCLASS()
class PROJECT_Z_API UChat_GUI : public UBase_UserWidget
{
	GENERATED_BODY()
private:
	UPROPERTY(BlueprintReadWrite, meta = (AllowPrivateAccess, BindWidget))
		TObjectPtr<UScrollBox> chatScrollBox = nullptr;
protected:
	virtual void Bind() override;
public:
	UFUNCTION() void UpdateBox(UTextBlock * _textBlock);
};
