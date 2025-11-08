// Fill out your copyright notice in the Description page of Project Settings.


#include "GUI/Chat_GUI.h"
#include "Utils/ProjectUtils.h"

void UChat_GUI::Bind()
{
	

	
	
}

void UChat_GUI::UpdateBox(UTextBlock* _textBlock)
{
	if (chatScrollBox && _textBlock)
		chatScrollBox->AddChild(_textBlock);
}


