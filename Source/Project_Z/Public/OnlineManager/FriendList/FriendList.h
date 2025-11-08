// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Interfaces/OnlineFriendsInterface.h"
#include "FriendList.generated.h"

/**
 * 
 */
UCLASS()
class PROJECT_Z_API UFriendList : public UUserWidget
{
	GENERATED_BODY()
		UPROPERTY(meta = (BindWidget)) class UScrollBox* scrollBox = nullptr;
	UPROPERTY(EditAnywhere) TSubclassOf<class UFriendWidget> widget;
	IOnlineFriendsPtr friends;
	TArray<TSharedRef<FOnlineFriend>> friendsList;

	virtual void NativeConstruct() override;
public:
	void ShowFriendList();
	void OnReadComplete(int32 LocalUserNum, bool bWasSuccessful, const FString& ListName, const FString& ErrorStr);

	
};
