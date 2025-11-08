// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GUI/Base_UserWidget.h"
#include "OnlineManager/OnlineManagerSubsystem.h"

#include "MainMenu_GUI.generated.h"

/**
 * 
 */
UCLASS()
class PROJECT_Z_API UMainMenu_GUI : public UBase_UserWidget
{
	GENERATED_BODY()
private:
	UPROPERTY(BlueprintReadWrite, meta = (AllowPrivateAccess, BindWidget))
		TObjectPtr<UButton> createButton = nullptr;
	UPROPERTY(BlueprintReadWrite, meta = (AllowPrivateAccess, BindWidget))
		TObjectPtr<UButton> joinButton = nullptr;
	UPROPERTY(BlueprintReadWrite, meta = (AllowPrivateAccess, BindWidget))
		TObjectPtr<UButton> listFriendsButton = nullptr;
	UPROPERTY(BlueprintReadWrite, meta = (AllowPrivateAccess, BindWidget))
		TObjectPtr<UButton> quitButton = nullptr;

	TObjectPtr<UOnlineManagerSubsystem> onlineManager = nullptr;
protected:
	virtual void Bind() override;
public:
	FORCEINLINE TObjectPtr<UButton> GetCreateButton() const{ return createButton;}
	FORCEINLINE TObjectPtr<UButton> GetJoinButton() const{ return joinButton;}
	FORCEINLINE TObjectPtr<UButton> GetListFriendsButton() const{ return listFriendsButton;}
	FORCEINLINE TObjectPtr<UButton> GetQuitButton() const{ return quitButton;}
private:
	UFUNCTION() void CreateButton();
	UFUNCTION() void JoinButton();
	UFUNCTION() void ListFriendsButton();
	UFUNCTION() void QuitButton();
};
