// Fill out your copyright notice in the Description page of Project Settings.


#include "Chat/MessageWidget.h"
#include "Components/TextBlock.h"

void UMessageWidget::SetMessage(FString _message)
{
	text->SetText(FText::FromString(_message));
}
