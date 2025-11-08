// Fill out your copyright notice in the Description page of Project Settings.


#include "Chat/ChatWidget.h"
#include "PlayerState/ProjetPlayerState.h"
#include "Components/ScrollBox.h"
#include "3C/Ship.h"
#include "Chat/MessageWidget.h"
#include <PlayerState/ProjetPlayerState.h>
#include <3C/Ship.h>

void UChatWidget::NativeConstruct()
{
	Super::NativeConstruct();
	SetVisibility(ESlateVisibility::Visible);
	AShip* _owner = GetWorld()->GetFirstPlayerController()->GetPawn<AShip>();
	if (!_owner)
	{
		LOG_C_T("[UChatWidget/NativeConstruct] -> _owner cast failed !",Red, 20);
		return;
	}
	owner = GetWorld()->GetFirstPlayerController()->GetPawn<AShip>();
	GetWorld()->GetTimerManager().SetTimer(timer, this, &UChatWidget::UpdateChat, 2, true);
}

void UChatWidget::UpdateChat()
{
	scrollBox->ClearChildren();
	AProjetPlayerState* _ps = owner->GetPlayerState<AProjetPlayerState>();
	TArray<FString>_chat = _ps->GetChat();
	for (FString m : _chat)
	{
		UMessageWidget* _widget = CreateWidget<UMessageWidget>(WidgetTree, messageWidget);
		_widget->SetMessage(m);
		scrollBox->AddChild(_widget);
	}
}
