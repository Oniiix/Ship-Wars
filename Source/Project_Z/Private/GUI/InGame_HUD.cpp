// Fill out your copyright notice in the Description page of Project Settings.


#include "GUI/InGame_HUD.h"
#include "Utils/ProjectUtils.h"


void AInGame_HUD::InitUI()
{
	inGameUi = CreateWidget<UInGame_GUI>(GetWorld(), inGameUiRef);
	chatUi = CreateWidget<UChat_GUI>(GetWorld(), chatUiRef);
	chatUi->SetVisibility(ESlateVisibility::Hidden);
	chatTestWidget = CreateWidget<UChatTestWidget>(GetWorld(), chatTestWidgetRef);
	chatTestWidget->SetOwner(this);
	
	if (!inGameUi || !chatUi || !chatEntryUiRef || !chatTestWidget)
	{
		LOG_C_T("AInGame_HUD: missing reference in BP", Red,10);
		return;
	}
	
	//Tourne en boucle tant qu'il n'a pas de PlayerController
	GetWorld()->GetTimerManager().SetTimer(timerInitUI, this, &AInGame_HUD::Init, 1, true);
}

void AInGame_HUD::Init()
{

	if (!GetWorld()->GetFirstPlayerController()->GetPawn())
		return;

	inGameUi->AddToViewport();
	chatUi->AddToViewport();
	chatTestWidget->AddToViewport();
	chatTestWidget->SetVisibility(ESlateVisibility::Hidden);

	myCharacter = Cast<AShip>(GetWorld()->GetFirstPlayerController()->GetPawn());

	//Update contenu du chat
	GetWorld()->GetTimerManager().SetTimer(updateChat, this, &AInGame_HUD::UpdateChat, duration, true);

	GetWorld()->GetTimerManager().ClearTimer(timerInitUI);
}

void AInGame_HUD::UpdateChat()
{
	if (!myCharacter)
	{
		LOG_C_T("[AInGame_HUD/UpdateChat] -> myCharacter is null ", Red, 30);
		return;
	}

	if (!myCharacter->GetProjetPS())
	{
		LOG_C_T("[AInGame_HUD/UpdateChat] -> myCharacter->GetProjetPS() is null ", Red, 30);
		return;
	}


	//Ne fait pas des copy des anciens messages
	if (chat.Num() == myCharacter->GetPlayerChat().Num())
	{
		return;
	}

	chat = myCharacter->GetPlayerChat();

	for (int i =0; i < chat.Num(); i++)
		Create(chat[i]);
	
}

void AInGame_HUD::Create(FString _name)
{
	if (!chatEntryUiRef)
	{
		LOG_C_T("[AInGame_HUD/Create] -> chatEntryRef is null!", Red, 30);
		return;
	}
	

	UChatEntry_GUI* _chatEntry = CreateWidget<UChatEntry_GUI>(GetWorld(), chatEntryUiRef);
	if (!_chatEntry)
		return;
	_chatEntry->SetInTextInChat(_name);
	chatUi->UpdateBox(_chatEntry->GetTextinChat());

}
