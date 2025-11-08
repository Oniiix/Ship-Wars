// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GUI/Base_UserWidget.h"
#include <Components/VerticalBox.h>

#include "OnlineManager/OnlineManagerSubsystem.h"

#include "ListFriends_GUI.generated.h"

/**
 * 
 * Dynamic user widget stock name, statue
 */
UCLASS()
class PROJECT_Z_API UListFriends_GUI : public UBase_UserWidget
{
	GENERATED_BODY()
private:
	//TODO list friend by mananger subSystem
	UPROPERTY() TObjectPtr<UOnlineManagerSubsystem> managerSubsystem = nullptr;


	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess, BindWidget))
		TObjectPtr<UImage> avatar = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess, BindWidget))
		TObjectPtr<UTextBlock> textPlayerName = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess, BindWidget))
		TObjectPtr<UButton> inviteButton = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess, BindWidget))
		TObjectPtr<UImage> iconConnection = nullptr;

public:
	FORCEINLINE TObjectPtr<UButton> GetInviteButton() const {return inviteButton;}
	FORCEINLINE TObjectPtr<UImage> GetAvatar() { return avatar; }
	FORCEINLINE TObjectPtr<UImage> GetIconConnection() { return iconConnection; }

	FORCEINLINE TObjectPtr<UTextBlock> GetTextPlayerName() { return textPlayerName; }
	FORCEINLINE void SetTextPlayerName(FText _text) { textPlayerName->SetText(_text); }

	FORCEINLINE void SetColorIconConnection(FLinearColor _color) { iconConnection->SetColorAndOpacity(_color); }
	FORCEINLINE void SetTexture(UTexture2D* _texture) { avatar->SetBrushFromTexture(_texture); }

};
