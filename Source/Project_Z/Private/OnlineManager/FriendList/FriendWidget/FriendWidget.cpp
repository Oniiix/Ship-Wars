// Fill out your copyright notice in the Description page of Project Settings.


#include "OnlineManager/FriendList/FriendWidget/FriendWidget.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "../Public/OnlineManager/FriendList/FriendList.h"
#include <Utils/ProjectUtils.h>

void UFriendWidget::SetSessionInfos(IOnlineSubsystem* _onlineSub, IOnlineSessionPtr _session, FName _sessionName)
{
    onlineSub = _onlineSub;
    session = _session;
    sessionName = _sessionName;
}

void UFriendWidget::SetFriend(TSharedPtr<FOnlineFriend> _friend)
{
	onlineFriend = _friend;
	pseudoText->SetText(FText::FromString(onlineFriend->GetDisplayName()));
}

void UFriendWidget::UpdateFriendState()
{
    switch (state)
    {
    case EOnlinePresenceState::Online:
        activity->SetBrushFromTexture(online);
        break;
    case EOnlinePresenceState::Offline:
        activity->SetBrushFromTexture(offline);
        break;
    case EOnlinePresenceState::Away:
        activity->SetBrushFromTexture(inactive);
        break;
    case EOnlinePresenceState::ExtendedAway:
        activity->SetBrushFromTexture(inactive);
        break;
    default:
        break;
    }
}

void UFriendWidget::SetFriendState(EOnlinePresenceState::Type _state)
{
    state = _state;
}

void UFriendWidget::Invite()
{
    FUniqueNetIdPtr _selfID = onlineSub->GetIdentityInterface()->GetUniquePlayerId(0);
    if (!session->SendSessionInviteToFriend(0, sessionName, onlineFriend->GetUserId().Get()))
    {
        LOG(onlineFriend->GetDisplayName());
        LOG("INVITE FAILED");
    }
}

void UFriendWidget::NativeConstruct()
{
    Super::NativeConstruct();
    if(inviteButton)
        inviteButton->OnClicked.AddDynamic(this, &UFriendWidget::Invite);
    UpdateFriendState();
}
