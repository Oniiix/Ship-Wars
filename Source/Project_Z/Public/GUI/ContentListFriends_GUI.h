// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GUI/Base_UserWidget.h"
#include <Components/VerticalBox.h>

#include "ContentListFriends_GUI.generated.h"

/**
 * 
 */
UCLASS()
class PROJECT_Z_API UContentListFriends_GUI : public UBase_UserWidget
{
	GENERATED_BODY()
private:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess, BindWidget))
		TObjectPtr<UVerticalBox> friendsContainer = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess, BindWidget))
		TObjectPtr<UButton> returnButton = nullptr;

	FTimerHandle refreshList;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess))
	float updateInterval = 10;
private:
	void Bind() override;
	UFUNCTION() void UpdateUI();
public:
	FORCEINLINE TObjectPtr<UButton> GetReturnButton() const { return returnButton; }
	UFUNCTION() void Return();
};
/*//if(inviteButton)
		//inviteButton->OnClicked.AddDynamic(this, &UListFriends_GUI::Invite);

	managerSubsystem = Cast<UOnlineManagerSubsystem>(GetGameInstance()->GetSubsystem<UOnlineManagerSubsystem>());
	if (managerSubsystem)
		LOG("I HAVE Sub System!")

	//Bind update UpdateFriends with onlieManager*/