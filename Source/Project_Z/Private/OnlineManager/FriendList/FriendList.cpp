// Fill out your copyright notice in the Description page of Project Settings.


#include "OnlineManager/FriendList/FriendList.h"
#include "Components/ScrollBox.h"
#include "../Public/OnlineManager/FriendList/FriendWidget/FriendWidget.h"
#include "../Public/OnlineManager/OnlineManagerSubsystem.h"
#include "OnlineSubsystem.h"
#include "OnlineSubsystemUtils.h"
#include "Interfaces/OnlineFriendsInterface.h"
#include <Utils/ProjectUtils.h>

void UFriendList::NativeConstruct()
{
	Super::NativeConstruct();
	ShowFriendList();
}

void UFriendList::ShowFriendList()
{
	IOnlineSubsystem* _subsystem = Online::GetSubsystem(this->GetWorld());
	friends = _subsystem->GetFriendsInterface();
	friends->ReadFriendsList(0,TEXT(""),FOnReadFriendsListComplete::CreateUObject(this, &UFriendList::OnReadComplete));

}

void UFriendList::OnReadComplete(int32 LocalUserNum, bool bWasSuccessful, const FString & ListName, const FString & ErrorStr)
{
	UOnlineManagerSubsystem* _sub = GetGameInstance()->GetSubsystem<UOnlineManagerSubsystem>();
	friends->GetFriendsList(0,TEXT(""),friendsList );
	for (TSharedPtr<FOnlineFriend> f : friendsList)
	{
		UFriendWidget* _widget = CreateWidget<UFriendWidget>(WidgetTree,widget);

		LOG(f->GetDisplayName());
		_widget->SetFriend(f);
		_widget->SetSessionInfos(_sub->GetOnlineSubsystem(),_sub->GetOnlineSession(),_sub->GetSessionName());
		_widget->SetFriendState(f->GetPresence().Status.State);
		scrollBox->AddChild(_widget);
	}
}
