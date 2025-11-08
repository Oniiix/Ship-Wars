// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GUI/Base_UserWidget.h"
#include "ChatEntry_GUI.generated.h"

/**
 * Each Text in Chat
 */
UCLASS()
class PROJECT_Z_API UChatEntry_GUI : public UBase_UserWidget
{
	GENERATED_BODY()
	UPROPERTY(BlueprintReadWrite, meta = (AllowPrivateAccess, BindWidget))
		TObjectPtr<UTextBlock> textinChat = nullptr;



public:
	FORCEINLINE void SetInTextInChat(const FString& _text) { textinChat->SetText(FText::FromString(_text)); }
	FORCEINLINE TObjectPtr<UTextBlock> GetTextinChat() const { return textinChat; }
};
