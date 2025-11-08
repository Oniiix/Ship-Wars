// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GUI/Base_HUD.h"
#include "GUI/MainMenu_GUI.h"
#include "GUI/ListFriends_GUI.h"

#include "Title_HUD.generated.h"

/**
 * 
 */
UCLASS()
class PROJECT_Z_API ATitle_HUD : public ABase_HUD
{
	GENERATED_BODY()
private:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess))
		TSubclassOf<UMainMenu_GUI> mainMenuUiRef = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess))
		TSubclassOf<UListFriends_GUI> listFriendsUiRef = nullptr;
	//UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess))
		//TSubclassOf<UMainMenu_GUI> mainMenuUiRef = nullptr;

	TArray<TObjectPtr<UListFriends_GUI>> allFriendsinList = TArray<TObjectPtr<UListFriends_GUI>>();

	TObjectPtr<UMainMenu_GUI> mainMenuUi = nullptr;
public:
	UFUNCTION() void Create(FText _playerName, UTexture2D* _avatarPlayer, FLinearColor _colorIcon);
protected:
	void InitUI()override;
};
