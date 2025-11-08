// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "OnlineSubsystemUtils.h"
#include "Interfaces/OnlineFriendsInterface.h"
#include <Interfaces/OnlinePresenceInterface.h>
#include <Interfaces/OnlineSessionInterface.h>
#include "FriendWidget.generated.h"

/**
 * 
 */
UCLASS()
class PROJECT_Z_API UFriendWidget : public UUserWidget
{
	GENERATED_BODY()
		UPROPERTY(meta = (BindWidget)) class UButton* inviteButton = nullptr;
		UPROPERTY(meta = (BindWidget)) class UTextBlock* pseudoText = nullptr;
		UPROPERTY(meta = (BindWidget)) class UImage* activity = nullptr;
		TSharedPtr<FOnlineFriend> onlineFriend;
		IOnlineFriendsPtr friendsInterface;
		EOnlinePresenceState::Type state;
		UPROPERTY(EditAnywhere) TObjectPtr<UTexture2D> online;
		UPROPERTY(EditAnywhere) TObjectPtr<UTexture2D> inactive;
		UPROPERTY(EditAnywhere) TObjectPtr<UTexture2D> offline;

		IOnlineSessionPtr session;
		IOnlineSubsystem* onlineSub = nullptr;
		FName sessionName = "";

		virtual void NativeConstruct() override;
public:
	void SetSessionInfos(IOnlineSubsystem* _onlineSub,IOnlineSessionPtr _session, FName _sessionName);
	void SetFriend(TSharedPtr<FOnlineFriend> _friend);
	void SetFriendState(EOnlinePresenceState::Type _state);
	void UpdateFriendState();
	UFUNCTION() void Invite();
};
