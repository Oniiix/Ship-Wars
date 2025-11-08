// Fill out your copyright notice in the Description page of Project Settings.


#include "GUI/Title_HUD.h"

void ATitle_HUD::Create(FText _playerName, UTexture2D* _avatarPlayer, FLinearColor _colorIcon)
{
	UListFriends_GUI* _friend = CreateWidget<UListFriends_GUI>(GetWorld(), listFriendsUiRef);
	if (_friend)
		return;

	_friend->SetTextPlayerName(_playerName);
	_friend->SetTexture(_avatarPlayer);
	_friend->SetColorIconConnection(_colorIcon);
	//TODO Add dynnamic button invite friend 
	allFriendsinList.Add(_friend);

	
}

void ATitle_HUD::InitUI()
{
	mainMenuUi = CreateWidget<UMainMenu_GUI>(GetWorld(), mainMenuUiRef);
	if (!mainMenuUi)
		return;

	mainMenuUi->AddToViewport();

}
